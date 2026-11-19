// Candidate for 0x0054FFD0 GraphicsStructures::LockParticleVertexPools.

class ParticleVertexPool {
public:
    virtual void Slot0();
    virtual void Slot1();
};

extern ParticleVertexPool* g_particleStandardVertexPool;
extern ParticleVertexPool* g_particleTangentVertexPool;

namespace GraphicsStructures {
void LockParticleVertexPools(void);
}

// FUNCTION: 0x0054FFD0
void GraphicsStructures::LockParticleVertexPools(void)
{
    g_particleStandardVertexPool->Slot1();
    g_particleTangentVertexPool->Slot1();
}
