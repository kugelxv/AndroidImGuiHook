#include "imgui/imgui.h"
#include "imgui/imgui_impl_android.h"
#include "imgui/imgui_impl_opengl3.h"
#include "Dobby/include/dobby.h"
#include <android/input.h>
#include <GLES3/gl3.h>
#include <jni.h>
#include <unistd.h>
#include <thread>
#include <chrono>
#include "include/logging.h"
#include "il2cpp/il2cpp.h"

extern void SetupHooks();

static bool g_ShowImGui = true;

void DrawModMenu(ImGuiIO& io) {
    if (!g_ShowImGui) return;
    static char text[128] {};
    ImGui::SetNextWindowPos(ImVec2(50, 50), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(600, 600), ImGuiCond_FirstUseEver);

    if (ImGui::Begin("Proof of Concept GUI", &g_ShowImGui)) {

        ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "ImGui is rendered successfully!");
        ImGui::Text("Hello, World! (GUI is visible)");
        ImGui::Separator();

        ImGui::InputText("text input", text, IM_ARRAYSIZE(text));

    }
    ImGui::End();
}

void ModThread() {
    SetupHooks();
    LOGI("Hooks established.");
}

extern "C" jint JNI_OnLoad(JavaVM* vm, void* reserved) {

    JNIEnv *env;
    vm->GetEnv((void **) &env, JNI_VERSION_1_6);

    std::thread(ModThread).detach();
    LOGI("Main thread loaded.");

    return JNI_VERSION_1_6;
}