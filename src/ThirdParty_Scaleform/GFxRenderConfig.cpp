// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "../../include/GFxRenderConfig.h"
extern float DAT_00AE7540;
// FUNCTION: 0x0090E5F0
GFxRenderConfig::GFxRenderConfig() : GFxState(GFxState::State_RenderConfig) { unk1C=0; unk20=1.2f; unk24=0; unk28=0; }
// FUNCTION: 0x0090E640
GFxRenderConfig::GFxRenderConfig(void* a, int b, int c) : GFxState(GFxState::State_RenderConfig) { unk20 = DAT_00AE7540; unk1C = a; unk24 = b; unk28 = c; }
// FUNCTION: 0x0090E6A0
void GFxRenderConfig::SetRenderer(GRenderer* r) {
    if (r) r->AddRef();
    if (renderer) renderer->Release();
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

