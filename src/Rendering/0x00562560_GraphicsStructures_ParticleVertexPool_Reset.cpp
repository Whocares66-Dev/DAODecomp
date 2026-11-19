// Candidate for 0x00562560 GraphicsStructures::ParticleVertexPool::Reset. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class ParticleVertexPool {
public:
    void Reset();

    char pad0[0x34];
    unsigned int quadsAsked;
    char pad1[0x44 - 0x38];
    unsigned int quadsGranted;
};
}

// FUNCTION: 0x00562560
void GraphicsStructures::ParticleVertexPool::Reset()
{
    quadsGranted = 0;
    quadsAsked = 0;
}
