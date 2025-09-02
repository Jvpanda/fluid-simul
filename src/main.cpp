#include "particle.h"
#include "rendering/CircleRenderer.h"
#include "rendering/ImGuiWindows.h"
#include "rendering/mainSetup.h"
#include <iostream>
using namespace std;

// Main code
int main() {
    // Our state
    // Delta Time setup

    static double limitFPS = 1.0 / 60.0;
    double lastTime = glfwGetTime();
    double nowTime = 0;
    double deltaTime = 0;

    // Window and glad setup
    GLFWwindow *window = glfwGladSetup();
    ImGuiSetup(window);

    // Main stuff
    ParticleData particles;
    particles.InitializeParticleData();

    MyImGui mygui(particles);

    // Main loop
    while (!glfwWindowShouldClose(window)) {

        nowTime = glfwGetTime();
        deltaTime = (nowTime - lastTime);
        lastTime = nowTime;

        particles.Update(deltaTime);

        mygui.RenderAndDraw();

        glfwPollEvents();
        if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0) {
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }

        glfwSwapBuffers(window);
    }

    shutdownAndCleanup(window);

    return 0;
}
