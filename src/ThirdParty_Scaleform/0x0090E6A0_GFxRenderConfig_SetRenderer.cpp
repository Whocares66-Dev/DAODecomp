struct RenderCaps { int a, b, c, d; };
class GRenderer {
public:
    virtual void unused();
    virtual void GetRenderCaps(RenderCaps* caps);
    int unk04;
    struct RefVTable { void (__thiscall *AddRef)(GRenderer*); void (__fastcall *Release)(GRenderer*, int); } *refVtable;
};
class GFxRenderConfig {
public:
    int pad[5];
    GRenderer* renderer;
    int unk18, unk1C, unk20, unk24, unk28;
    void SetRenderer(GRenderer* renderer);
};
// FUNCTION: 0x0090E6A0
void GFxRenderConfig::SetRenderer(GRenderer* r) {
    if (r) r->refVtable->AddRef(r);
    if (renderer) renderer->refVtable->Release(renderer, 0);
    renderer = r;
    if (r) {
        RenderCaps caps;
        r->GetRenderCaps(&caps);
        unk24 = caps.a;
        unk28 = caps.b;
    } else {
        unk24 = 0;
        unk28 = 0;
    }
}
