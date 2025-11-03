#define GLFW_INCLUDE_NONE
#include "ImGuiWindows.h"
#include <GLFW/glfw3.h>
#include <glad/glad.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#define IM_MIN(A, B) (((A) < (B)) ? (A) : (B))

MyImGui::MyImGui(ParticleScene &pScene) : particleScene(pScene) {
}

MyImGui::~MyImGui() {};

void MyImGui::mainWindow(bool *p_open) {
    // Exceptionally add an extra assert here for people confused about initial
    // Dear ImGui setup Most functions would normally just assert/crash if the
    // context is missing.
    IM_ASSERT(ImGui::GetCurrentContext() != NULL &&
              "Missing Dear ImGui context. Refer to examples app!");

    // Verify ABI compatibility between caller code and compiled version of Dear
    // ImGui. This helps detects some build issues.
    IMGUI_CHECKVERSION();

    // We specify a default position/size in case there's no data in the .ini
    // file. We only do it to make the demo applications a little more
    // welcoming, but typically this isn't required.
    const ImGuiViewport *main_viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(
        ImVec2(main_viewport->WorkPos.x + 650, main_viewport->WorkPos.y + 20),
        ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(300, 300), ImGuiCond_FirstUseEver);

    ImGuiWindowFlags window_flags = 0;

    // Main body of the Demo window starts here.
    if (!ImGui::Begin("My Window", p_open, window_flags)) {
        // Early out if the window is collapsed, as an optimization.
        ImGui::End();
        return;
    }

    // Most framed widgets share a common width settings. Remaining width is
    // used for the label. The width of the frame may be changed with
    // PushItemWidth() or SetNextItemWidth().
    // - Positive value for absolute size, negative value for right-alignment.
    // - The default value is about GetWindowWidth() * 0.65f.
    // - See 'Demo->Layout->Widgets Width' for details.
    // Here we change the frame width based on how much width we want to give to
    // the label.
    const float label_width_base =
        ImGui::GetFontSize() *
        12; // Some amount of width for label, based on font size.
    const float label_width_max =
        ImGui::GetContentRegionAvail().x *
        0.40f; // ...but always leave some room for framed widgets.
    const float label_width = IM_MIN(label_width_base, label_width_max);
    ImGui::PushItemWidth(
        -label_width); // Right-align: framed items will leave 'label_width'
                       // available for the label.
    // ImGui::PushItemWidth(ImGui::GetContentRegionAvail().x * 0.40f);       //
    // e.g. Use 40% width for framed widgets, leaving 60% width for labels.
    // ImGui::PushItemWidth(-ImGui::GetContentRegionAvail().x * 0.40f);      //
    // e.g. Use 40% width for labels, leaving 60% width for framed widgets.
    // ImGui::PushItemWidth(ImGui::GetFontSize() * -12);                     //
    // e.g. Use XXX width for labels, leaving the rest for framed widgets.

    if (ImGui::CollapsingHeader("Stats")) {
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                    1000.0f / io.Framerate, io.Framerate);
    }

    //
    if (ImGui::CollapsingHeader("Info Stuff")) {
        ImGui::SeparatorText("ABOUT THIS DEMO:");
        ImGui::BulletText("Read the FAQ at ");
        ImGui::SameLine(0, 0);
        ImGui::TextLinkOpenURL("https://www.dearimgui.com/faq/");
        if (ImGui::Button("Show Demo Window")) {
            show_demo_window = true;
        }
    }
    if (show_demo_window) {
        ImGui::ShowDemoWindow(&show_demo_window);
    }

    if (ImGui::CollapsingHeader("Visual Particle Attributes")) {
        ImGui::SeparatorText("These must be used with the reset button");
        ImGui::InputInt("Particle Count", &particleScene.particleCount);
        ImGui::DragInt("Resolution", &particleScene.circleResolution, 1, 4,
                       100);
        ImGui::DragFloat("Size", &particleScene.circleSize, 0.001f, 0.001f,
                         0.1f);
        ImGui::InputFloat("Spacing", &particleScene.particleSpacingMultiplier,
                          0.1f, 0.5f);
    }

    ImGui::Spacing();
    ImGui::Checkbox("Advance Simulation", &particleScene.start);
    ImGui::Checkbox("Frame By Frame", &particleScene.frameByFrame);

    if (ImGui::Button("Reset")) {
        particleScene.particles.InitializeParticleVectors(
            particleScene.particleCount);
        particleScene.particles.CreateUniformParticleSpacing(
            particleScene.circleSize, particleScene.particleSpacingMultiplier,
            particleScene.particleCount);
    }

    ImGui::Spacing();
    ImGui::InputFloat("Gravity", &particleScene.particles.gravity, 1.0f, 2.0f);
    ImGui::SliderFloat("Collision Dampening",
                       &particleScene.particles.collisionDampening, 0.0f, 2.0f);
    ImGui::InputFloat("Pressure Multiplier",
                      &particleScene.particles.pressureMultiplier, 1.0f, 2.0f);
    ImGui::InputFloat("Smoothing Radius",
                      &particleScene.particles.smoothingRadius, 0.01f, 0.1f);
    ImGui::InputFloat("Target Density", &particleScene.particles.targetDensity,
                      1.0f, 10.0f);
    ImGui::End();
}

void MyImGui::RenderAndDraw() {
    // Start the Dear ImGui frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    if (show_main_window) {
        mainWindow(&show_main_window);
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
        GLFWwindow *backup_current_context = glfwGetCurrentContext();
        ImGui::UpdatePlatformWindows();
        ImGui::RenderPlatformWindowsDefault();
        glfwMakeContextCurrent(backup_current_context);
    }
}
