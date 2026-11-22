// Candidate for 0x0054FFF0 GraphicsStructures::UnlockParticleVertexPools. Check: python tools/daocheck.py <this file>

#include "GraphicsStructures/ParticleVertexPool.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {
void UnlockParticleVertexPools();
}

extern GraphicsStructures::ParticleVertexPool* g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool* g_particleTangentVertexPool;

// FUNCTION: 0x0054FFF0
void GraphicsStructures::UnlockParticleVertexPools()
{
    g_particleStandardVertexPool->Unlock();
    g_particleTangentVertexPool->Unlock();
}
