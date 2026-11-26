#include <xutility>
#include "Graphics.h"
#include "Graphics/IRenderableNode.h"

#include "Graphics/MaterialStateOverride.h"

namespace Renderer {
class EclipseUmbraScene {
public:
    virtual void SetMeshObjectsUmbraProperty0(bool value);
    char pad0[0x44];
    float unk48;
    bool ApplyCutoffToMesh(void* meshNode);
};
}

// FUNCTION: 0x00466930
bool Renderer::EclipseUmbraScene::ApplyCutoffToMesh(void* meshNode)
{
    Graphics::IRenderableNode* node = (Graphics::IRenderableNode*)((char*)meshNode + 0x180);
    Graphics::MaterialStateOverride* m = (Graphics::MaterialStateOverride*)(static_cast<char*>(node->GetMaterialInstance()) + 0xb4);
    unsigned old = node->flags;
    unsigned nw = old & 0xfffffffeu;
    node->flags = nw;
    if (nw != old)
        node->SyncUmbraProperties(old);
    if (this->unk48 >= 1.0f)
        return false;
    if (this->unk48 <= 0.0f) {
        old = node->flags;
        nw = old | 1u;
        node->flags = nw;
        if (nw != old)
            node->SyncUmbraProperties(old);
        return true;
    }
    if (!m->SetMaterialOpacity(0, this->unk48)) {
        if (!m->IsIdle())
            return false;
        m->Reset(0);
        m->AddState(0xb, 1);
        m->AddState(5, 0xc);
        m->AddState(6, 0xd);
        m->SetMaterialOpacity(0, this->unk48);
    }
    old = node->flags;
    nw = old | 1u;
    node->flags = nw;
    if (nw != old)
        node->SyncUmbraProperties(old);
    return false;
}
