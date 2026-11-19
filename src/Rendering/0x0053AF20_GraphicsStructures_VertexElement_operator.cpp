namespace GraphicsStructures {
class VertexElement {
public:
    VertexElement& operator=(const VertexElement& source);
    int stream;        // +0x0
    int unk4;          // +0x4
    int unk8;          // +0x8
    int usage;         // +0xC
    int usageIndex;    // +0x10
    int unk14;         // +0x14
};
}

// FUNCTION: 0x0053AF20
GraphicsStructures::VertexElement& GraphicsStructures::VertexElement::operator=(const VertexElement& source)
{
    if (this != &source) {
        stream = source.stream;
        unk4 = source.unk4;
        unk8 = source.unk8;
        usage = source.usage;
        usageIndex = source.usageIndex;
        unk14 = source.unk14;
    }
    return *this;
}
