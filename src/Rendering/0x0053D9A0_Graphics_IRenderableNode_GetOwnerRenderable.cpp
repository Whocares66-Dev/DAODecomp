// Candidate for 0x0053D9A0 Graphics::IRenderableNode::GetOwnerRenderable.

namespace Graphics {
class IRenderableNode {
public:
    void* GetOwnerRenderable();
};
}

// FUNCTION: 0x0053D9A0
void* Graphics::IRenderableNode::GetOwnerRenderable()
{
    int v = *(int*)((char*)this - 0x2c);
    if (v != 0) {
        return (void*)(v + 4);
    }
    return (void*)0;
}
