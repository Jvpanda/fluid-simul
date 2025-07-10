#pragma once
#include <glad/glad.h>
#include <iostream>
#include <string.h>

namespace Shader{
GLuint InitializeProgram(const std::string &vertexShaderName,
                         const std::string &fragmentShaderName);
};
