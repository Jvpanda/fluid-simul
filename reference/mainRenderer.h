#pragma once
#define GLFW_INCLUDE_NONE
#include <glad/glad.h>
#include <mat4x4.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <GLFW/glfw3.h>

#ifdef NOTGAY
#define ASSERT(x, msg) x
#define ErCheck(x) x
#else
#define ASSERT(x, message)                                                     \
    if (!(x)) {                                                                \
        std::cout << message << std::endl;                                     \
        exit(1);                                                               \
    }else{ \
        std::cout << "GOOD"; \
    }

#define ErCheck(x)                                                             \
    myGLClearError();                                                          \
    x;                                                                         \
    ASSERT(myGLLogCall(#x, __FILE__, __LINE__), "")
#endif

void myGLClearError();
bool myGLLogCall(const char *function, const char *file, int line);

// Vertex positions that will be drawn
/* It is a 4d position that includes x,y,z, and a clip space */

struct fCoordinates {
        float x = 0;
        float y = 0;
        float z = 0;
};

const std::string stdVertShader = "src/shaders/standardVert.vert";
const std::string stdFragShader = "src/shaders/standardFrag.frag";

GLuint InitiailizeVertexBuffer(const float vertexes[], const int verticeCount, const int colorCount);
GLuint InitalizeIndexBuffer(const GLushort indices[], const int verticeCount);

GLuint InitializeProgram(const std::string &vertexShaderName,
                         const std::string &fragmentShaderName);
GLuint CreateShader(const GLenum eShaderType, const std::string &strShaderFile);
GLuint CreateProgram(const std::vector<GLuint> &shaderList);
std::string ImportShaderFromFile(const std::string &filepath);

// void Reshape(const int w,const int h,const GLuint theProgram, const glm::mat4
// cameraToClipMatrix);
void enableFaceCulling();
void enableGLDepthTestAndDepthClamp();
GLuint InitializeVertexArrayObject(GLuint vertexBufferObject,
                                   GLuint indexBufferObject,
                                   const int verticeCount);
