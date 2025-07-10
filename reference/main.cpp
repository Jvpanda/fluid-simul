#include "ImGuiWindows.h"
#include "ch6/hierarchy.h"
#include "mainRenderer.h"
#include "mainSetup.h"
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

    // ImGui State
    ImGuiIO &io = ImGui::GetIO();
    bool show_demo_window = false;
    bool show_main_window = false;

    // Main stuff
    fCoordinates offsets;
    GLuint vertexBuffObj;
    GLuint indexBuffObj;
    GLuint vao1;
    GLuint program = InitializeProgram("src/ch6/PosColorLocalTransform.vert",
                                       "src/ch6/ColorPassthrough.frag");

    vertexBuffObj = InitiailizeVertexBuffer(vertexData, numberOfVertices, 24);
    indexBuffObj = InitalizeIndexBuffer(indexData, 36);
    vao1 = InitializeVertexArrayObject(vertexBuffObj, indexBuffObj,
                                       numberOfVertices);

    glm::mat4 CTCM = cameraToClipMatrixValues();

    enableFaceCulling();
    enableGLDepthTestAndDepthClamp();
    initializeCameraToClipMatrix(program, CTCM);

    Hierarchy armature;
    armature.theProgram = program;
    armature.vao = vao1;
    armature.modelToCameraMatrixUnif =
        glGetUniformLocation(program, "modelToCameraMatrix");

    glfwSetWindowUserPointer(window, &armature);

    // Main loop
    while (!glfwWindowShouldClose(window)) {

        nowTime = glfwGetTime();
        deltaTime = (nowTime - lastTime) / limitFPS;
        lastTime = nowTime;

        // Start the Dear ImGui frame
        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();

        if (show_main_window)
            mainWindow(&show_main_window, &show_demo_window);
        if (show_demo_window)
            ImGui::ShowDemoWindow(&show_demo_window);

        ImGui::Begin("Gay");
        ImGui::SliderFloat("X", &offsets.x, -5.0f, 5.0f);
        ImGui::SliderFloat("Y", &offsets.y, -5.0f, 5.0f);
        ImGui::SliderFloat("Z", &offsets.z, -5.0f, 5.0f);
        ImGui::End();

        ImGui::Render();

        // Regular Rendering
        // int w, h;
        // glfwGetWindowSize(window, &w, &h);
        // Reshape(w, h, program);
        display(armature);

        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            GLFWwindow *backup_current_context = glfwGetCurrentContext();
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
            glfwMakeContextCurrent(backup_current_context);
        }

        glfwPollEvents();
        if (glfwGetWindowAttrib(window, GLFW_ICONIFIED) != 0) {
            ImGui_ImplGlfw_Sleep(10);
            continue;
        }

        glfwSwapBuffers(window);
    }

    // Cleanup
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();

    // cleanup
    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}

