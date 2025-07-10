#include "tut6.h"
#include "GLFW/glfw3.h"
#include <gtc/type_ptr.hpp>
#include <vec3.hpp>

float CalcFrustumScale(float fFovDeg) {
    const float degToRad = 3.14159f * 2.0f / 360.0f;
    float fFovRad = fFovDeg * degToRad;
    return 1.0f / tan(fFovRad / 2.0f);
}

glm::mat4 cameraToClipMatrixValues() {
    glm::mat4 cameraToClipMatrix(0.0f);
    const float fFrustumScale = CalcFrustumScale(45.0f);

    float fzNear = 1.0f;
    float fzFar = 45.0f;

    cameraToClipMatrix[0].x = fFrustumScale;
    cameraToClipMatrix[1].y = fFrustumScale;
    cameraToClipMatrix[2].z = (fzFar + fzNear) / (fzNear - fzFar);
    cameraToClipMatrix[2].w = -1.0f;
    cameraToClipMatrix[3].z = (2 * fzFar * fzNear) / (fzNear - fzFar);

    return cameraToClipMatrix;
}

// This is just the perspective matrix. Going from camera to clip space
void initializeCameraToClipMatrixTut6(const GLuint theProgram,
                                      const glm::mat4 cameraToClipMatrix) {
    GLint cameraToClipMatrixUnif =
        glGetUniformLocation(theProgram, "cameraToClipMatrix");

    glUseProgram(theProgram);
    glUniformMatrix4fv(cameraToClipMatrixUnif, 1, GL_FALSE,
                       glm::value_ptr(cameraToClipMatrix));
    glUseProgram(0);
}

float CalcLerpFactor(float fElapsedTime, float fLoopDuration) {
    float fValue = fmodf(fElapsedTime, fLoopDuration) / fLoopDuration;
    if (fValue > 0.5f)
        fValue = 1.0f - fValue;

    return fValue * 2.0f;
}

/* OFFSET STUFF */
glm::vec3 StationaryOffset(float fElapsedTime) {
    return glm::vec3(0.0f, 0.0f, -20.0f);
}

glm::vec3 Gravity(float fElapsedTime) {
    // Unless I have delta time and the ability to store velocity and add to it,
    // it won't quite work
    glm::vec3 startingPos(0.0f, 10.0f, -20.0f);
    const float fLoopDuration = 3.0f;
    const float accelaration = 9.8f;
    float velocity = 0;

    float fCurrTimeThroughLoop = fmodf(fElapsedTime, fLoopDuration);
    velocity += fCurrTimeThroughLoop * accelaration;

    return glm::vec3(cos(fCurrTimeThroughLoop * velocity),
                     -fCurrTimeThroughLoop * velocity,
                     fCurrTimeThroughLoop * -velocity) +
           startingPos;
}

glm::vec3 OvalOffset(float fElapsedTime) {
    const float fLoopDuration = 3.0f;
    const float fScale = 3.14159f * 2.0f / fLoopDuration;

    float fCurrTimeThroughLoop = fmodf(fElapsedTime, fLoopDuration);

    return glm::vec3(cosf(fCurrTimeThroughLoop * fScale) * 4.f,
                     sinf(fCurrTimeThroughLoop * fScale) * 6.f, -20.0f);
}

glm::vec3 BottomCircleOffset(float fElapsedTime) {
    const float fLoopDuration = 12.0f;
    const float fScale = 3.14159f * 2.0f / fLoopDuration;

    float fCurrTimeThroughLoop = fmodf(fElapsedTime, fLoopDuration);

    return glm::vec3(cosf(fCurrTimeThroughLoop * fScale) * 5.f, -3.5f,
                     sinf(fCurrTimeThroughLoop * fScale) * 5.f - 20.0f);
}

/* SCALING STUFF */

glm::vec3 NullScale(float fElapsedTime) {
    return glm::vec3(1.0f, 1.0f, 1.0f);
}

glm::vec3 StaticUniformScale(float fElapsedTime) {
    return glm::vec3(4.0f, 4.0f, 4.0f);
}

glm::vec3 StaticNonUniformScale(float fElapsedTime) {
    return glm::vec3(0.5f, 1.0f, 10.0f);
}

glm::vec3 DynamicUniformScale(float fElapsedTime) {
    const float fLoopDuration = 3.0f;

    return glm::vec3(
        glm::mix(1.0f, 4.0f, CalcLerpFactor(fElapsedTime, fLoopDuration)));
}

glm::vec3 DynamicNonUniformScale(float fElapsedTime) {
    const float fXLoopDuration = 3.0f;
    const float fZLoopDuration = 5.0f;

    return glm::vec3(
        glm::mix(1.0f, 0.5f, CalcLerpFactor(fElapsedTime, fXLoopDuration)),
        1.0f,
        glm::mix(1.0f, 10.0f, CalcLerpFactor(fElapsedTime, fZLoopDuration)));
}

/* ROTATION STUFF */

glm::mat3 NullRotation(float fElapsedTime) {
    return glm::mat3(1.0f);
}

float ComputeAngleRad(float fElapsedTime, float fLoopDuration) {
    const float fScale = 3.14159f * 2.0f / fLoopDuration;
    float fCurrTimeThroughLoop = fmodf(fElapsedTime, fLoopDuration);
    return fCurrTimeThroughLoop * fScale;
}

glm::mat3 RotateX(float fElapsedTime) {
    float fAngRad = ComputeAngleRad(fElapsedTime, 3.0);
    float fCos = cosf(fAngRad);
    float fSin = sinf(fAngRad);

    glm::mat3 theMat(1.0f);
    theMat[1].y = fCos;
    theMat[2].y = -fSin;
    theMat[1].z = fSin;
    theMat[2].z = fCos;
    return theMat;
}

glm::mat3 RotateY(float fElapsedTime) {
    float fAngRad = ComputeAngleRad(fElapsedTime, 2.0);
    float fCos = cosf(fAngRad);
    float fSin = sinf(fAngRad);

    glm::mat3 theMat(1.0f);
    theMat[0].x = fCos;
    theMat[2].x = fSin;
    theMat[0].z = -fSin;
    theMat[2].z = fCos;
    return theMat;
}

glm::mat3 RotateZ(float fElapsedTime) {
    float fAngRad = ComputeAngleRad(fElapsedTime, 2.0);
    float fCos = cosf(fAngRad);
    float fSin = sinf(fAngRad);

    glm::mat3 theMat(1.0f);
    theMat[0].x = fCos;
    theMat[1].x = -fSin;
    theMat[0].y = fSin;
    theMat[1].y = fCos;
    return theMat;
}

glm::mat3 RotateAxis(float fElapsedTime) {
    float fAngRad = ComputeAngleRad(fElapsedTime, 2.0);
    float fCos = cosf(fAngRad);
    float fInvCos = 1.0f - fCos;
    float fSin = sinf(fAngRad);
    float fInvSin = 1.0f - fSin;

    glm::vec3 axis(1.0f, 1.0f, 1.0f);
    axis = glm::normalize(axis);

    glm::mat3 theMat(1.0f);
    theMat[0].x = (axis.x * axis.x) + ((1 - axis.x * axis.x) * fCos);
    theMat[1].x = axis.x * axis.y * (fInvCos) - (axis.z * fSin);
    theMat[2].x = axis.x * axis.z * (fInvCos) + (axis.y * fSin);

    theMat[0].y = axis.x * axis.y * (fInvCos) + (axis.z * fSin);
    theMat[1].y = (axis.y * axis.y) + ((1 - axis.y * axis.y) * fCos);
    theMat[2].y = axis.y * axis.z * (fInvCos) - (axis.x * fSin);

    theMat[0].z = axis.x * axis.z * (fInvCos) - (axis.y * fSin);
    theMat[1].z = axis.y * axis.z * (fInvCos) + (axis.x * fSin);
    theMat[2].z = (axis.z * axis.z) + ((1 - axis.z * axis.z) * fCos);
    return theMat;
}

/* Uses a function pointer call back that takes a float. This float is then
    referenced as fElapsedTimea when constructing the matrix, a vec 3 is created
    and returned to create a vec 4 with W as 1.0f
    This then sets the 4th column because it's column major order, which turns
    the identity matrix into a translation matrix
    It then returns the matrix
    */
struct Instance {
        // Scale stuff was added after the fact but it still works
        typedef glm::vec3 (*OffsetFunc)(float);
        typedef glm::vec3 (*ScaleFunc)(float);
        typedef glm::mat3 (*RotationFunc)(float);

        OffsetFunc CalcOffset;
        ScaleFunc CalcScale;
        RotationFunc CalcRotation;

        glm::mat4 ConstructMatrix(float fElapsedTime) {
            glm::mat4 theMat(1.0f);

            theMat[3] = glm::vec4(CalcOffset(fElapsedTime), 1.0f);

            return theMat;
        }

        glm::mat4 ConstructScaleTranslationMatrix(float fElapsedTime) {
            glm::vec3 theScale = CalcScale(fElapsedTime);
            glm::mat4 theMat(1.0f);
            theMat[0].x = theScale.x;
            theMat[1].y = theScale.y;
            theMat[2].z = theScale.z;
            theMat[3] = glm::vec4(CalcOffset(fElapsedTime), 1.0f);

            return theMat;
        }
        glm::mat4 ConstructRotationMatrix(float fElapsedTime) {
            const glm::mat3 &rotMatrix = CalcRotation(fElapsedTime);
            glm::mat4 theMat(rotMatrix);
            theMat[3] = glm::vec4(CalcOffset(fElapsedTime), 1.0f);

            return theMat;
        }
};

/* Sorrounding the function pointers in {} is syntactic sugar
    kind of. The thing is we're using an aggregate initializer list
    Basically it takes the first variable and set's its value
    to whatever initializers you set it to. The Curly brackets are a convention
    of this aggregate init as generally speaking, this is not construction of
    an object
    */
Instance g_instanceList[] = {
    {StationaryOffset, DynamicUniformScale, RotateAxis},
    {OvalOffset, NullScale, RotateX},
    {BottomCircleOffset, DynamicNonUniformScale, RotateY},
    {Gravity, StaticUniformScale, RotateZ},
};

void displayTut6(const GLuint theProgram, const GLuint vao) {
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClearDepth(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(theProgram);
    // Again this should be found differently later but for now it's like this
    GLuint modelToCameraMatrixUnif =
        glGetUniformLocation(theProgram, "modelToCameraMatrix");

    glBindVertexArray(vao);

    float fElapsedTime = (float)glfwGetTime();
    for (int iLoop = 0; iLoop < ARRAY_COUNT(g_instanceList); iLoop++) {
        Instance &currInst = g_instanceList[iLoop];
        const glm::mat4 &transformMatrix =
            currInst.ConstructRotationMatrix(fElapsedTime);

        glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                           glm::value_ptr(transformMatrix));
        glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT,
                       0);
    }

    glBindVertexArray(0);
    glUseProgram(0);
}
