// Candidate for 0x00587360 GraphicsStructures::StreamDataXMLBuilder::TakeVertexData. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    int pad0[11];
    void* unk2C;
    void* TakeVertexData();
};
}

// FUNCTION: 0x00587360
void* GraphicsStructures::StreamDataXMLBuilder::TakeVertexData()
{
    void* v = unk2C;
    unk2C = 0;
    return v;
}
