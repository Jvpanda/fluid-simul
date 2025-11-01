#include "CircleRenderer.h"
#include "shader.h"
#include <iostream>

Circle_Renderer_Instance::Circle_Renderer_Instance(const float initialScale,
                                                   const int resolution) {
    initialize(initialScale, resolution);
}

Circle_Renderer_Instance::Circle_Renderer_Instance() {
}

Circle_Renderer_Instance::~Circle_Renderer_Instance() {
}

void Circle_Renderer_Instance::initVBO(std::vector<float> &vertices) {

    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float),
                 vertices.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void Circle_Renderer_Instance::initIBO(std::vector<GLushort> &indiceArray) {

    glGenBuffers(1, &IBO);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER,
                 indiceArray.size() * sizeof(unsigned short),
                 indiceArray.data(), GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}

void Circle_Renderer_Instance::initVAO(GLuint VBO, GLuint IBO) {
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBO);

    glBindVertexArray(0);
}

void populateVertexArray(std::vector<float> &arr, const float radius) {
    float twoPi = 3.14159f * 2.0f;
    float stepSize = twoPi / ((arr.size() - 2) / 2.0f);

    float step = 0.0f;

    arr[0] = 0.0f;
    arr[1] = 0.0f;

    for (int i = 2; i < arr.size(); i += 2) {
        arr[i] = radius * cos(step);
        arr[i + 1] = radius * sin(step);
        step += stepSize;
    }
}

void populateIndiceArray(std::vector<GLushort> &indiceArray) {

    int vertIndice = 0;
    // We go through everything but save the last one
    for (int i = 0; i < indiceArray.size() - 3; i += 3) {
        indiceArray[i] = 0;
        indiceArray[i + 1] = vertIndice + 1;
        indiceArray[i + 2] = vertIndice + 2;
        vertIndice++;
    }
    indiceArray[indiceArray.size() - 3] = 0;
    indiceArray[indiceArray.size() - 2] = vertIndice + 1;
    indiceArray[indiceArray.size() - 1] = 1;
}

void Circle_Renderer_Instance::initialize(const float initialScale,
                                          int verticeC) {

    verticeCount = verticeC;
    // Each pair is a coordinate to the vertice
    const int verticeArrayCount = verticeCount * 2;
    // Doesn't need a triangle because we connect back to the beginning with at
    // 0
    const int indexCount = (verticeCount * 3) - 3;

    std::vector<float> verticesCoordinates(verticeArrayCount);
    std::vector<GLushort> indiceArray(indexCount);

    populateVertexArray(verticesCoordinates, initialScale);
    populateIndiceArray(indiceArray);

    initVBO(verticesCoordinates);
    initIBO(indiceArray);
    initVAO(VBO, IBO);

    std::string cfp = __FILE__;
    for(int i = 0;i < 18; i++){
        cfp.pop_back();
    }

    shaderProgram = Shader::InitializeProgram(cfp + "shaders/fluidVert.vert",
                                              cfp + "shaders/standardFrag.frag");
    translationVecUniformLocation =
        glGetUniformLocation(shaderProgram, "translationVec");
}

void Circle_Renderer_Instance::Draw(float translationX[], float translationY[],
                                    int circleCount) {
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glBindVertexArray(VAO);
    glUseProgram(shaderProgram);

    for (int i = 0; i < circleCount; i++) {
        glUniform4f(translationVecUniformLocation, translationX[i],
                    translationY[i], 0.0f, 0.0f);
        // How many indices in our array we will iterate over vertice count
        // * 3
        //  20 vertices, 3 vertices per triangle, we don't need the last
        //  triangle
        glDrawElements(GL_TRIANGLES, (verticeCount * 3) - 3, GL_UNSIGNED_SHORT,
                       0);
    }

    glBindVertexArray(0);
    glUseProgram(0);
}

void Circle_Renderer_Instance::Draw(std::vector<float> &translationX,
                                    std::vector<float> &translationY) {
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glBindVertexArray(VAO);
    glUseProgram(shaderProgram);
    GLuint colorVecLocation = glGetUniformLocation(shaderProgram, "colorVec");

    for (int i = 0; i < translationX.size(); i++) {
        glUniform4f(translationVecUniformLocation, translationX[i],
                    translationY[i], 0.0f, 0.0f);
        glUniform4f(colorVecLocation, 0.0f, 1.0f, 1.0f, 1.0f);
        // How many indices in our array we will iterate over vertice count
        // * 3
        //  20 vertices, 3 vertices per triangle, we don't need the last
        //  triangle
        glDrawElements(GL_TRIANGLES, (verticeCount * 3) - 3, GL_UNSIGNED_SHORT,
                       0);
    }

    glBindVertexArray(0);
    glUseProgram(0);
}

void Circle_Renderer_Instance::DrawWithColor(std::vector<float> &translationX,
                                             std::vector<float> &translationY,
                                             std::vector<glm::vec3> &color) {
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glBindVertexArray(VAO);
    glUseProgram(shaderProgram);
    GLuint colorVecLocation = glGetUniformLocation(shaderProgram, "colorVec");

    for (int i = 0; i < translationX.size(); i++) {
        glUniform4f(translationVecUniformLocation, translationX[i],
                    translationY[i], 0.0f, 0.0f);
        glUniform4f(colorVecLocation, color[i].x, color[i].y, color[i].z, 1.0f);
        // How many indices in our array we will iterate over vertice count
        // * 3
        //  20 vertices, 3 vertices per triangle, we don't need the last
        //  triangle
        glDrawElements(GL_TRIANGLES, (verticeCount * 3) - 3, GL_UNSIGNED_SHORT,
                       0);
    }

    glBindVertexArray(0);
    glUseProgram(0);
}
