// Candidate for 0x00587260 GraphicsStructures::StreamDataXMLBuilder::SetPrimitiveType. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    int pad0[0x38 / 4];
    int primitiveType;
    void SetPrimitiveType(int primitiveType);
};
}

// FUNCTION: 0x00587260
void GraphicsStructures::StreamDataXMLBuilder::SetPrimitiveType(int primitiveType)
{
    this->primitiveType = primitiveType;
}
