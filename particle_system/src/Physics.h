#ifndef PHYSICS_H
#define PHYSICS_H

#include "particle.h"
#include "CollisionGrid.h"

namespace Physics {
float smoothingKernel(const float radius, const float dst);
float CalculateDensityWithSpatialHash(const int index,
                                      const ParticleData &particleData,
                                      CollisionGrid &collisionGrid);

float smoothingKernelDerivative(const float radius, const float dst);
float ConvertDensityToPressure(const float density, const float targetDensity,
                               const float pressureMultiplier);

float CalculateSharedPressure(const float densityA, const float densityB,
                              const ParticleData &pData);
glm::vec2
CalculatePressureForceWithSpatialHash(const int index,
                                      CollisionGrid &collisionGrid,
                                      const ParticleData &particleData);

void ResolveBoundsCollisions(const int index, ParticleData &ParticleData);

}; // namespace Physics
#endif
