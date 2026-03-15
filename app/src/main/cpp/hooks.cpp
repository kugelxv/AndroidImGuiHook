#include "imgui/imgui.h"
#include "imgui_impl_android.h"
#include "imgui_impl_opengl3.h"
#include "KittyMemory/KittyInclude.hpp"
#include "include/logging.h"
#include "Dobby/include/dobby.h"
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <dlfcn.h>
#include <unistd.h>
#include <sys/mman.h>

extern void DrawModMenu(ImGuiIO& io);


typedef EGLBoolean (*t_eglSwapBuffers)(EGLDisplay dpy, EGLSurface surface);
t_eglSwapBuffers original_eglSwapBuffers = nullptr;

static bool g_IsImGuiInitialized = false, clearMousePos = true;

typedef int (*InitializeMotionEventFunc)(void *thiz, void *motionEvent, const void *inputMessage);
InitializeMotionEventFunc origInitializeMotionEvent = nullptr;
int myInitializeMotionEvent(void *thiz, void *motionEvent, const void *inputMessage) {
    int result = origInitializeMotionEvent(thiz, motionEvent, inputMessage);

    auto *inputEvent = (AInputEvent *)thiz;
    ImGui_ImplAndroid_HandleInputEvent(inputEvent);

    return result;
}

EGLint width, height;

void imguiSetup() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();

    io.DisplaySize = ImVec2((float)width, (float)height);


    ImGui::GetStyle().FontScaleMain = 2.0f;
    ImGui::GetStyle().ScaleAllSizes(3.0f);


    ImGui::StyleColorsDark();

    ImGui_ImplOpenGL3_Init("#version 300 es");

    void *sym_input = DobbySymbolResolver(("/system/lib/libinput.so"), ("_ZN7android13InputConsumer21initializeMotionEventEPNS_11MotionEventEPKNS_12InputMessageE"));

    if (nullptr != sym_input){
        origInitializeMotionEvent = reinterpret_cast<InitializeMotionEventFunc>(sym_input);

        DobbyHook((void *)origInitializeMotionEvent,
                  reinterpret_cast<dobby_dummy_func_t>(myInitializeMotionEvent),
                  reinterpret_cast<void (**)()>(&origInitializeMotionEvent));

    }

}

EGLBoolean hooked_eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    eglQuerySurface(dpy, surface, EGL_WIDTH, &width);
    eglQuerySurface(dpy, surface, EGL_HEIGHT, &height);

    if (!g_IsImGuiInitialized) {
        imguiSetup();
        g_IsImGuiInitialized = true;
        LOGI("UI initialized.");
    }

    ImGuiIO& io = ImGui::GetIO();

    ImGui_ImplOpenGL3_NewFrame();
    ImGui::NewFrame();

    DrawModMenu(io);

    ImGui::Render();


    glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    if(clearMousePos) {
        io.MousePos = ImVec2(-1, -1);
        clearMousePos = false;
    }
    return original_eglSwapBuffers(dpy, surface);
}

void SetupHooks() {
    LOGI("Setting up EGL hooks...");

    auto eglElf = ElfScanner::findElf("libEGL.so");
    if (!eglElf.isValid()) {
        LOGE("Failed to find libEGL.so");
        return;
    }

    void * target_addr = reinterpret_cast<void *>(eglElf.findSymbol("eglSwapBuffers"));

    if (!target_addr) {
        LOGE("Failed to find eglSwapBuffers symbol");
        return;
    }

    original_eglSwapBuffers = (t_eglSwapBuffers)target_addr;

    DobbyHook(target_addr, reinterpret_cast<dobby_dummy_func_t>(hooked_eglSwapBuffers),
              reinterpret_cast<void (**)()>(&original_eglSwapBuffers));
}