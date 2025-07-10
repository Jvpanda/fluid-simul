#include "ImGuiWindows.h"
#define IM_MIN(A, B) (((A) < (B)) ? (A) : (B))

void mainWindow(bool *p_open, bool *show_demo_window) {
    // Exceptionally add an extra assert here for people confused about initial
    // Dear ImGui setup Most functions would normally just assert/crash if the
    // context is missing.
    IM_ASSERT(ImGui::GetCurrentContext() != NULL &&
              "Missing Dear ImGui context. Refer to examples app!");

    // Verify ABI compatibility between caller code and compiled version of Dear
    // ImGui. This helps detects some build issues.
    IMGUI_CHECKVERSION();

    // Stored data
    static mainWindowData mainData;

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

    if (ImGui::CollapsingHeader("Main Stuff")) {
        ImGui::SeparatorText("ABOUT THIS DEMO:");
        ImGui::BulletText("Read the FAQ at ");
        ImGui::SameLine(0, 0);
        ImGui::TextLinkOpenURL("https://www.dearimgui.com/faq/");
    }

    ImGuiIO &io = ImGui::GetIO();
    if (ImGui::CollapsingHeader("Stats")) {
        ImGui::Text("Application average %.3f ms/frame (%.1f FPS)",
                    1000.0f / io.Framerate, io.Framerate);
    }

    ImGui::Checkbox("Demo Window",
                    show_demo_window); // Edit bools storing our window

    ImGui::End();

}
