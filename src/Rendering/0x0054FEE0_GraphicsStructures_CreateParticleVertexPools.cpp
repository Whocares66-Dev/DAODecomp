#include <windows.h>

void* operator_new(unsigned int size);

class GraphicsStructures {
public:
    class ParticleVertexPool {
    public:
        int pad[18];
        ParticleVertexPool(unsigned int vertexSize, unsigned int count, unsigned int flags);
    };

    static void __cdecl CreateParticleVertexPools(void);
};

extern GraphicsStructures::ParticleVertexPool* g_particleStandardVertexPool;
extern GraphicsStructures::ParticleVertexPool* g_particleTangentVertexPool;

// FUNCTION: 0x0054FEE0
void __cdecl GraphicsStructures::CreateParticleVertexPools(void)
{
    g_particleStandardVertexPool = new ParticleVertexPool(0x20, 0x3fff, 0x100);
    g_particleTangentVertexPool = new ParticleVertexPool(0x44, 0x1388, 0x100);
}
