namespace Graphics {
class IRenderableNode {
public:
    int pad0[3];
    int stamp;
    int pad2[5];
    unsigned flags;
    void SyncUmbraProperties(unsigned oldFlags);
};
}

namespace Renderer {
class SOSMResetInvisibles {
public:
    void ExecuteOnObject(void* object);
};
}

// FUNCTION: 0x0046F630
void Renderer::SOSMResetInvisibles::ExecuteOnObject(void* object)
{
    Graphics::IRenderableNode* node = (Graphics::IRenderableNode*)object;
    unsigned oldFlags = node->flags;
    node->flags = oldFlags & 0xfffeffff;
    if (node->flags != oldFlags) {
        node->SyncUmbraProperties(oldFlags);
    }
    node->stamp = -1;
}
