#include <windows.h>
#include "GraphicsStructures/ParticleVertexPool.h"  // verified class header (tools/adopt.py)

void* operator_new(unsigned int size);

namespace GraphicsStructures {
    void __cdecl CreateParticleVertexPools(void);
}

extern GraphicsStructures::ParticleVertexPool* g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool* g_particleTangentVertexPool;

// FUNCTION: 0x0054FEE0
void __cdecl GraphicsStructures::CreateParticleVertexPools(void)
{
    g_particleStandardVertexPool = new ParticleVertexPool(0x20, 0x3fff, 0x100);
    g_particleTangentVertexPool = new ParticleVertexPool(0x44, 0x1388, 0x100);
}
