// Candidate for 0x0054FFF0 GraphicsStructures::UnlockParticleVertexPools. Check: python tools/daocheck.py <this file>

namespace GraphicsStructures {
class ParticleVertexPool {
public:
    virtual ~ParticleVertexPool() {}
    virtual void vslot1() {}
    virtual void vslot2() {}
};
void UnlockParticleVertexPools();
}

extern GraphicsStructures::ParticleVertexPool* g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool* g_particleTangentVertexPool;

// FUNCTION: 0x0054FFF0
void GraphicsStructures::UnlockParticleVertexPools()
{
    g_particleStandardVertexPool->vslot2();
    g_particleTangentVertexPool->vslot2();
}
