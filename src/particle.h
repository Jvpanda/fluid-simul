#pragma once
#include "rendering/CircleRenderer.h"
#include <vector>
#include <vec2.hpp>

class ParticleData {
    public:
        ParticleData();
        ~ParticleData();

        bool start = false;
        bool frameByFrame = false;
        int particleCount = 400;
        float circleSize = 0.01f;
        int circleResolution = 10;
        float particleSpacingMultiplier = 1.0f;

        float gravity = -9.8f;
        // float gravity = -5.8f;
        float collisionDampening = 0.95f;
        const float mass = 1.0f;
        float smoothingRadius = 2.7f;

        float targetDensity = 1.0f;
        float pressureMultiplier = 0.01f;

        // x,y are coords, v are velocities
        std::vector<float> x;
        std::vector<float> y;
        std::vector<float> vX;
        std::vector<float> vY;

        std::vector<float> densities;

        std::vector<float> predictedX;
        std::vector<float> predictedY;

        void InitializeParticleData();
        void CreateParticleSpacing();
        void CreateRandomParticleSpacing();

        float smoothingKernel(const float radius, const float dst);
        float smoothingKernelDerivative(const float radius, const float dst);
        float CalculateDensity(const int index);
        float ConvertDensityToPressure(const float density);
        float CalculateSharedPressure(const float densityA,
                                      const float densityB);
        glm::vec2 CalculatePressureForce(const int index);

        void ResolveCollisions(const int index);
        void Update(const double deltaTime);

    private:
        Circle_Renderer_Instance circleRenderer;
};

/*
    -9
    0.287
    1.0
    0.5
    2.0 is cool

    This is exactly what I was looking for
    0
    .95
    0.010
    0.120
    1.000

    Interesting exactly what I wanted with the water like effects
    -9.8
    0.078
    100
    0.240
    178

    Or
    200
    0.4
    200

    400
    2
    1000 super interesting

    No grav
    400
    2
    200

    finally last
    4
    240
    -6

    actually
    size 0.2 res 18
    -1 grav
    1
    0.04
    1 is the most fluid like

    Last:
    smoothing radius 0.04 at 0.2 size seems like a great starting point
    */
