#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
// the folded static of the inline pointer-array lookup (the library's name for 0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
__forceinline Graphics::IRenderableNode*& NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize()) return nodes.CheckedAt(i);
    return PtrVector_AtOrDefault::s_default;
}

// FUNCTION: 0x00545C90
void* GraphicsStructures::Object::GetSingleMeshInterface()
{
    ObjectNodeMesh* found = 0;
    int count = renderableNodes.InlineSize();
    for (int i = 0; i < count; ++i) {
        Graphics::IRenderableNode* node = NodeAt(renderableNodes, i);
        if (node->GetKind() == 1) {
            if (found) return 0;
            found = static_cast<ObjectNodeMesh*>(node);
        }
    }
    return static_cast<IObjectNodeMesh*>(found);
}