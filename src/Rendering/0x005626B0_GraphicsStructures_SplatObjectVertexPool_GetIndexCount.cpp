// Candidate for 0x005626B0 GraphicsStructures::SplatObjectVertexPool::GetIndexCount. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SplatObjectVertexPool {
public:
    char pad0[0x38];
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int GetIndexCount();
};
}

// FUNCTION: 0x005626B0
unsigned int GraphicsStructures::SplatObjectVertexPool::GetIndexCount()
{
    return unk40 * unk38;
}
