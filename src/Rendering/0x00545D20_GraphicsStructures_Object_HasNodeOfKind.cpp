#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderableNode.h"
// the folded static of the inline pointer-array lookup (the library's name for 0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
__forceinline Graphics::IRenderableNode*& NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize()) return nodes.CheckedAt(i);
    return PtrVector_AtOrDefault::s_default;
}

// FUNCTION: 0x00545D20
bool GraphicsStructures::Object::HasNodeOfKind(int kind)
{
    unsigned count = renderableNodes.InlineSize();
    for (unsigned i = 0; i < count; ++i) {
        if (NodeAt(renderableNodes, i)->GetKind() == kind) {
            return true;
        }
    }
    return false;
}