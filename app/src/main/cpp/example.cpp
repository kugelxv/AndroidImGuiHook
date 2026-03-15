#include <cstdint>
#include <string>
#include <thread>
#include <utility>
#include <vector>

#include <link.h>

#include "KittyMemory/KittyInclude.hpp"
#include "include/logging.h"
ElfScanner g_il2cppElf;

void test_thread() {
    sleep(3);

    std::string processName = KittyMemory::getProcessName();
    LOGI("Hello World: %s", processName.c_str());

    LOGI("==================== GET ELF INFO ===================");

    // loop until our target library is found
    do {
        sleep(1);
        // findElf can find libs in split apk too
        g_il2cppElf = ElfScanner::findElf("libil2cpp.so");

        // use filter
        // g_il2cppElf = ElfScanner::findElf("libil2cpp.so", EScanElfType::Any, EScanElfFilter::App);

        // find via linker or native bridge solist
        auto nativeSo = LinkerScanner::Get().findSoInfo("libil2cpp.so");
        auto emulatedSo = NativeBridgeScanner::Get().findSoInfo("libil2cpp.so");

        if (nativeSo.ptr) {
            LOGI("Found native libil2cpp.so soinfo at %p", (void *) nativeSo.ptr);
            g_il2cppElf = ElfScanner::createWithSoInfo(nativeSo);
        }
        if (emulatedSo.ptr) {
            LOGI("Found emulated libil2cpp.so soinfo at %p", (void *) emulatedSo.ptr);
            g_il2cppElf = ElfScanner::createWithSoInfo(emulatedSo);
        }

        // incase il2cpp is renamed, you can find elf by any special symbol
        for (auto &it: ElfScanner::findSymbolAll("il2cpp_init", EScanElfType::Any,
                                                 EScanElfFilter::App)) {
            // make sure it has dynamic
            if (it.second.dynamic()) {
                LOGI("Found il2cpp_init at %p from %s", (void *) it.first,
                     it.second.realPath().c_str());
                g_il2cppElf = it.second;
                break;
            }
        }
    } while (!g_il2cppElf.isValid());

    LOGI("il2cpp filePath: %s", g_il2cppElf.filePath().c_str());
    LOGI("il2cpp realPath: %s", g_il2cppElf.realPath().c_str());
    LOGI("il2cpp base: %p", (void *) (g_il2cppElf.base()));
    LOGI("il2cpp load_bias: %p", (void *) (g_il2cppElf.loadBias()));
    LOGI("il2cpp load_size: %p", (void *) (g_il2cppElf.loadSize()));
    LOGI("il2cpp end: %p", (void *) (g_il2cppElf.end()));
    LOGI("il2cpp phdr: %p", (void *) (g_il2cppElf.phdr()));
    LOGI("il2cpp phdrs count: %d", int(g_il2cppElf.programHeaders().size()));
    LOGI("il2cpp dynamic: %p", (void *) (g_il2cppElf.dynamic()));
    LOGI("il2cpp dynamics count: %d", int(g_il2cppElf.dynamics().size()));
    LOGI("il2cpp strtab: %p", (void *) (g_il2cppElf.stringTable()));
    LOGI("il2cpp symtab: %p", (void *) (g_il2cppElf.symbolTable()));
    LOGI("il2cpp elfhash: %p", (void *) (g_il2cppElf.elfHashTable()));
    LOGI("il2cpp gnuhash: %p", (void *) (g_il2cppElf.gnuHashTable()));
    LOGI("il2cpp segments count: %d", int(g_il2cppElf.segments().size()));
    LOGI("il2cpp inZip: %d", g_il2cppElf.isZipped() ? 1 : 0);
    LOGI("il2cpp isNative: %d", g_il2cppElf.isNative() ? 1 : 0);
    LOGI("il2cpp isEmulated: %d", g_il2cppElf.isEmulated() ? 1 : 0);

    // wait more to make sure lib is fully loaded and ready
    sleep(1);

    LOGI("==================== SYMBOL LOOKUP ===================");

    LOGI("il2cpp_init = %p", (void *) g_il2cppElf.findSymbol("il2cpp_init"));
    LOGI("il2cpp_string_new = %p", (void *) g_il2cppElf.findSymbol("il2cpp_string_new"));

    auto v_eglSwapBuffers = ElfScanner::findSymbolAll("eglSwapBuffers", EScanElfType::Any,
                                                      EScanElfFilter::System);

    for (auto &it: v_eglSwapBuffers) {
        // first  = symbol address
        // second = ELF object where symbol was found
        LOGI("Found eglSwapBuffers at %p from %s", (void *) it.first,
             it.second.realPath().c_str());
    }

    LOGI("=============== FIND NATIVE REGISTERS ===============");

    // get loaded unity ELF
    auto unityELF = ElfScanner::findElf("libunity.so");

    // finding register native functions
    RegisterNativeFn nativeInjectEvent = unityELF.findRegisterNativeFn("nativeInjectEvent",
                                                                       "(Landroid/view/InputEvent;)Z");
    // new nativeInjectEvent has second integer param
    if (!nativeInjectEvent.isValid())
        nativeInjectEvent = unityELF.findRegisterNativeFn("nativeInjectEvent",
                                                          "(Landroid/view/InputEvent;I)Z");

    if (nativeInjectEvent.isValid())
        LOGI("nativeInjectEvent = { %s, %s, %p }", nativeInjectEvent.name,
             nativeInjectEvent.signature,
             nativeInjectEvent.fnPtr);
    else
        LOGI("nativeInjectEvent = NULL");

    RegisterNativeFn nativeUnitySendMessage = unityELF.findRegisterNativeFn(
            "nativeUnitySendMessage", "(Ljava/lang/String;Ljava/lang/String;[B)V");
    if (nativeUnitySendMessage.isValid())
        LOGI("nativeUnitySendMessage = { %s, %s, %p }", nativeUnitySendMessage.name,
             nativeUnitySendMessage.signature, nativeUnitySendMessage.fnPtr);
    else
        LOGI("nativeUnitySendMessage = NULL");

}

#include <jni.h>

extern "C" jint JNIEXPORT JNI_OnLoad(JavaVM *vm, void *key)
{
    LOGI("========================");
    LOGI("JNI_OnLoad(%p, %p)", vm, key);


    JNIEnv *env = nullptr;
    if (vm->GetEnv((void **)&env, JNI_VERSION_1_6) == JNI_OK)
    {
        LOGI("JavaEnv: %p.", env);
    }

    std::thread(test_thread).detach();

    return JNI_VERSION_1_6;
}
