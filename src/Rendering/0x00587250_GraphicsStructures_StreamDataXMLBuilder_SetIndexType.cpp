// Candidate for 0x00587250 GraphicsStructures::StreamDataXMLBuilder::SetIndexType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    int pad0[13];
    int unk34;
    void SetIndexType(int indexType);
};
}

// FUNCTION: 0x00587250
void GraphicsStructures::StreamDataXMLBuilder::SetIndexType(int indexType)
{
    unk34 = indexType;
}
