#include <wchar.h>
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Graphics/MaterialObjectInstance.h"
// the folded static of the inline pointer-array lookup (the library's name for 0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
__forceinline Graphics::IRenderableNode*& NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize()) return nodes.CheckedAt(i);
    return PtrVector_AtOrDefault::s_default;
}

// FUNCTION: 0x00547AE0
bool GraphicsStructures::Object::GetTexturedMeshNames(wchar_t* out, unsigned int capacity)
{
    unsigned int used = 0;
    unsigned int count = renderableNodes.InlineSize();
    unsigned int i = 0;
    for (; i < count;) {
        {
            if (NodeAt(renderableNodes, i)->GetKind() == 1) {
                ObjectNodeMesh* mesh = static_cast<ObjectNodeMesh*>(NodeAt(renderableNodes, i));
                bool hasTex = static_cast<Graphics::MaterialObjectInstance*>(mesh->GetMaterialInstance())->HasTextureParameters();
                if (hasTex) {
                    ECBase::ECString* name = mesh->GetMeshName();
                    unsigned int n = name->size();
                    if (used + n + 1 >= capacity)
                        return false;
                    wcsncpy(out + used, name->c_str(), n);
                    used += n;
                    out[used] = 0;
                    ++used;
                }
            }
            ++i;
        }
    }
    if (used >= capacity - 1)
        return false;
    out[used] = 0;
    return true;
}