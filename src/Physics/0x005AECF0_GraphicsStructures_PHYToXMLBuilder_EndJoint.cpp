// Candidate for 0x005AECF0 GraphicsStructures::PHYToXMLBuilder::EndJoint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class PHYToXMLBuilder {
public:
    int pad0[7];
    int unk1C;
    void PopNode();
    void EndJoint();
};
}

// FUNCTION: 0x005AECF0
void GraphicsStructures::PHYToXMLBuilder::EndJoint()
{
    unk1C = -1;
    PopNode();
}
