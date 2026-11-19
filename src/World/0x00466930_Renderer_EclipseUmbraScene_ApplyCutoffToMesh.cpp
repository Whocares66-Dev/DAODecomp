class Graphics {
public:
    struct MaterialStateOverride {
        bool IsIdle();
        void Reset(int m);
        void AddState(int state, int value);
    };
    int unk0;
    char pad4[0x18];
    bool unk1C;
    bool SetMaterialOpacity(int id, float opacity);
};

class IRenderableNode {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual char* unk18();
    int pad4[8];
    unsigned flags24;
    void SyncUmbraProperties(unsigned flags);
};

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
    IRenderableNode* node = (IRenderableNode*)((char*)meshNode + 0x180);
    Graphics* g = (Graphics*)(node->unk18() + 0xb4);
    Graphics::MaterialStateOverride* m = (Graphics::MaterialStateOverride*)g;
    unsigned old = node->flags24;
    unsigned nw = old & 0xfffffffeu;
    node->flags24 = nw;
    if (nw != old)
        node->SyncUmbraProperties(old);
    if (this->unk48 >= 1.0f)
        return false;
    if (this->unk48 <= 0.0f) {
        old = node->flags24;
        nw = old | 1u;
        node->flags24 = nw;
        if (nw != old)
            node->SyncUmbraProperties(old);
        return true;
    }
    if (!g->SetMaterialOpacity(0, this->unk48)) {
        if (!m->IsIdle())
            return false;
        m->Reset(0);
        m->AddState(0xb, 1);
        m->AddState(5, 0xc);
        m->AddState(6, 0xd);
        g->SetMaterialOpacity(0, this->unk48);
    }
    old = node->flags24;
    nw = old | 1u;
    node->flags24 = nw;
    if (nw != old)
        node->SyncUmbraProperties(old);
    return false;
}
