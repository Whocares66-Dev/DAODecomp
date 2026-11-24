#include "ECBase/ECString.h"
#include "Renderer/FBFloat32Resource.h"
#include <windows.h>
// Supply declarations omitted by this consolidated header without changing layout.
#undef FindResource
#define Refresh() Refresh(); FrameBufferResource* FindResource(const ECBase::ECString& name)
#include "Renderer/FrameBufferEffects.h"
#undef Refresh
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Math/VectorUA4f.h"
#undef FindResource

template<> bool std::vector<Renderer::FrameBufferEffect*>::empty() const;

class ScreenFade {
public:
    Renderer::FrameBufferEffect* blurEffect;
    Renderer::FrameBufferResource* blurTime;
    Renderer::FrameBufferResource* blurFadeOutStart;
    Renderer::FrameBufferResource* blurDirection;
    int blurState;
    Renderer::FrameBufferEffect* colorFadeEffect;
    Renderer::FrameBufferResource* colorFadeTime;
    float colorFadeValue;

    void CreateEffects();
};

// FUNCTION: 0x0064C630
void ScreenFade::CreateEffects()
{
    if (colorFadeEffect == 0) {
        ECBase::ECDynArray<Renderer::FrameBufferEffect*> effects(0);
        Renderer::LoadFrameBufferEffects(static_cast<const ECBase::ECString&>(L"da_colorfade"), &effects);
        if (!effects.empty()) {
            colorFadeEffect = effects[0];
            ((ECBase::ECDynArray<unsigned int>*)&effects)->RemoveAt(0);
        }
        ((ECBase::ECDynArray<void*>*)&effects)->DeleteAll(false);
        if (colorFadeEffect == 0) {
            return;
        }
        colorFadeTime = colorFadeEffect->FindResource(L"Time");
        colorFadeValue = 0.0f;
        Math::VectorUA4f startColour(0.0f, 0.0f, 0.0f, 0.0f);
        Math::VectorUA4f endColour(0.0f, 0.0f, 0.0f, 1.0f);
        Renderer::FrameBufferResource* p;
        p = colorFadeEffect->FindResource(L"StartColour");
        if (p != 0) {
            int resourceKind = p->kind;
            if (resourceKind == 4)
                ((Math::VectorUA4f*)((Renderer::FBVector4fResource*)p)->vecRaw)->Math::VectorUA4f::VectorUA4f(&startColour);
        }
        p = colorFadeEffect->FindResource(L"EndColour");
        if (p != 0) {
            int resourceKind = p->kind;
            if (resourceKind == 4)
                ((Math::VectorUA4f*)((Renderer::FBVector4fResource*)p)->vecRaw)->Math::VectorUA4f::VectorUA4f(&endColour);
        }
        Renderer::FrameBufferResource* f;
        f = colorFadeEffect->FindResource(L"TimeToFade");
        if (f != 0) {
            int resourceKind = f->kind;
            if (resourceKind == 3)
                ((Renderer::FBFloat32Resource*)f)->SetValue(1.0f);
        }
        if (colorFadeTime != 0) {
            int resourceKind = colorFadeTime->kind;
            if (resourceKind == 5)
                ((Renderer::FBEclipseResource*)colorFadeTime)->held = 1;
        }
        colorFadeEffect->SetEnabled(true);
    }
    if (blurEffect == 0) {
        ECBase::ECDynArray<Renderer::FrameBufferEffect*> blurEffects(0);
        Renderer::LoadFrameBufferEffects(static_cast<const ECBase::ECString&>(L"da_blurdesaturate"), &blurEffects);
        if (!blurEffects.empty()) {
            blurEffect = blurEffects[0];
            ((ECBase::ECDynArray<unsigned int>*)&blurEffects)->RemoveAt(0);
        }
        ((ECBase::ECDynArray<void*>*)&blurEffects)->DeleteAll(false);
        if (blurEffect != 0) {
            blurTime = blurEffect->FindResource(L"Time");
            blurFadeOutStart = blurEffect->FindResource(L"FadeOutStart");
            blurDirection = blurEffect->FindResource(L"FadeDirection");
            blurEffect->SetEnabled(false);
            g_screenFrameBufferEffects.Add(blurEffect, 1);
        }
    }
}


