#include "Graphics/IRenderableNode.h"
// Candidate for 0x0053D9A0 Graphics::IRenderableNode::GetOwnerRenderable.

namespace Graphics {

}

// FUNCTION: 0x0053D9A0
Graphics::IRenderable* Graphics::IRenderableNode::GetOwnerRenderable()
{
    int v = *(int*)((char*)this - 0x2c);
    if (v != 0) {
        return (Graphics::IRenderable*)(v + 4);
    }
    return 0;
}
