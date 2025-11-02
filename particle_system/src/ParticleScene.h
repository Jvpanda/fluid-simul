#include <CollisionGrid.h>
#include <CircleRenderer.h>
#include <particle.h>

class ParticleScene{
    public:
        ParticleScene();
        ~ParticleScene();

        int particleCount = 400;
        float circleSize = 0.02f;
        int circleResolution = 10;
        float particleSpacingMultiplier = 1.0f;
        float CollisionGridSmoothingRadius = 10.0f;

        bool start = false;
        bool frameByFrame = false;

        void Update(const double deltaTime);

    private:
        std::vector<glm::vec3> colors;
        // CollisionGrid collisionGrid;
        ParticleData particles;
        Circle_Renderer_Instance circleRenderer;

};

