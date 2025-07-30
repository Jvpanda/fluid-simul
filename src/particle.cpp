#include "particle.h"
#include "CollisionGrid.h"
#include "ext/vector_float2.hpp"
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>
#define debug
using namespace std;

const float PI = 3.14159265358979323846f;

ParticleData::ParticleData() {
}
ParticleData::~ParticleData() {
}

/* [Particles Setup] */
void ParticleData::CreateParticleSpacing() {
    srand((unsigned int)time(0));
    float particleSpacing = circleSize * 2 * particleSpacingMultiplier;
    float currentXCoord = -0.5f;
    float currentYCoord = 0.5f;
    int i = 0;
    int perRow = (int)sqrt(particleCount);

    while (i < particleCount) {
        if (i % perRow == 0) {
            currentXCoord = -0.5f;
            currentYCoord -= particleSpacing;
        }

        x[i] = currentXCoord;
        y[i] = currentYCoord;
        currentXCoord += particleSpacing;
        i++;
    }
}

void ParticleData::CreateRandomParticleSpacing() {
    srand((unsigned int)time(0));
    int random = 0;
    for (int i = 0; i < particleCount; i++) {
        random = rand() % 200 - 100;
        x[i] = (float)random / 100.0f;
        random = rand() % 200 - 100;
        y[i] = (float)random / 100.0f;
    }
}

void ParticleData::InitializeParticleData() {
    circleRenderer.initialize(circleSize, circleResolution);

    x.resize(particleCount);
    y.resize(particleCount);
    vX.resize(particleCount);
    vY.resize(particleCount);
    densities.resize(particleCount);
    predictedX.resize(particleCount);
    predictedY.resize(particleCount);

    x.assign(particleCount, 0.0f);
    y.assign(particleCount, 0.0f);
    vX.assign(particleCount, 0.0f);
    vY.assign(particleCount, 0.0f);
    densities.assign(particleCount, 0.0f);
    predictedX.assign(particleCount, 0.0f);
    predictedY.assign(particleCount, 0.0f);

    CreateRandomParticleSpacing();
}

/* [Collisions and Update] */
void ParticleData::ResolveCollisions(const int index) {
    // Might need to use predicted values later
    if (abs(y[index]) > 1.0f) {
        y[index] = copysign(1.0f, y[index]);
        vY[index] = -vY[index] * collisionDampening;
    }
    if (abs(x[index]) > 1.0f) {
        x[index] = copysign(1.0f, x[index]);
        vX[index] = -vX[index] * collisionDampening;
    }
}

float ParticleData::smoothingKernel(const float smoothRadius,
                                    const float distance) {
    if (distance >= smoothRadius)
        return 0.0f;

    float volume = PI * pow(smoothRadius, 4.0f) / 6.0f;
    return (smoothRadius - distance) * (smoothRadius - distance) / volume;
}

float ParticleData::smoothingKernelDerivative(const float smoothRadius,
                                              const float distance) {
    if (distance >= smoothRadius)
        return 0.0f;

    float scale = 12.0f / (PI * pow(smoothRadius, 4.0f));
    return (distance - smoothRadius) * scale;
}

float ParticleData::CalculateDensity(const int index) {
    float density = 0;

    for (int i = 0; i < particleCount; i++) {
        float dst = hypot(predictedX[index] - predictedX[i],
                          predictedY[index] - predictedY[i]);
        float influence = smoothingKernel(smoothingRadius, dst);
        density += mass * influence;
    }
    return density;
}

float ParticleData::ConvertDensityToPressure(const float density) {
    // This represents more of a gas than anything
    float densityError = density - targetDensity;
    float pressure = densityError * pressureMultiplier;
    return pressure;
}

float ParticleData::CalculateSharedPressure(const float densityA,
                                            const float densityB) {
    float pressureA = ConvertDensityToPressure(densityA);
    float pressureB = ConvertDensityToPressure(densityB);
    return (pressureA + pressureB) / 2;
}

glm::vec2 ParticleData::CalculatePressureForce(const int index) {
    // In general properties can be calculated with a similar algorithm
    glm::vec2 pressureForce(0.0f, 0.0f);
    for (int i = 0; i < particleCount; i++) {
        if (i == index)
            continue;

        float dist = hypot(predictedX[i] - predictedX[index],
                           predictedY[i] - predictedY[index]);
        float dirX;
        float dirY;

        if (dist <= 0) {
            float random = ((float)(rand() % 2000)) / 1000.0f - 1.0f;
            dirX = random;
            random = ((float)(rand() % 2000)) / 1000.0f - 1.0f;
            dirY = random;
        } else {
            dirX = (predictedX[i] - predictedX[index]) / dist;
            dirY = (predictedY[i] - predictedY[index]) / dist;
        }

        float slope = smoothingKernelDerivative(smoothingRadius, dist);
        float density = densities[i];
        float sharedPressure =
            CalculateSharedPressure(density, densities[index]);
        pressureForce.x += sharedPressure * dirX * slope * mass / density;
        pressureForce.y += sharedPressure * dirY * slope * mass / density;

        /*cout << "DirX: " << dirX << " DirY: " << dirY << " Dist: " << dist
             << endl
             << "PX: " << pressureForce.x << " PY: " << pressureForce.y << endl
             << "slope: " << slope << " Density: " << density
             << " sharedPressure: " << sharedPressure << endl
             << "Mass: " << mass << " vX: " << vX[i] << endl
             << endl;
             */
    }
    return pressureForce;
}

void ParticleData::Update(const double deltaTime) {

    circleRenderer.Draw(x, y);

#ifdef debug
    if (!start)
        return;
#endif
    CollisionGrid newCollisionGridTest(1, particleCount);
    newCollisionGridTest.create(x, y);

    for (int i = 0; i < particleCount; i++) {
        // Note we need to turn up smoothing radius with a smaller amount of
        // particles in order for density to never be 0

        vY[i] += gravity * (float)deltaTime;
        predictedX[i] = x[i] + vX[i] * (float)deltaTime;
        predictedY[i] = y[i] + vY[i] * (float)deltaTime;
    }

    for (int i = 0; i < particleCount; i++) {
        densities[i] = CalculateDensity(i);
    }

    for (int i = 0; i < particleCount; i++) {
        glm::vec2 pressureForce = CalculatePressureForce(i);

        float pressureAcceleration = pressureForce.x / densities[i];
        vX[i] += pressureAcceleration * (float)deltaTime;

        pressureAcceleration = pressureForce.y / densities[i];
        vY[i] += pressureAcceleration * (float)deltaTime;

        /*
        if (i == 0) {
            cout << "Density: " << densities[i] << ", PressureForce: ("
                 << pressureForce.x << ", " << pressureForce.y << ")" << endl;
        }
        */
    }

    for (int i = 0; i < particleCount; i++) {
        x[i] += vX[i] * (float)deltaTime;
        y[i] += vY[i] * (float)deltaTime;
        ResolveCollisions(i);
    }

    for (int i = 0; i < particleCount; i++) {
        newCollisionGridTest.query(predictedX[i], predictedY[i],
                                   smoothingRadius);

        if (i == 5) {
            for (int k = 0; k < newCollisionGridTest.querySize; k++) {
                cout << newCollisionGridTest.querryIds[k] << ", ";
            }
        }

    }

#ifdef debug
    if (frameByFrame)
        start = !start;
#endif
}
