#include "hierarchy.h"
#include <gtc/type_ptr.hpp>
#include <iostream>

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
void initializeCameraToClipMatrix(const GLuint theProgram,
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
inline float DegToRad(float fAngDeg) {
    const float fDegToRad = 3.14159f * 2.0f / 360.0f;
    return fAngDeg * fDegToRad;
}

inline float Clamp(float fValue, float fMinValue, float fMaxValue) {
    if (fValue < fMinValue)
        return fMinValue;

    if (fValue > fMaxValue)
        return fMaxValue;

    return fValue;
}

glm::mat3 RotateX(float fAngDeg) {
    float fAngRad = DegToRad(fAngDeg);
    float fCos = cosf(fAngRad);
    float fSin = sinf(fAngRad);

    glm::mat3 theMat(1.0f);
    theMat[1].y = fCos;
    theMat[2].y = -fSin;
    theMat[1].z = fSin;
    theMat[2].z = fCos;
    return theMat;
}

glm::mat3 RotateY(float fAngDeg) {
    float fAngRad = DegToRad(fAngDeg);
    float fCos = cosf(fAngRad);
    float fSin = sinf(fAngRad);

    glm::mat3 theMat(1.0f);
    theMat[0].x = fCos;
    theMat[2].x = fSin;
    theMat[0].z = -fSin;
    theMat[2].z = fCos;
    return theMat;
}

glm::mat3 RotateZ(float fAngDeg) {
    float fAngRad = DegToRad(fAngDeg);
    float fCos = cosf(fAngRad);
    float fSin = sinf(fAngRad);

    glm::mat3 theMat(1.0f);
    theMat[0].x = fCos;
    theMat[1].x = -fSin;
    theMat[0].y = fSin;
    theMat[1].y = fCos;
    return theMat;
}

// MatrixStack
MatrixStack::MatrixStack() : m_currMat(1.0f) {
}

const glm::mat4 &MatrixStack::Top() {
    return m_currMat;
}

void MatrixStack::RotateX(float fAngDeg) {
    m_currMat = m_currMat * glm::mat4(::RotateX(fAngDeg));
}

void MatrixStack::RotateY(float fAngDeg) {
    m_currMat = m_currMat * glm::mat4(::RotateY(fAngDeg));
}

void MatrixStack::RotateZ(float fAngDeg) {
    m_currMat = m_currMat * glm::mat4(::RotateZ(fAngDeg));
}

void MatrixStack::Scale(const glm::vec3 &scaleVec) {
    glm::mat4 scaleMat(1.0f);
    scaleMat[0].x = scaleVec.x;
    scaleMat[1].y = scaleVec.y;
    scaleMat[2].z = scaleVec.z;

    m_currMat = m_currMat * scaleMat;
}

void MatrixStack::Translate(const glm::vec3 &offsetVec) {
    glm::mat4 translateMat(1.0f);
    translateMat[3] = glm::vec4(offsetVec, 1.0f);

    m_currMat = m_currMat * translateMat;
}

void MatrixStack::Push() {
    m_matrices.push(m_currMat);
}

void MatrixStack::Pop() {
    m_currMat = m_matrices.top();
    m_matrices.pop();
}

// Hierarchy
Hierarchy::Hierarchy()
    // Note to self, if posBase goes beyond zFar, then we'll no longer have
    // depth Checking
    : posBase(glm::vec3(3.0f, -5.0f, -40.0f)), angBase(-45.0f),
      posBaseLeft(glm::vec3(2.0f, 0.0f, 0.0f)),
      posBaseRight(glm::vec3(-2.0f, 0.0f, 0.0f)), scaleBaseZ(3.0f),
      angUpperArm(-33.75f), sizeUpperArm(9.0f),
      posLowerArm(glm::vec3(0.0f, 0.0f, 8.0f)), angLowerArm(146.25f),
      lenLowerArm(5.0f), widthLowerArm(1.5f),
      posWrist(glm::vec3(0.0f, 0.0f, 5.0f)), angWristRoll(0.0f),
      angWristPitch(67.5f), lenWrist(2.0f), widthWrist(2.0f),
      posLeftFinger(glm::vec3(1.0f, 0.0f, 1.0f)),
      posRightFinger(glm::vec3(-1.0f, 0.0f, 1.0f)), angFingerOpen(180.0f),
      lenFinger(2.0f), widthFinger(0.5f), angLowerFinger(45.0f) {
}

Hierarchy::~Hierarchy() {
}

void Hierarchy::Draw() {
    MatrixStack modelToCameraStack;

    glUseProgram(theProgram);
    glBindVertexArray(vao);
    /*Here's the general guideline,
        we position the new part
        we push the position onto the stack
        we scale and translate the part we need then draw it
        we pop to get to the original position back, we go to the next part
        We push the original again, but now we're on a new part
        So we rotate and translate and position this new part how we want
        We push again to save that new position
        we transform and draw
        we pop to get the new position and rotation of the new object which is relative
        to everything that came before it
        */
    //Btw Im assuming the stack is popping from the largest num
    /*Also I believe the reason we use a stack is because it's just a modular
        way to ustilize previous positions when needed without having to really
        think about it, though you don't technically need it, you just need the
        previous position*/


    // Create base and base transform parent, this is the first stack item
    // this is the "initial push"
    modelToCameraStack.Translate(glm::vec3(posBase));
    modelToCameraStack.RotateY(angBase);

    {
        // push base to stack, creating the initial stack parent
        modelToCameraStack.Push();
        // Create the new transform for the base left out of the current mat
        // which is not a part of the stack.
        // We transform this because we are reusing verts
        modelToCameraStack.Translate(posBaseLeft);
        modelToCameraStack.Scale(glm::vec3(1.0f, 1.0f, scaleBaseZ));
        // Push the matrix to the shader and draw
        glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                           glm::value_ptr(modelToCameraStack.Top()));
        glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT,
                       0);
        // Pop the top of the stack which makes our current mat the original one
        modelToCameraStack.Pop();
    }

    // Same thing here with the right base
    {
        modelToCameraStack.Push();
        modelToCameraStack.Translate(posBaseRight);
        modelToCameraStack.Scale(glm::vec3(1.0f, 1.0f, scaleBaseZ));
        glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                           glm::value_ptr(modelToCameraStack.Top()));
        glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT,
                       0);
        modelToCameraStack.Pop();
    }

    // Current stack size 0, current mat is the current posBase and andgle of base
    Hierarchy::DrawUpperArm(modelToCameraStack);

    glBindVertexArray(0);
    glUseProgram(0);
}

#define STANDARD_ANGLE_INCREMENT 11.25f
#define SMALL_ANGLE_INCREMENT 9.0f

void Hierarchy::AdjBase(bool bIncrement) {
    angBase +=
        bIncrement ? STANDARD_ANGLE_INCREMENT : -STANDARD_ANGLE_INCREMENT;
    angBase = fmodf(angBase, 360.0f);
}

void Hierarchy::AdjUpperArm(bool bIncrement) {
    angUpperArm +=
        bIncrement ? STANDARD_ANGLE_INCREMENT : -STANDARD_ANGLE_INCREMENT;
    angUpperArm = Clamp(angUpperArm, -90.0f, 0.0f);
}

void Hierarchy::AdjLowerArm(bool bIncrement) {
    angLowerArm +=
        bIncrement ? STANDARD_ANGLE_INCREMENT : -STANDARD_ANGLE_INCREMENT;
    angLowerArm = Clamp(angLowerArm, 0.0f, 146.25f);
}

void Hierarchy::AdjWristPitch(bool bIncrement) {
    angWristPitch +=
        bIncrement ? STANDARD_ANGLE_INCREMENT : -STANDARD_ANGLE_INCREMENT;
    angWristPitch = Clamp(angWristPitch, 0.0f, 90.0f);
}

void Hierarchy::AdjWristRoll(bool bIncrement) {
    angWristRoll +=
        bIncrement ? STANDARD_ANGLE_INCREMENT : -STANDARD_ANGLE_INCREMENT;
    angWristRoll = fmodf(angWristRoll, 360.0f);
}

void Hierarchy::AdjFingerOpen(bool bIncrement) {
    angFingerOpen +=
        bIncrement ? SMALL_ANGLE_INCREMENT : -SMALL_ANGLE_INCREMENT;
    angFingerOpen = Clamp(angFingerOpen, 9.0f, 180.0f);
}

void Hierarchy::WritePose() {
    printf("angBase:\t%f\n", angBase);
    printf("angUpperArm:\t%f\n", angUpperArm);
    printf("angLowerArm:\t%f\n", angLowerArm);
    printf("angWristPitch:\t%f\n", angWristPitch);
    printf("angWristRoll:\t%f\n", angWristRoll);
    printf("angFingerOpen:\t%f\n", angFingerOpen);
    printf("\n");
}

// private
void Hierarchy::DrawFingers(MatrixStack &modelToCameraStack) {
    // Push the wrist position
    modelToCameraStack.Push();
    modelToCameraStack.Translate(posLeftFinger);
    modelToCameraStack.RotateY(angFingerOpen);

    modelToCameraStack.Push();
    modelToCameraStack.Translate(glm::vec3(0.0f, 0.0f, lenFinger / 2.0f));
    modelToCameraStack.Scale(
        glm::vec3(widthFinger / 2.0f, widthFinger / 2.0f, lenFinger / 2.0f));
    glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                       glm::value_ptr(modelToCameraStack.Top()));
    glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT, 0);
    modelToCameraStack.Pop();

    {
        // Draw left lower finger
        modelToCameraStack.Push();
        modelToCameraStack.Translate(glm::vec3(0.0f, 0.0f, lenFinger));
        modelToCameraStack.RotateY(-angLowerFinger);

        modelToCameraStack.Push();
        modelToCameraStack.Translate(glm::vec3(0.0f, 0.0f, lenFinger / 2.0f));
        modelToCameraStack.Scale(glm::vec3(
            widthFinger / 2.0f, widthFinger / 2.0f, lenFinger / 2.0f));
        glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                           glm::value_ptr(modelToCameraStack.Top()));
        glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT,
                       0);

        /* Here's the magic sauce we pop three times here!!
            The reason we do this is so we get the current mat = wristPosition
            The top of the stack is the lowerarm position
            *we're popping the lower finger
            transform, lower finger position, and wrist position.
            */
        modelToCameraStack.Pop();

        modelToCameraStack.Pop();
    }

    modelToCameraStack.Pop();

    //Push the wrist position back on
    modelToCameraStack.Push();
    modelToCameraStack.Translate(posRightFinger);
    modelToCameraStack.RotateY(-angFingerOpen);

    modelToCameraStack.Push();
    modelToCameraStack.Translate(glm::vec3(0.0f, 0.0f, lenFinger / 2.0f));
    modelToCameraStack.Scale(
        glm::vec3(widthFinger / 2.0f, widthFinger / 2.0f, lenFinger / 2.0f));
    glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                       glm::value_ptr(modelToCameraStack.Top()));
    glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT, 0);
    modelToCameraStack.Pop();

    {
        // Draw right lower finger
        modelToCameraStack.Push();
        modelToCameraStack.Translate(glm::vec3(0.0f, 0.0f, lenFinger));
        modelToCameraStack.RotateY(angLowerFinger);

        modelToCameraStack.Push();
        modelToCameraStack.Translate(glm::vec3(0.0f, 0.0f, lenFinger / 2.0f));
        modelToCameraStack.Scale(glm::vec3(
            widthFinger / 2.0f, widthFinger / 2.0f, lenFinger / 2.0f));
        glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                           glm::value_ptr(modelToCameraStack.Top()));
        glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT,
                       0);
        //Same thing down here now we go back to the lower arm pos on top and current
        //mat = wrist position
        modelToCameraStack.Pop();

        modelToCameraStack.Pop();
    }

    modelToCameraStack.Pop();
}

void Hierarchy::DrawWrist(MatrixStack &modelToCameraStack) {
    //We push the translation and rotation of the lower arm
    modelToCameraStack.Push();
    //We translate and rotate the to the postition of the wrist
    modelToCameraStack.Translate(posWrist);
    modelToCameraStack.RotateZ(angWristRoll);
    modelToCameraStack.RotateX(angWristPitch);

    //We push this transformation of the wrist
    modelToCameraStack.Push();
    //Draw
    modelToCameraStack.Scale(
        glm::vec3(widthWrist / 2.0f, widthWrist / 2.0f, lenWrist / 2.0f));
    glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                       glm::value_ptr(modelToCameraStack.Top()));
    glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT, 0);
    //pop to get the position of the wrist back
    modelToCameraStack.Pop();

    //stack size = 3, current mat = current wrist position
    //stack 1 = original
    //stack 2 = upper arm rotation
    //stack 3 = lower arm position
    DrawFingers(modelToCameraStack);

    //lower arm pos is popped, now stack = 3-1
    modelToCameraStack.Pop();
}

void Hierarchy::DrawLowerArm(MatrixStack &modelToCameraStack) {
    //We have the retained x rotation and we push it onto the stack
    modelToCameraStack.Push();
    //We transform relative to the retained x rotation on the current mat
    modelToCameraStack.Translate(posLowerArm);
    modelToCameraStack.RotateX(angLowerArm);

    //We push the new rotations onto the stack
    modelToCameraStack.Push();
    //We transform to and draw the new piece
    modelToCameraStack.Translate(glm::vec3(0.0f, 0.0f, lenLowerArm / 2.0f));
    modelToCameraStack.Scale(glm::vec3(
        widthLowerArm / 2.0f, widthLowerArm / 2.0f, lenLowerArm / 2.0f));
    glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                       glm::value_ptr(modelToCameraStack.Top()));
    glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT, 0);
    //We pop and the current mat becomes the translated and rotation from before
    modelToCameraStack.Pop();

    //Stack size = 2, current mat is the translation and rot of the lower arm
    //stack 1 is the original base rotation and translation
    //stack 2 is the rotation x of the upper arm
    DrawWrist(modelToCameraStack);


    //rotation upper arm pos is popped stack = 2-1
    modelToCameraStack.Pop();
}

void Hierarchy::DrawUpperArm(MatrixStack &modelToCameraStack) {
    //Push the parent mat onto the stack, which is actually the original base mat
    modelToCameraStack.Push();
    //rotate the upper arm to the wanted upper arm x position
    modelToCameraStack.RotateX(angUpperArm);

    {
        //We push again, so now we have the initial base and the arm x pos
        modelToCameraStack.Push();
        //Same stuff, transform and draw using the current mat
        modelToCameraStack.Translate(
            glm::vec3(0.0f, 0.0f, (sizeUpperArm / 2.0f) - 1.0f));
        modelToCameraStack.Scale(glm::vec3(1.0f, 1.0f, sizeUpperArm / 2.0f));
        glUniformMatrix4fv(modelToCameraMatrixUnif, 1, GL_FALSE,
                           glm::value_ptr(modelToCameraStack.Top()));
        glDrawElements(GL_TRIANGLES, ARRAY_COUNT(indexData), GL_UNSIGNED_SHORT,
                       0);
        //We pop once and change current mat to the state before the transform
        //So we retain the X rotation
        modelToCameraStack.Pop();
    }

    //Using the retained x location we go further down the rabbit hole
    //Stack size 1, current mat is the Rotation X from the original base
    //stack 1 is the original base
    DrawLowerArm(modelToCameraStack);

    // base is popped stack = 1-1
    modelToCameraStack.Pop();
}

void display(Hierarchy &armature) {
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);
    glClearDepth(1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    armature.Draw();
}

void Hierarchy::hierarchy_key_callback(int key, int scancode, int action,
                                       int mods) {
    std::cout << "Key: " << key << std::endl;
    std::cout << "action: " << action << std::endl;
    //std::cout << scancode << std::endl;
    switch (key) {
        case 'A':
            if (action == GLFW_PRESS || action == GLFW_REPEAT)
                AdjBase(true);
            break;
        case 'D':
            AdjBase(false);
            break;
        case 'W':
            AdjUpperArm(false);
            break;
        case 'S':
            AdjUpperArm(true);
            break;
        case 'R':
            AdjLowerArm(false);
            break;
        case 'F':
            AdjLowerArm(true);
            break;
        case 'T':
            AdjWristPitch(false);
            break;
        case 'G':
            AdjWristPitch(true);
            break;
        case 'Z':
            AdjWristRoll(true);
            break;
        case 'C':
            AdjWristRoll(false);
            break;
        case 'Q':
            AdjFingerOpen(true);
            break;
        case 'E':
            AdjFingerOpen(false);
            break;
        case ' ':
            WritePose();
            break;
    }
}
