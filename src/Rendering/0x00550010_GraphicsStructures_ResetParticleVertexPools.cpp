// Candidate for 0x00550010 GraphicsStructures::ResetParticleVertexPools. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "GraphicsStructures/ParticleVertexPool.h"  // verified class header (tools/adopt.py)
namespace GraphicsStructures {

}

extern GraphicsStructures::ParticleVertexPool* g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool* g_particleTangentVertexPool;

namespace GraphicsStructures {
void ResetParticleVertexPools();
}

// FUNCTION: 0x00550010
void GraphicsStructures::ResetParticleVertexPools()
{
    g_particleStandardVertexPool->Reset();
    g_particleTangentVertexPool->Reset();
}
