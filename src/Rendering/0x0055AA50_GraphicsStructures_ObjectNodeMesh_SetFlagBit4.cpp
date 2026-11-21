namespace Graphics {
class IRenderableNode {
public:
    void SyncUmbraProperties(unsigned int oldFlags);
};
}
namespace GraphicsStructures {
class ObjectNodeMesh {
public:
    int pad0[0x24 / 4];
    unsigned int flags24;
    void SetFlagBit4(unsigned char on);
    __forceinline void SetFlags(unsigned int value) {
        unsigned int oldFlags = flags24;
        flags24 = value;
        if (value != oldFlags)
            reinterpret_cast<Graphics::IRenderableNode*>(this)->SyncUmbraProperties(oldFlags);
    }
};
}
// FUNCTION: 0x0055AA50
void GraphicsStructures::ObjectNodeMesh::SetFlagBit4(unsigned char on)
{
    if (on) SetFlags(flags24 | 4u);
    else SetFlags(flags24 & ~4u);
}
