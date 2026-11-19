// Candidate for 0x00562680 GraphicsStructures::SplatObjectVertexPool::GetFirstVertex. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SplatObjectVertexPool {
public:
    int pad0[0x34 / 4];
    unsigned int unk34;
    int pad1[(0x44 - 0x38) / 4];
    unsigned int unk44;
    unsigned int GetFirstVertex();
};
}

// FUNCTION: 0x00562680
unsigned int GraphicsStructures::SplatObjectVertexPool::GetFirstVertex()
{
    return unk44 * unk34;
}
