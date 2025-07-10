#pragma once
#include <glad/glad.h>
#include <vector>

class Circle_Renderer_Instance {
    public:
        Circle_Renderer_Instance();
        Circle_Renderer_Instance( const float initialScale, int resolution);

        ~Circle_Renderer_Instance();


        void initialize(const float initialScale, int verticeC);

        void Draw(float translationX[], float translationY[], int circleCount);
        void Draw(std::vector<float> &translationX, std::vector<float> &translationY);

    private:
        int verticeCount;

        void initVBO(std::vector<float> &vertices);
        void initIBO(std::vector<GLushort> &indiceArray);
        void initVAO(GLuint VBO, GLuint IBO);

        GLuint VBO;
        GLuint IBO;
        GLuint VAO;

        GLuint shaderProgram;
        GLint translationVecUniformLocation;
};
