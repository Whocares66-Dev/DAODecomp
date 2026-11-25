class CCArea;
// Add the out-of-line calls used here that the shared header does not yet declare.
#define BlendFrom(other, t) BlendFrom(other, t); static void __thiscall SetFloatParameter(CCArea* context, FrameBufferEffect* effect, const wchar_t* name, float value)
#include "Renderer/FrameBufferEffects.h"  // verified class header (tools/adopt.py)
#undef BlendFrom

#include "CRules.h"

extern CRules* g_rules;
// The name reaches Find as a const ECString& temporary (a named local adds a /GS buffer cookie).
static __forceinline Renderer::FrameBufferEffect* FindEffect(Renderer::FrameBufferEffects* effects, const ECBase::ECString& name)
{
    return effects->Find(const_cast<ECBase::ECString*>(&name));
}

class CCArea {
public:
    int pad0[0x5f4 / 4];
    Renderer::FrameBufferEffects* frameEffects;
    int pad1[(0x6b4 - 0x5f8) / 4];
    int areaId;
    ECBase::ECString colorCurveName;

    void ApplyAreaDataGrade(void* param_1);
};

// FUNCTION: 0x0067AFD0
void CCArea::ApplyAreaDataGrade(void* param_1)
{
    unsigned int id;
    Renderer::FrameBufferEffects::LoadFile(static_cast<Resources*>(param_1), frameEffects);
    Renderer::FrameBufferEffect* effect = 0;
    if (frameEffects != 0) {
        effect = FindEffect(frameEffects, L"da_hsvmatrix");
    }
    id = areaId;
    ECBase::ECString text;
    if (g_rules->GetString(0xe1, id, 0xb3cba486, &text) && !text.empty()) {
        colorCurveName = text;
    }
    if (effect != 0) {
        float v;
        if (g_rules->GetFloat(0xe1, id, 0xc202deda, &v)) {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Brightness", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0x1fc17917, &v)) {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Contrast", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0x8206386e, &v)) {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Hue", v);
        }
        if (g_rules->GetFloat(0xe1, id, 0xb3856d57, &v)) {
            Renderer::FrameBufferEffect::SetFloatParameter(this, effect, L"Saturation", v);
        }
    }
}

