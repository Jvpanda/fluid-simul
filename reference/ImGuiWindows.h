#pragma once
#include <imgui.h>

struct mainWindowData{
    bool *show_demo_window = false;
};

void mainWindow(bool* p_open, bool *show_demo_window);
