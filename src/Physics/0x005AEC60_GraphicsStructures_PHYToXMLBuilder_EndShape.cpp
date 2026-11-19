// Candidate for 0x005AEC60 GraphicsStructures::PHYToXMLBuilder::EndShape. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    void PopNode();
    char pad0[0x18];
    int unk18;
    void EndShape();
};
}

// FUNCTION: 0x005AEC60
void GraphicsStructures::PHYToXMLBuilder::EndShape()
{
    unk18 = -1;
    PopNode();
}
