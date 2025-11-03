#include "Physics.h"
#include "particle.h"
#include <cmath>
#include <iostream>
using namespace std;

const float PI = 3.14159265358979323846f;

/* Calculating Densities */
float Physics::smoothingKernel(const float smoothRadius, const float distance) {
    if (distance >= smoothRadius)
        return 0.0f;

    float volume = PI * pow(smoothRadius, 4.0f) / 6.0f;
    return (smoothRadius - distance) * (smoothRadius - distance) / volume;
}

float Physics::CalculateDensityWithSpatialHash(const int index,
                                               const ParticleData &pData,
                                               CollisionGrid &collisionGrid) {
    float density = 0;
    collisionGrid.query(pData.predictedX[index], pData.predictedY[index],
                        pData.smoothingRadius);

    for (int i = 0; i < collisionGrid.querySize; i++) {
        float dst = hypot(pData.predictedX[index] -
                              pData.predictedX[collisionGrid.querryIds[i]],
                          pData.predictedY[index] -
                              pData.predictedY[collisionGrid.querryIds[i]]);
        float influence = smoothingKernel(pData.smoothingRadius, dst);
        density += pData.mass * influence;
    }

    return density += pData.restDensity;
}

/* Calculating Pressure Force*/

float Physics::smoothingKernelDerivative(const float smoothRadius,
                                         const float distance) {
    if (distance >= smoothRadius)
        return 0.0f;
    float scale = 12.0f / (PI * pow(smoothRadius, 4.0f));
    return (distance - smoothRadius) * scale;
}

// This represents more of a gas than anything
float Physics::ConvertDensityToPressure(const float density,
                                        const float targetDensity,
                                        const float pressureMultiplier) {
    float densityError = density - targetDensity;
    float pressure = densityError * pressureMultiplier;
    return pressure;
}

float Physics::CalculateSharedPressure(const float densityA,
                                       const float densityB,
                                       const ParticleData &pData) {
    float pressureA = ConvertDensityToPressure(densityA, pData.targetDensity,
                                               pData.pressureMultiplier);
    float pressureB = ConvertDensityToPressure(densityB, pData.targetDensity,
                                               pData.pressureMultiplier);
    return (pressureA + pressureB) / 2;
}

glm::vec2 Physics::CalculatePressureForceWithSpatialHash(
    const int index, CollisionGrid &collisionGrid, const ParticleData &pData) {

    // In general properties can be calculated with a similar algorithm
    glm::vec2 pressureForce(0.0f, 0.0f);
    collisionGrid.query(pData.predictedX[index], pData.predictedY[index],
                        pData.smoothingRadius);

    for (int i = 0; i < collisionGrid.querySize; i++) {
        if (collisionGrid.querryIds[i] == index)
            continue;

        float distX = pData.predictedX[collisionGrid.querryIds[i]] -
                      pData.predictedX[index];
        float distY = pData.predictedY[collisionGrid.querryIds[i]] -
                      pData.predictedY[index];
        float dist = hypot(distX, distY);
        float dirX = 0;
        float dirY = 0;

        if (dist <= 0) {
            float random = ((float)(rand() % 2000)) / 1000.0f - 1.0f;
            dirX = random;
            random = ((float)(rand() % 2000)) / 1000.0f - 1.0f;
            dirY = random;
        } else {
            dirX = copysignf(1.0f, distX);
            dirY = copysignf(1.0f, distY);
        }

        float slope = smoothingKernelDerivative(pData.smoothingRadius, dist);
        float density = pData.densities[i];
        float sharedPressure =
            CalculateSharedPressure(density, pData.densities[index], pData);
        pressureForce.x += sharedPressure * dirX * slope * pData.mass / density;
        pressureForce.y += sharedPressure * dirY * slope * pData.mass / density;
    }
    // if (index == 1) {
    //     cout << pressureForce.x << " " << pressureForce.y << endl;
    // }
    return pressureForce;
}

/* Other Physics Functions */
void Physics::ResolveBoundsCollisions(const int index, ParticleData &pData) {
    // Might need to use predicted values later
    if (abs(pData.y[index]) > 1.0f) {
        pData.y[index] = copysign(1.0f, pData.y[index]);
        pData.vY[index] = -pData.vY[index] * pData.collisionDampening;
    }
    if (abs(pData.x[index]) > 1.0f) {
        pData.x[index] = copysign(1.0f, pData.x[index]);
        pData.vX[index] = -pData.vX[index] * pData.collisionDampening;
    }
}
