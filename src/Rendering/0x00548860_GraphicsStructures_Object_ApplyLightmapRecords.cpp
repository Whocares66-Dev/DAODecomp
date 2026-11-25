#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/LightmapRecord.h"
#include "Graphics/MaterialObjectInstance.h"
// the folded static of the inline pointer-array lookup (the library's name for 0x00C1EF60)
namespace PtrVector_AtOrDefault { extern Graphics::IRenderableNode* s_default; }
__forceinline Graphics::IRenderableNode*& NodeAt(ECBase::ECDynArray<Graphics::IRenderableNode*>& nodes, unsigned int i)
{
    if (i < nodes.InlineSize()) return nodes.CheckedAt(i);
    return PtrVector_AtOrDefault::s_default;
}

template<> bool std::vector<GraphicsStructures::LightmapRecord>::empty() const;  // out of line (0x00543F80)

// FUNCTION: 0x00548860
void GraphicsStructures::Object::ApplyLightmapRecords(ECBase::ECDynArray<LightmapRecord>* records)
{
    if (records->empty())
        return;
    unsigned count = renderableNodes.InlineSize();
    unsigned idx = 0;
    if (idx < count) {
        do {
            Graphics::IRenderableNode* node = NodeAt(renderableNodes, idx);
            if (node->GetKind() == 1) {
                ObjectNodeMesh* mesh = static_cast<ObjectNodeMesh*>(node);
                if (static_cast<Graphics::MaterialObjectInstance*>(mesh->GetMaterialInstance())->HasTextureParameters()) {
                    ECBase::ECString* meshName = mesh->GetMeshName();
                    std::vector<LightmapRecord>::iterator cur = records->begin();
                    bool found = false;
                    for (;;) {
                        std::vector<LightmapRecord>::iterator end = records->end();
                        if (cur == end)
                            break;
                        if (cur->meshName == *meshName) {
                            found = true;
                            break;
                        }
                        ++cur;
                    }
                    if (found) {
                        mesh->OverrideTextures((void*)cur._Myptr->textureName.c_str());
                        mesh->SetLightmapOffsetAndScale(&cur._Myptr->offsetScale);
                    }
                }
            }
            ++idx;
        } while (idx < count);
    }
}