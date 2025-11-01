#pragma once
#include <glad/glad.h>
#include <string>

namespace Shader{
GLuint InitializeProgram(const std::string &vertexShaderName,
                         const std::string &fragmentShaderName);
};
