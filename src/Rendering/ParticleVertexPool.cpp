#include "PCH/GraphicsPCH.h"
#include "GraphicsStructures/ParticleVertexPool.h"
#include "GraphicsStructures/Array.h"
#include "GraphicsStructures/SpriteParticle.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

extern GraphicsStructures::ParticleVertexPool *g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool *g_particleTangentVertexPool;

namespace GraphicsStructures
{
// FUNCTION: 0x0054FEE0
void __cdecl CreateParticleVertexPools(void)
{
    g_particleStandardVertexPool = new ParticleVertexPool(0x20, 0x3fff, 0x100);
    g_particleTangentVertexPool = new ParticleVertexPool(0x44, 0x1388, 0x100);
}

// FUNCTION: 0x0054FFA0
void DestroyParticleVertexPools(void)
{
    if (g_particleStandardVertexPool != 0)
    {
        delete g_particleStandardVertexPool;
    }
    if (g_particleTangentVertexPool != 0)
    {
        delete g_particleTangentVertexPool;
    }
}

// FUNCTION: 0x0054FFD0
void LockParticleVertexPools(void)
{
    g_particleStandardVertexPool->Lock();
    g_particleTangentVertexPool->Lock();
}

// FUNCTION: 0x0054FFF0
void UnlockParticleVertexPools()
{
    g_particleStandardVertexPool->Unlock();
    g_particleTangentVertexPool->Unlock();
}

// FUNCTION: 0x00550010
void ResetParticleVertexPools()
{
    g_particleStandardVertexPool->Reset();
    g_particleTangentVertexPool->Reset();
}

// FUNCTION: 0x005502B0
template <> SpriteParticle &Array<SpriteParticle>::operator[](unsigned int index)
{
    return data[index];
}

// FUNCTION: 0x005502C0
template <> PhysicsSpriteParticle &Array<PhysicsSpriteParticle>::operator[](unsigned int index)
{
    return data[index];
}
} // namespace GraphicsStructures
