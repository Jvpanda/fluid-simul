#include "particle.h"
#include <cstdlib>
#include <ctime>
#include <vector>
#include <cmath>
#define debug
using namespace std;

ParticleData::ParticleData(const int particleCount, float circleSize,
                           float particleSpacingMultiplier) {
    InitializeParticleVectors(particleCount);
    CreateUniformParticleSpacing(circleSize, particleSpacingMultiplier,
                                 particleCount);
}

ParticleData::ParticleData() {
}
ParticleData::~ParticleData() {
}

/* [Particles Setup] */

void ParticleData::InitializeParticleVectors(const int particleCount) {
    x.assign(particleCount, 0.0f);
    y.assign(particleCount, 0.0f);
    vX.assign(particleCount, 0.0f);
    vY.assign(particleCount, 0.0f);
    densities.assign(particleCount, 0.0f);
    predictedX.assign(particleCount, 0.0f);
    predictedY.assign(particleCount, 0.0f);
}

void ParticleData::CreateUniformParticleSpacing(
    const float circleSize, const float particleSpacingMultiplier,
    const int particleCount) {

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

void ParticleData::CreateRandomParticleSpacing(const int particleCount) {
    srand((unsigned int)time(0));
    int random = 0;
    for (int i = 0; i < particleCount; i++) {
        random = rand() % 200 - 100;
        x[i] = (float)random / 100.0f;
        random = rand() % 200 - 100;
        y[i] = (float)random / 100.0f;
    }
}
