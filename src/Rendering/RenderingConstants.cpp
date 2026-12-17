// Constants the exe keeps in .rdata and loads from memory (defined here, away from their users, so the compiler does
// not fold them).
#include "PCH/GraphicsPCH.h"
extern const float kSpriteParticleMinTargetDistanceSq = 1e-12f;
extern const float kMeshParticleEpsilon = 1e-06f;
