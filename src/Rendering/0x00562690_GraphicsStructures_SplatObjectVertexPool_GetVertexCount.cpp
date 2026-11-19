// Candidate for 0x00562690 GraphicsStructures::SplatObjectVertexPool::GetVertexCount. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class SplatObjectVertexPool {
public:
    unsigned int GetVertexCount();
private:
    int pad0[13];   // 0x00..0x33
    int unk34;      // 0x34
    int pad1[2];    // 0x38..0x3F
    int unk40;      // 0x40
};
}

// FUNCTION: 0x00562690
unsigned int GraphicsStructures::SplatObjectVertexPool::GetVertexCount()
{
    return unk40 * unk34;
}
