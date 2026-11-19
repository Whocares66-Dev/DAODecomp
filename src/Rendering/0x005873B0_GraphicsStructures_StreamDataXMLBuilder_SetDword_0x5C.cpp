// Candidate for 0x005873B0 GraphicsStructures::StreamDataXMLBuilder::SetDword_0x5C. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class StreamDataXMLBuilder {
public:
    int pad0[0x5C / 4];
    int unk5C;
    void SetDword_0x5C(int value);
};
}

// FUNCTION: 0x005873B0
void GraphicsStructures::StreamDataXMLBuilder::SetDword_0x5C(int value)
{
    unk5C = value;
}
