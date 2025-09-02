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

    x.assign(particleCount, 0.0f);
    y.assign(particleCount, 0.0f);
    vX.assign(particleCount, 0.0f);
    vY.assign(particleCount, 0.0f);
    densities.assign(particleCount, 0.0f);
    predictedX.assign(particleCount, 0.0f);
    predictedY.assign(particleCount, 0.0f);

    colors.assign(particleCount, glm::vec3(1.0f, 1.0f, 1.0f));

    //CreateRandomParticleSpacing();
    CreateParticleSpacing();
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

float ParticleData::CalculateDensityWithSpatialHash(
    const int index, CollisionGrid collisionGrid) {
    float density = 0;
    collisionGrid.query(predictedX[index], predictedY[index],
                        smoothingRadius);

    for (int i = 0; i < collisionGrid.querySize; i++) {
        float dst =
            hypot(predictedX[index] - predictedX[collisionGrid.querryIds[i]],
                  predictedY[index] - predictedY[collisionGrid.querryIds[i]]);
        float influence = smoothingKernel(smoothingRadius, dst);
        density += mass * influence;
    }
    return density += restDensity;
    // return density;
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

glm::vec2 ParticleData::CalculatePressureForceWithSpatialHash(const int index, CollisionGrid collisionGrid) {
    // In general properties can be calculated with a similar algorithm
    glm::vec2 pressureForce(0.0f, 0.0f);
    collisionGrid.query(predictedX[index], predictedY[index], smoothingRadius * 2.0f);
    for (int i = 0; i < collisionGrid.querySize; i++) {
        if (collisionGrid.querryIds[i] == index)
            continue;

        float dist = hypot(predictedX[collisionGrid.querryIds[i]] - predictedX[index],
                           predictedY[collisionGrid.querryIds[i]] - predictedY[index]);
        float dirX;
        float dirY;

        if (dist <= 0) {
            float random = ((float)(rand() % 2000)) / 1000.0f - 1.0f;
            dirX = random;
            random = ((float)(rand() % 2000)) / 1000.0f - 1.0f;
            dirY = random;
        } else {
            dirX = (predictedX[collisionGrid.querryIds[i]] - predictedX[index]) / dist;
            dirY = (predictedY[collisionGrid.querryIds[i]] - predictedY[index]) / dist;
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

    circleRenderer.DrawWithColor(x, y, colors);

#ifdef debug
    if (!start)
        return;
#endif
    colors.assign(particleCount, glm::vec3(1.0f, 1.0f, 1.0f));

    CollisionGrid newCollisionGridTest(10.0f, particleCount);

    for (int i = 0; i < particleCount; i++) {
        // Note we need to turn up smoothing radius with a smaller amount of
        // particles in order for density to never be 0

        vY[i] += gravity * (float)deltaTime;
        predictedX[i] = x[i] + vX[i] * (1.0f/120.0f);
        predictedY[i] = y[i] + vY[i] * (1.0f/120.0f);
    }

    newCollisionGridTest.create(predictedX, predictedY);

    for (int i = 0; i < particleCount; i++) {
        // densities[i] = CalculateDensity(i);
        densities[i] = CalculateDensityWithSpatialHash(i,
        newCollisionGridTest);

        if (i == 1) {
            newCollisionGridTest.query(x[i], y[i],
                                       smoothingRadius);
            for(int j = 0; j < newCollisionGridTest.querySize; j++){
                colors[newCollisionGridTest.querryIds[j]].x = 0.0f;
            }
            colors[i].x = 0.0f;
            colors[i].y = 0.0f;
        }

        // cout << densities[i] << " ";
    }

    for (int i = 0; i < particleCount; i++) {
        // glm::vec2 pressureForce = CalculatePressureForce(i);
        glm::vec2 pressureForce = CalculatePressureForceWithSpatialHash(i, newCollisionGridTest);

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


    // int i = 10;
    // if (i == 10) {
    //     newCollisionGridTest.query(predictedX[i], predictedY[i], smoothingRadius*2.0f);
    //     for (int j = 0; j < newCollisionGridTest.querySize; j++) {
    //         colors[newCollisionGridTest.querryIds[j]].x = 0.0f;
    //     }
    //     colors[i].x = 0.0f;
    //     colors[i].y = 0.0f;
    // }
    //

#ifdef debug
    if (frameByFrame)
        start = !start;
#endif
}
