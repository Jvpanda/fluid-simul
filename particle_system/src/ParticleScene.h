#ifndef PARTICLE_SCENE_H
#define PARTICLE_SCENE_H

#include <CircleRenderer.h>
#include <CollisionGrid.h>
#include <particle.h>

class ParticleScene {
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
        ParticleData particles;

    private:
        std::vector<glm::vec3> colors;
        // CollisionGrid collisionGrid;
        Circle_Renderer_Instance circleRenderer;
};

#endif
