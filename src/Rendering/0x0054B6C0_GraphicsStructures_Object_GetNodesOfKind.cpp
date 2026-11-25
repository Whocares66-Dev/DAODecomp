#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderableNode.h"

// the folded static of the inline pointer-array lookup (the library's name for 0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
__forceinline Graphics::IRenderableNode*& NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize()) return nodes.CheckedAt(i);
    return PtrVector_AtOrDefault::s_default;
}

// FUNCTION: 0x0054B6C0
unsigned int GraphicsStructures::Object::GetNodesOfKind(int kind, ECBase::ECDynArray<unsigned int>* outNodes)
{
    unsigned int count = 0;
    unsigned int n = renderableNodes.InlineSize();
    outNodes->ReserveIfAboveSize(n);
    for (unsigned int i = 0; i < n; ++i) {
        if (NodeAt(renderableNodes, i)->GetKind() == kind) {
            ++count;
            outNodes->push_back(reinterpret_cast<unsigned int&>(NodeAt(renderableNodes, i)));
        }
    }
    return count;
}