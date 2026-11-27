#include "ScreenFade.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FBFloat32Resource.h"  // verified class header (tools/adopt.py)
#include "Renderer/FrameBufferResource.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/FBFloat32Resource.h"

namespace Renderer {
class FrameBufferEffect;
}

namespace Renderer {
class FrameBufferResource;
}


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

// From src/GUI/0x0064C420_ScreenFade_SetBlurState.cpp
// FUNCTION: 0x0064C420
void ScreenFade::SetBlurState(int mode)
{
    int state = mode;
    if (blurEffect != 0) {
        if (mode == 0) {
            if (blurState != 0) {
                blurEffect->SetEnabled(true);
                Renderer::FBFloat32Resource* d = (Renderer::FBFloat32Resource *)(blurDirection);
                if (d != 0) {
                    switch (d->kind) {
                    case 3:
                        d->SetValue(0.0f);
                        break;
                    case 5:
                        d->rangeMin = 0.0f;
                        break;
                    }
                }
            }
        }
        else if (mode == 1) {
            if (blurState != 1) {
                float v = 0.0f;
                Renderer::FBFloat32Resource* t = (Renderer::FBFloat32Resource *)(blurTime);
                if (t != 0) {
                    switch (t->kind) {
                    case 3:
                        v = t->GetValue();
                        break;
                    case 5:
                        v = t->rangeMin;
                        break;
                    }
                }
                Renderer::FBFloat32Resource* f = (Renderer::FBFloat32Resource *)(blurFadeOutStart);
                if (f != 0) {
                    switch (f->kind) {
                    case 3:
                        f->SetValue(v);
                        break;
                    case 5:
                        f->rangeMin = v;
                        break;
                    }
                }
                Renderer::FBFloat32Resource* d = (Renderer::FBFloat32Resource *)(blurDirection);
                if (d != 0) {
                    switch (d->kind) {
                    case 3:
                        d->SetValue(1.0f);
                        break;
                    case 5:
                        d->rangeMin = 1.0f;
                        break;
                    }
                }
            }
        }
        else if (mode == 2) {
            if (blurState != 2) {
                blurEffect->SetEnabled(false);
            }
        }
    }
    blurState = state;
}

// From src/GameModes/0x0064C5A0_ScreenFade_SetColorFade.cpp
// FUNCTION: 0x0064C540
void ScreenFade::Release()
{
    if (colorFadeValue == 0.0f && colorFadeEffect != 0) {
        delete colorFadeEffect;
    }
    colorFadeEffect = 0;
    colorFadeTime = 0;
    Renderer::FrameBufferEffect* effect = blurEffect;
    g_screenFrameBufferEffects.effects.RemoveValue(effect);
    Renderer::FrameBufferEffect* p = blurEffect;
    if (p != 0) {
        delete p;
    }
    blurEffect = 0;
}

// FUNCTION: 0x0064C5A0
void ScreenFade::SetColorFade(float value)
{
    if (colorFadeEffect != 0) {
        if (value != 0.0f) {
            if (colorFadeValue == 0.0f) {
                g_screenFrameBufferEffects.Add(colorFadeEffect, 1);
            }
        } else {
            if (colorFadeValue != 0.0f) {
                Renderer::FrameBufferEffect* effect = static_cast<Renderer::FrameBufferEffect*>(colorFadeEffect);
                g_screenFrameBufferEffects.effects.RemoveValue(effect);
            }
        }
        if (colorFadeEffect != 0 && colorFadeTime != 0) {
            switch (colorFadeTime->kind) {
            case 3:
                ((Renderer::FBFloat32Resource*)colorFadeTime)->SetValue(value);
                break;
            case 5:
                ((Renderer::FBFloat32Resource*)colorFadeTime)->rangeMin = value;
                break;
            }
        }
    }
    colorFadeValue = value;
}
