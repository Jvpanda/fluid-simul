#include "ParticleScene.h"
#include "CircleRenderer.h"
#include "CollisionGrid.h"
#include "Physics.h"
#define debug

ParticleScene::ParticleScene()
    : particleCount(500), circleSize(0.01f), circleResolution(8) {
    circleRenderer.initialize(circleSize, circleResolution);
    particles.InitializeParticleVectors(particleCount);
    particles.CreateUniformParticleSpacing(
        circleSize, particleSpacingMultiplier, particleCount);
    // collisionGrid.initialize(CollisionGridSmoothingRadius, particleCount);
    colors.assign(particleCount, glm::vec3(1.0f, 1.0f, 1.0f));
}
ParticleScene::~ParticleScene() {
}

void ParticleScene::Update(const double deltaTime) {

    circleRenderer.DrawWithColor(particles.x, particles.y, colors);
    colors.assign(particleCount, glm::vec3(1.0f, 1.0f, 1.0f));
    CollisionGrid collisionGrid(particles.smoothingRadius, particleCount);

#ifdef debug
    if (!start)
        return;
#endif

    // Create predicted look ahead
    for (int i = 0; i < particleCount; i++) {
        // Note we need to turn up smoothing radius with a smaller amount of
        // particles in order for density to never be 0

        particles.vY[i] += particles.gravity * (float)deltaTime;
        particles.predictedX[i] =
            particles.x[i] + particles.vX[i] * (1.0f / 120.0f);

        particles.predictedY[i] =
            particles.y[i] + particles.vY[i] * (1.0f / 120.0f);
    }

    collisionGrid.create(particles.predictedX, particles.predictedY);

    // Calculate Densities
    for (int i = 0; i < particleCount; i++) {
        // densities[i] = CalculateDensity(i);
        particles.densities[i] = Physics::CalculateDensityWithSpatialHash(
                                     i, particles, collisionGrid) *
                                 100;

        if (i == 1) {
            collisionGrid.query(particles.x[i], particles.y[i],
                                particles.smoothingRadius);
            for (int j = 0; j < collisionGrid.querySize; j++) {
                colors[collisionGrid.querryIds[j]].x = 0.0f;
            }
            colors[i].x = 0.0f;
            colors[i].y = 0.0f;
        }

        // cout << densities[i] << " ";
    }

    // calculate and apply pressure force
    for (int i = 0; i < particleCount; i++) {
        // glm::vec2 pressureForce = CalculatePressureForce(i);
        glm::vec2 pressureForce =
            Physics::CalculatePressureForceWithSpatialHash(i, collisionGrid,
                                                           particles);

        float pressureAcceleration = pressureForce.x / particles.densities[i];
        particles.vX[i] += pressureAcceleration * (float)deltaTime;

        pressureAcceleration = pressureForce.y / particles.densities[i];
        particles.vY[i] += pressureAcceleration * (float)deltaTime;
    }

    // Apply new velocities
    for (int i = 0; i < particleCount; i++) {
        particles.x[i] += particles.vX[i] * (float)deltaTime;
        particles.y[i] += particles.vY[i] * (float)deltaTime;
        Physics::ResolveBoundsCollisions(i, particles);
    }

#ifdef debug
    if (frameByFrame)
        start = !start;
#endif
}
