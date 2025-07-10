#include "mainRenderer.h"
#include <algorithm>
#include <fstream>
#include <sstream>
using namespace std;

void myGLClearError() {
    while (glGetError() != GL_NO_ERROR)
        ;
}
// Note that errors need to be converted to hexidecimal and looked up in gl.h
bool myGLLogCall(const char *function, const char *file, int line) {
    while (GLenum error = glGetError()) {
        std::cout << "[OpenGL Error] (Dec: " << error << " Hex: " << std::hex
                  << "x0" << error << "): " << function << " " << file << ":"
                  << line << std::endl;
        {
            }
        return false;
    }
    return true;
}

// This function serves to get vertex data into the gpus memory, not fomat it
GLuint InitiailizeVertexBuffer(const float vertexes[], const int verticeCount, const int colorCount) {
    GLuint vertexBufferObject;
    glGenBuffers(1, &vertexBufferObject);

    int arrayLen = 3 * verticeCount * sizeof(float);
    int colorLen = 4 * colorCount * sizeof(float);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
    glBufferData(GL_ARRAY_BUFFER, arrayLen+colorLen, vertexes,
                 GL_STATIC_DRAW);

    // cleanup unbinding, not necessary but reccomended
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    return vertexBufferObject;
}

GLuint InitalizeIndexBuffer(const GLushort indices[], const int verticeCount) {
    GLuint indexBufferObject;
    glGenBuffers(1, &indexBufferObject);

    int arrayLen = sizeof(GLushort) * 3 * verticeCount;
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBufferObject);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, arrayLen, indices,
                 GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    return indexBufferObject;
}

GLuint InitializeVertexArrayObject(GLuint vertexBufferObject,
                                                   GLuint indexBufferObject,
                                                   const int verticeCount) {
    GLuint vao;

    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);

    size_t colorDataOffset =  3 * verticeCount * sizeof(float);
    glBindBuffer(GL_ARRAY_BUFFER, vertexBufferObject);
    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, 0);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 0, (void *)colorDataOffset);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBufferObject);

    glBindVertexArray(0);
    return vao;
}

void enableFaceCulling() {
    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CW);
}

/*
void Reshape(const int w,const int h,const GLuint theProgram, const glm::mat4 cameraToClipMatrix) {
    cameraToClipMatrix[0].x = fFrustumScale * (h / (float)w);
    cameraToClipMatrix[1].y = fFrustumScale;

    glUseProgram(theProgram);
    glUniformMatrix4fv(cameraToClipMatrixUnif, 1, GL_FALSE,
                       glm::value_ptr(cameraToClipMatrix));
    glUseProgram(0);

    glViewport(0, 0, (GLsizei)w, (GLsizei)h);
}
*/

/* [[ SHADER STUFF ]] */

// Creates the shaders
GLuint InitializeProgram(const std::string &vertexShaderName,
                         const std::string &fragmentShaderName) {

    std::string strVertexShader = ImportShaderFromFile(vertexShaderName);

    std::string strFragmentShader = ImportShaderFromFile(fragmentShaderName);

    GLuint theProgram;
    std::vector<GLuint> shaderList;
    shaderList.push_back(CreateShader(GL_VERTEX_SHADER, strVertexShader));
    shaderList.push_back(CreateShader(GL_FRAGMENT_SHADER, strFragmentShader));

    theProgram = CreateProgram(shaderList);

    std::for_each(shaderList.begin(), shaderList.end(), glDeleteShader);

    return theProgram;
}

GLuint CreateShader(const GLenum eShaderType,
                    const std::string &strShaderFile) {
    GLuint shader = glCreateShader(eShaderType);
    const char *strFileData = strShaderFile.c_str();
    glShaderSource(shader, 1, &strFileData, NULL);

    glCompileShader(shader);

    GLint status;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &status);
    if (status == GL_FALSE) {
        GLint infoLogLength;
        glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLogLength);

        GLchar *strInfoLog = new GLchar[infoLogLength + 1];
        glGetShaderInfoLog(shader, infoLogLength, NULL, strInfoLog);

        const char *strShaderType = NULL;
        switch (eShaderType) {
            case GL_VERTEX_SHADER:
                strShaderType = "vertex";
                break;
            case GL_GEOMETRY_SHADER:
                strShaderType = "geometry";
                break;
            case GL_FRAGMENT_SHADER:
                strShaderType = "fragment";
                break;
        }
        fprintf(stderr, "Compile failure in %s shader:\n%s\n", strShaderType,
                strInfoLog);
        delete[] strInfoLog;
    }

    return shader;
}

GLuint CreateProgram(const std::vector<GLuint> &shaderList) {
    GLuint program = glCreateProgram();

    for (size_t iLoop = 0; iLoop < shaderList.size(); iLoop++) {
        glAttachShader(program, shaderList[iLoop]);
    }

    glLinkProgram(program);

    GLint status;
    glGetProgramiv(program, GL_LINK_STATUS, &status);
    if (status == GL_FALSE) {
        GLint infoLogLength;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &infoLogLength);

        GLchar *strInfoLog = new GLchar[infoLogLength + 1];
        glGetProgramInfoLog(program, infoLogLength, NULL, strInfoLog);
        fprintf(stderr, "Linker failure: %s\n", strInfoLog);
        delete[] strInfoLog;
    }

    for (size_t iLoop = 0; iLoop < shaderList.size(); iLoop++) {
        glDetachShader(program, shaderList[iLoop]);
    }

    return program;
}

std::string ImportShaderFromFile(const std::string &fileName) {
    std::ifstream file;
    std::ostringstream stringStream;
    std::string line;

    file.open(fileName);
    if (!file.good()) {
        cout << "Shader File did not exist";
        cout << "Path was CWD/src/shaders/" << fileName << endl;
        file.close();
        exit(1);
    }

    while (std::getline(file, line)) {
        stringStream << line << "\n";
    }

    file.close();
    cout << "Shader " << fileName << " read." << endl;

    return stringStream.str();
}

/* Rendering with Depth*/
void enableGLDepthTestAndDepthClamp() {
    glEnable(GL_DEPTH_CLAMP);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glDepthFunc(GL_LEQUAL);
    glDepthRange(0.0f, 1.0f);
}
