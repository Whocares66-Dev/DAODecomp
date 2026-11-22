// The resource headers retain separate, incompatible base declarations.
#include "Renderer/FBFloat32Resource.h"
#include <windows.h>
// Supply declarations omitted by this consolidated header without changing layout.
#undef FindResource
typedef Renderer::FrameBufferResource ScreenFadeResource;
#define Refresh() Refresh(); ScreenFadeResource* FindResource(const std::wstring& name)
#define Clear(arg) Clear(arg); void RemoveAt(unsigned int index); void DeleteAll(bool deleteElements)
#define push_back(arg) push_back(arg); bool empty() const; __forceinline T& front() { T* p; unsigned int n; if (first == 0 || (n = (unsigned int)(last - first)) == 0) { p = &s_default; } else { if (!(0 < n)) { _invalid_parameter_noinfo(); } p = first; } return *p; }
#define FrameBufferResource EffectsRenderTargetResource
#include "Renderer/FrameBufferEffects.h"
#undef Refresh
#undef Clear
#undef push_back
#undef FrameBufferResource
// Keep the engine string declaration used by FrameBufferEffects. Only the
// vector resource header needs the native string type for its unused constructor.
#define wstring NativeWideString
#include <string>
#define FrameBufferResource VectorFrameBufferResource
#include "Renderer/FBVector4fResource.h"
#undef FrameBufferResource
#undef wstring
#define FrameBufferResource EclipseFrameBufferResource
#include "Renderer/FBEclipseResource.h"
#undef FrameBufferResource
#include "Math/VectorUA4f.h"
#undef FindResource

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
        std::vector<Renderer::FrameBufferEffect*> effects(0);
        {
            std::wstring name(L"da_colorfade");
            Renderer::LoadFrameBufferEffects(&name, &effects);
        }
        if (!effects.empty()) {
            colorFadeEffect = effects.front();
            ((ECBase::ECDynArray<unsigned int>*)&effects)->RemoveAt(0);
        }
        ((ECBase::ECDynArray<void*>*)&effects)->DeleteAll(false);
        if (colorFadeEffect == 0) {
            return;
        }
        {
            std::wstring name(L"Time");
            colorFadeTime = colorFadeEffect->FindResource(name);
        }
        colorFadeValue = 0.0f;
        Math::VectorUA4f startColour(0.0f, 0.0f, 0.0f, 0.0f);
        Math::VectorUA4f endColour(0.0f, 0.0f, 0.0f, 1.0f);
        Renderer::FrameBufferResource* p;
        {
            std::wstring name(L"StartColour");
            p = colorFadeEffect->FindResource(name);
        }
        if (p != 0) {
            int resourceKind = p->kind;
            if (resourceKind == 4)
                ((Math::VectorUA4f*)((Renderer::FBVector4fResource*)p)->vecRaw)->Math::VectorUA4f::VectorUA4f(&startColour);
        }
        {
            std::wstring name(L"EndColour");
            p = colorFadeEffect->FindResource(name);
        }
        if (p != 0) {
            int resourceKind = p->kind;
            if (resourceKind == 4)
                ((Math::VectorUA4f*)((Renderer::FBVector4fResource*)p)->vecRaw)->Math::VectorUA4f::VectorUA4f(&endColour);
        }
        Renderer::FrameBufferResource* f;
        {
            std::wstring name(L"TimeToFade");
            f = colorFadeEffect->FindResource(name);
        }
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
        std::vector<Renderer::FrameBufferEffect*> blurEffects(0);
        {
            std::wstring name(L"da_blurdesaturate");
            Renderer::LoadFrameBufferEffects(&name, &blurEffects);
        }
        if (!blurEffects.empty()) {
            blurEffect = blurEffects.front();
            ((ECBase::ECDynArray<unsigned int>*)&blurEffects)->RemoveAt(0);
        }
        ((ECBase::ECDynArray<void*>*)&blurEffects)->DeleteAll(false);
        if (blurEffect != 0) {
            {
                std::wstring name(L"Time");
                blurTime = blurEffect->FindResource(name);
            }
            {
                std::wstring name(L"FadeOutStart");
                blurFadeOutStart = blurEffect->FindResource(name);
            }
            {
                std::wstring name2(L"FadeDirection");
                blurDirection = blurEffect->FindResource(name2);
            }
            blurEffect->SetEnabled(false);
            g_screenFrameBufferEffects.Add(blurEffect, 1);
        }
    }
}


