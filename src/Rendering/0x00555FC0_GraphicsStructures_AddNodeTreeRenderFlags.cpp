#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class IRenderableNode {
public:
    unsigned int pad0[9];
    unsigned int flags;
    void SyncUmbraProperties(unsigned int oldFlags);
};
}

namespace GraphicsStructures {
void __cdecl AddNodeTreeRenderFlags(ObjectNode* node, unsigned int flags);
}

namespace GraphicsStructures {
// FUNCTION: 0x00555FC0
void __cdecl AddNodeTreeRenderFlags(ObjectNode* node, unsigned int flags)
{
    if (node != 0) {
        Graphics::IRenderableNode* r = (*reinterpret_cast<Graphics::IRenderableNode* (__thiscall***)(Graphics::IAnimatableNode*)>(node))[11](node);
        if (r != 0) {
            unsigned int old = r->flags;
            r->flags = old | flags;
            if ((old | flags) != old)
                r->SyncUmbraProperties(old);
        }
        for (unsigned int i = 0; i < node->children.size(); ++i) {
            AddNodeTreeRenderFlags(node->children[i], flags);
        }
    }
}
}

