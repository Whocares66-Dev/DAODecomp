#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeMesh.h"

// the address library's name for the null pointer returned past the end (0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }

// the element, else the null default: inline (ECDynArray::At's body with the scene vectors' shared default)
static __forceinline Graphics::IRenderableNode** NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize())
        return &nodes.CheckedAt(i);
    return &PtrVector_AtOrDefault::s_default;
}

// FUNCTION: 0x005459E0
void GraphicsStructures::Object::SetTextureVariant(ECBase::ECString* variantName)
{
    if (textureVariant.operator!=(variantName)) {
        typedef ECBase::ECString& (ECBase::ECString::*Assignment)(const ECBase::ECString&); Assignment operation = &ECBase::ECString::operator=; (textureVariant.*operation)(*variantName);
        int count;
        if (renderableNodes.RawFirst() == 0) {
            count = 0;
        } else {
            count = ((int)renderableNodes.RawLast() - (int)renderableNodes.RawFirst()) >> 2;
        }
        for (int i = 0; i < count; ++i) {
            Graphics::IRenderableNode* node = *NodeAt(renderableNodes, i);
            if (node->GetKind() == 1) {
                Graphics::IRenderableNode* n2 = *NodeAt(renderableNodes, i);
                ObjectNodeMesh* mesh = static_cast<ObjectNodeMesh*>(n2);
                mesh->ApplyTextureVariant();
            }
        }
    }
}
