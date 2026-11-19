class ParticleVertexPool {
public:
    virtual void Release(int freeMemory);
};

extern ParticleVertexPool* g_particleStandardVertexPool;
extern ParticleVertexPool* g_particleTangentVertexPool;

class GraphicsStructures {
public:
    void DestroyParticleVertexPools(void);
};

// FUNCTION: 0x0054FFA0
void GraphicsStructures::DestroyParticleVertexPools(void)
{
    if (g_particleStandardVertexPool != 0) {
        g_particleStandardVertexPool->Release(1);
    }
    if (g_particleTangentVertexPool != 0) {
        g_particleTangentVertexPool->Release(1);
    }
}
