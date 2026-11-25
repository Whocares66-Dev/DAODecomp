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

// FUNCTION: 0x00545A90
void GraphicsStructures::Object::SetLightmapOnMeshNodes(void* textures, const Math::VectorUA4f* offsetScale, const wchar_t* meshName)
{
    bool emptyName = wcslen(meshName) == 0;
    unsigned count = renderableNodes.InlineSize();
    for (unsigned int i = 0; i < count; ++i) {
        if (NodeAt(renderableNodes, i)->GetKind() != 1) continue;
        ObjectNodeMesh* mesh = static_cast<ObjectNodeMesh*>(NodeAt(renderableNodes, i));
        unsigned char has = static_cast<Graphics::MaterialObjectInstance*>(mesh->GetMaterialInstance())->HasTextureParameters();
        if (has && emptyName) {
            mesh->OverrideTextures(textures);
            static Math::VectorUA4f s_lightmapOffsetAndScale(0.0f, 0.0f, 1.0f, 1.0f);
            mesh->SetLightmapOffsetAndScale(&s_lightmapOffsetAndScale);
        } else if (has) {
            ECBase::ECString* name = mesh->GetMeshName();
            if (name->operator==(meshName)) {
                mesh->OverrideTextures(textures);
                mesh->SetLightmapOffsetAndScale(offsetScale);
                break;
            }
        }
    }
}