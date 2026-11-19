// Candidate for 0x0053AF00 GraphicsStructures::VertexElement::VertexElement. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class VertexElement {
public:
    VertexElement();
    int stream;        // +0x0
    int unk4;          // +0x4
    int unk8;          // +0x8
    int usage;         // +0xC
    int usageIndex;    // +0x10
    int unk14;         // +0x14
};
}

// FUNCTION: 0x0053AF00
GraphicsStructures::VertexElement::VertexElement()
{
    stream = 0;
    unk4 = 0;
    unk8 = -1;
    usage = -1;
    usageIndex = 0;
    unk14 = 0;
}
