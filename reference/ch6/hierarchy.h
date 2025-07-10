#pragma once
#include "../mainRenderer.h"
#include <stack>
#define ARRAY_COUNT(array)                                                     \
    (sizeof(array) /                                                           \
     (sizeof(array[0]) * (sizeof(array) != sizeof(void *) ||                   \
                          sizeof(array[0]) <= sizeof(void *))))

const int numberOfVertices = 24;

#define RED_COLOR 1.0f, 0.0f, 0.0f, 1.0f
#define GREEN_COLOR 0.0f, 1.0f, 0.0f, 1.0f
#define BLUE_COLOR 0.0f, 0.0f, 1.0f, 1.0f

#define YELLOW_COLOR 1.0f, 1.0f, 0.0f, 1.0f
#define CYAN_COLOR 0.0f, 1.0f, 1.0f, 1.0f
#define MAGENTA_COLOR 1.0f, 0.0f, 1.0f, 1.0f

// clang-format off
const float vertexData[] =
{
	//Front
	+1.0f, +1.0f, +1.0f,
	+1.0f, -1.0f, +1.0f,
	-1.0f, -1.0f, +1.0f,
	-1.0f, +1.0f, +1.0f,

	//Top
	+1.0f, +1.0f, +1.0f,
	-1.0f, +1.0f, +1.0f,
	-1.0f, +1.0f, -1.0f,
	+1.0f, +1.0f, -1.0f,

	//Left
	+1.0f, +1.0f, +1.0f,
	+1.0f, +1.0f, -1.0f,
	+1.0f, -1.0f, -1.0f,
	+1.0f, -1.0f, +1.0f,

	//Back
	+1.0f, +1.0f, -1.0f,
	-1.0f, +1.0f, -1.0f,
	-1.0f, -1.0f, -1.0f,
	+1.0f, -1.0f, -1.0f,

	//Bottom
	+1.0f, -1.0f, +1.0f,
	+1.0f, -1.0f, -1.0f,
	-1.0f, -1.0f, -1.0f,
	-1.0f, -1.0f, +1.0f,

	//Right
	-1.0f, +1.0f, +1.0f,
	-1.0f, -1.0f, +1.0f,
	-1.0f, -1.0f, -1.0f,
	-1.0f, +1.0f, -1.0f,


	GREEN_COLOR,
	GREEN_COLOR,
	GREEN_COLOR,
	GREEN_COLOR,

	BLUE_COLOR,
	BLUE_COLOR,
	BLUE_COLOR,
	BLUE_COLOR,

	RED_COLOR,
	RED_COLOR,
	RED_COLOR,
	RED_COLOR,

	YELLOW_COLOR,
	YELLOW_COLOR,
	YELLOW_COLOR,
	YELLOW_COLOR,

	CYAN_COLOR,
	CYAN_COLOR,
	CYAN_COLOR,
	CYAN_COLOR,

	MAGENTA_COLOR,
	MAGENTA_COLOR,
	MAGENTA_COLOR,
	MAGENTA_COLOR,
};

const GLushort indexData[] =
{
	0, 1, 2,
	2, 3, 0,

	4, 5, 6,
	6, 7, 4,

	8, 9, 10,
	10, 11, 8,

	12, 13, 14,
	14, 15, 12,

	16, 17, 18,
	18, 19, 16,

	20, 21, 22,
	22, 23, 20,
};
// clang-format on

glm::mat4 cameraToClipMatrixValues();
void initializeCameraToClipMatrix(const GLuint theProgram,
                                  const glm::mat4 cameraToClipMatrix);

class MatrixStack {
    public:
        MatrixStack();
        const glm::mat4 &Top();
        void RotateX(float fAngDeg);
        void RotateY(float fAngDeg);
        void RotateZ(float fAngDeg);
        void Scale(const glm::vec3 &scaleVec);
        void Translate(const glm::vec3 &offsetVec);
        void Push();
        void Pop();
        std::stack<glm::mat4> m_matrices;

    private:
        glm::mat4 m_currMat;
};
class Hierarchy {
    public:
        Hierarchy();
        ~Hierarchy();
        GLuint theProgram;
        GLuint vao;
        GLint modelToCameraMatrixUnif;
        void AdjBase(bool bIncrement);
        void AdjUpperArm(bool bIncrement);
        void AdjLowerArm(bool bIncrement);
        void AdjWristPitch(bool bIncrement);
        void AdjWristRoll(bool bIncrement);
        void AdjFingerOpen(bool bIncrement);
        void WritePose();

        void Draw();
        void DrawFingers(MatrixStack &modelToCameraStack);
        void DrawWrist(MatrixStack &modelToCameraStack);
        void DrawLowerArm(MatrixStack &modelToCameraStack);
        void DrawUpperArm(MatrixStack &modelToCameraStack);

        void hierarchy_key_callback(int key, int scancode, int action,
                                    int mods);

    private:
        glm::vec3 posBase;
        float angBase;

        glm::vec3 posBaseLeft, posBaseRight;
        float scaleBaseZ;

        float angUpperArm;
        float sizeUpperArm;

        glm::vec3 posLowerArm;
        float angLowerArm;
        float lenLowerArm;
        float widthLowerArm;

        glm::vec3 posWrist;
        float angWristRoll;
        float angWristPitch;
        float lenWrist;
        float widthWrist;

        glm::vec3 posLeftFinger, posRightFinger;
        float angFingerOpen;
        float lenFinger;
        float widthFinger;
        float angLowerFinger;
};

void display(Hierarchy &armature);
