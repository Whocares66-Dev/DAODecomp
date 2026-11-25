#include "GraphicsStructures/Object.h"
#include "Graphics/IRenderableNode.h"
// the folded static of the inline pointer-array lookup (the library's name for 0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
__forceinline Graphics::IRenderableNode*& NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize()) return nodes.CheckedAt(i);
    return PtrVector_AtOrDefault::s_default;
}

// FUNCTION: 0x00546280
int GraphicsStructures::Object::SumNodeBatchVertexCounts()
{
    int total = 0;
    for (unsigned int i = 0; i < renderableNodes.InlineSize(); ++i) {
        total += NodeAt(renderableNodes, i)->GetVertexCount();
    }
    return total;
}