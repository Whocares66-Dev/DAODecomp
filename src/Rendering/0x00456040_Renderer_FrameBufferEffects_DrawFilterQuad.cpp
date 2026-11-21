#include "Graphics/MaterialSemantic.h"  // verified class header (tools/adopt.py)
namespace Graphics {

class MaterialObjectInstance {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(void* surface, void* context, int flag);
    void SetSemanticOverride(void* material, int clearAfterRender);
};



}

namespace Renderer {

extern unsigned char g_effectPassFlag;
void __cdecl SetEffectPassFlag();
void __cdecl ClearEffectPassFlag();

class FrameBufferEffects {
public:
    static void* s_fullScreenQuad;
    static void DrawFilterQuad(void* filter, void* semantic);
};

}

class FilterEffect {
public:
    int pad0;
    unsigned char enabled4;
    char pad5[0x2f];
    Graphics::MaterialObjectInstance* material34;
};

// FUNCTION: 0x00456040
void Renderer::FrameBufferEffects::DrawFilterQuad(void* filterP, void* semanticP)
{
    static void* s_overrideQuad;
    static unsigned char s_keepOverrideQuad;
    static int s_renderContext;

    FilterEffect* filter = (FilterEffect*)filterP;
    Graphics::MaterialSemantic* semantic = (Graphics::MaterialSemantic*)semanticP;
    if (filter != 0) {
        if (semantic != 0) {
            if (semantic->GetTechnique() != 0) {
                if (filter->enabled4 != 0) {
                    void* quad = s_overrideQuad;
                    if (quad == 0) {
                        quad = s_fullScreenQuad;
                    }
                    filter->material34->SetSemanticOverride(semantic, 1);
                    bool set = false;
                    if (Renderer::g_effectPassFlag == 0) {
                        Renderer::SetEffectPassFlag();
                        set = true;
                    }
                    filter->material34->vf08(quad, &s_renderContext, 1);
                    if (set) {
                        Renderer::ClearEffectPassFlag();
                    }
                    if (s_overrideQuad != 0 && s_keepOverrideQuad == 0) {
                        s_overrideQuad = 0;
                    }
                }
            }
        }
    }
}
