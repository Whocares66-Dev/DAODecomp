// Candidate for 0x005626A0 GraphicsStructures::SplatObjectVertexPool::GetFirstIndex. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SplatObjectVertexPool {
public:
    unsigned int GetFirstIndex();
private:
    char pad0[0x38];
    unsigned int unk38;
    char pad1[0x44 - 0x3C];
    unsigned int unk44;
};
}

// FUNCTION: 0x005626A0
unsigned int GraphicsStructures::SplatObjectVertexPool::GetFirstIndex()
{
    return unk44 * unk38;
}
