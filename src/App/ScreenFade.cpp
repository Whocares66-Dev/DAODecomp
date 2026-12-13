#include "PCH/AppPCH.h"
#include "ScreenFade.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FrameBufferResource.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECDynArray.h"

#undef FindResource
template __declspec(noinline) bool std::vector<Renderer::FrameBufferEffect *>::empty() const;

// From src/App/0x0064C3F0_ScreenFade_ScreenFade.cpp
// FUNCTION: 0x0064C3F0
ScreenFade::ScreenFade()
{
    colorFadeValue = 0.0f;
    blurEffect = 0;
    blurTime = 0;
    blurFadeOutStart = 0;
    blurDirection = 0;
    blurState = 2;
    colorFadeEffect = 0;
    colorFadeTime = 0;
}

namespace
{
static inline void SetFloat32Value(Renderer::FrameBufferResource &resource, float value)
{
    static_cast<Renderer::FBFloat32Resource &>(resource).SetValue(value);
}

static inline void SetEclipseValue(Renderer::FrameBufferResource &resource, float value)
{
    static_cast<Renderer::FBEclipseResource &>(resource).value = value;
}

static inline void SetFadeValue(Renderer::FrameBufferResource *resource, float value)
{
    if (resource != 0)
    {
        switch (resource->kind)
        {
        case Renderer::FrameBufferResource::KindFloat32:
            SetFloat32Value(*resource, value);
            break;
        case Renderer::FrameBufferResource::KindEclipse:
            SetEclipseValue(*resource, value);
            break;
        }
    }
}

static inline void SetFadeColour(Renderer::FrameBufferResource *resource, const Math::VectorUA4f &colour)
{
    if (resource != 0)
    {
        int resourceKind = resource->kind;
        if (resourceKind == Renderer::FrameBufferResource::KindVector4f)
            static_cast<Renderer::FBVector4fResource *>(resource)->value = colour;
    }
}
} // namespace

// From src/GUI/0x0064C420_ScreenFade_SetBlurState.cpp
// FUNCTION: 0x0064C420
void ScreenFade::SetBlurState(int mode)
{
    if (blurEffect != 0)
    {
        if (mode == 0)
        {
            if (blurState != 0)
            {
                blurEffect->SetEnabled(true);
                SetFadeValue(blurDirection, 0.0f);
            }
        }
        else if (mode == 1)
        {
            if (blurState != 1)
            {
                // VC8 leaves calls to SetFadeValue out of line in this branch.
                float time = 0.0f;
                if (blurTime != 0)
                {
                    switch (blurTime->kind)
                    {
                    case Renderer::FrameBufferResource::KindFloat32:
                        time = static_cast<Renderer::FBFloat32Resource *>(blurTime)->GetValue();
                        break;
                    case Renderer::FrameBufferResource::KindEclipse:
                        time = static_cast<Renderer::FBEclipseResource *>(blurTime)->value;
                        break;
                    }
                }
                if (blurFadeOutStart != 0)
                {
                    switch (blurFadeOutStart->kind)
                    {
                    case Renderer::FrameBufferResource::KindFloat32:
                        SetFloat32Value(*blurFadeOutStart, time);
                        break;
                    case Renderer::FrameBufferResource::KindEclipse:
                        SetEclipseValue(*blurFadeOutStart, time);
                        break;
                    }
                }
                if (blurDirection != 0)
                {
                    switch (blurDirection->kind)
                    {
                    case Renderer::FrameBufferResource::KindFloat32:
                        SetFloat32Value(*blurDirection, 1.0f);
                        break;
                    case Renderer::FrameBufferResource::KindEclipse:
                        SetEclipseValue(*blurDirection, 1.0f);
                        break;
                    }
                }
            }
        }
        else if (mode == 2)
        {
            if (blurState != 2)
            {
                blurEffect->SetEnabled(false);
            }
        }
    }
    blurState = mode;
}

// FUNCTION: 0x0064C540
void ScreenFade::Release()
{
    if (colorFadeValue == 0.0f && colorFadeEffect != 0)
    {
        delete colorFadeEffect;
    }
    colorFadeEffect = 0;
    colorFadeTime = 0;
    Renderer::FrameBufferEffect *effect = blurEffect;
    g_screenFrameBufferEffects.effects.RemoveValue(effect);
    Renderer::FrameBufferEffect *p = blurEffect;
    if (p != 0)
    {
        delete p;
    }
    blurEffect = 0;
}

// From src/GameModes/0x0064C5A0_ScreenFade_SetColorFade.cpp
// FUNCTION: 0x0064C5A0
void ScreenFade::SetColorFade(float value)
{
    if (colorFadeEffect != 0)
    {
        if (value != 0.0f)
        {
            if (colorFadeValue == 0.0f)
            {
                g_screenFrameBufferEffects.Add(colorFadeEffect, 1);
            }
        }
        else
        {
            if (colorFadeValue != 0.0f)
            {
                Renderer::FrameBufferEffect *effect = colorFadeEffect;
                g_screenFrameBufferEffects.effects.RemoveValue(effect);
            }
        }
        if (colorFadeEffect != 0)
            SetFadeValue(colorFadeTime, value);
    }
    colorFadeValue = value;
}

// FUNCTION: 0x0064C630
void ScreenFade::CreateEffects()
{
    if (colorFadeEffect == 0)
    {
        ECBase::ECDynArray<Renderer::FrameBufferEffect *> effects(0);
        Renderer::LoadFrameBufferEffects(L"da_colorfade", &effects);
        if (!effects.empty())
        {
            colorFadeEffect = effects[0];
            effects.RemoveAt(0);
        }
        effects.DeleteAll(false);
        if (colorFadeEffect == 0)
        {
            return;
        }
        colorFadeTime = colorFadeEffect->FindResource(L"Time");
        colorFadeValue = 0.0f;
        Math::VectorUA4f startColour(0.0f, 0.0f, 0.0f, 0.0f);
        Math::VectorUA4f endColour(0.0f, 0.0f, 0.0f, 1.0f);
        Renderer::FrameBufferResource *start = colorFadeEffect->FindResource(L"StartColour");
        SetFadeColour(start, startColour);
        Renderer::FrameBufferResource *end = colorFadeEffect->FindResource(L"EndColour");
        SetFadeColour(end, endColour);
        Renderer::FrameBufferResource *fadeDuration = colorFadeEffect->FindResource(L"TimeToFade");
        if (fadeDuration != 0)
        {
            int resourceKind = fadeDuration->kind;
            if (resourceKind == Renderer::FrameBufferResource::KindFloat32)
                SetFloat32Value(*fadeDuration, 1.0f);
        }
        if (colorFadeTime != 0)
        {
            int resourceKind = colorFadeTime->kind;
            if (resourceKind == Renderer::FrameBufferResource::KindEclipse)
                static_cast<Renderer::FBEclipseResource *>(colorFadeTime)->held = 1;
        }
        colorFadeEffect->SetEnabled(true);
    }
    if (blurEffect == 0)
    {
        ECBase::ECDynArray<Renderer::FrameBufferEffect *> blurEffects(0);
        Renderer::LoadFrameBufferEffects(L"da_blurdesaturate", &blurEffects);
        if (!blurEffects.empty())
        {
            blurEffect = blurEffects[0];
            blurEffects.RemoveAt(0);
        }
        blurEffects.DeleteAll(false);
        if (blurEffect != 0)
        {
            blurTime = blurEffect->FindResource(L"Time");
            blurFadeOutStart = blurEffect->FindResource(L"FadeOutStart");
            blurDirection = blurEffect->FindResource(L"FadeDirection");
            blurEffect->SetEnabled(false);
            g_screenFrameBufferEffects.Add(blurEffect, 1);
        }
    }
}

ScreenFade::~ScreenFade()
{
}
