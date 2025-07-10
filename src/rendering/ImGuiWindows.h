#pragma once
#include <imgui.h>
#include "../particle.h"

class MyImGui {
    public:
        MyImGui(ParticleData &party);
        ~MyImGui();
        bool show_main_window = true;
        void mainWindow(bool *p_open);
        void RenderAndDraw();

        ParticleData &particle;


    private:
        bool show_demo_window = false;
        ImGuiIO &io = ImGui::GetIO();
};
