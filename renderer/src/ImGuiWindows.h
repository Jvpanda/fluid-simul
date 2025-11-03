#ifndef CUSTOM_IMGUI_H
#define CUSTOM_IMGUI_H
#include <ParticleScene.h>
#include <imgui.h>

class MyImGui {
    public:
        MyImGui(ParticleScene &pScene);
        ~MyImGui();
        bool show_main_window = true;
        void mainWindow(bool *p_open);
        void RenderAndDraw();

        ParticleScene &particleScene;


    private:
        bool show_demo_window = false;
        ImGuiIO &io = ImGui::GetIO();
};
#endif
