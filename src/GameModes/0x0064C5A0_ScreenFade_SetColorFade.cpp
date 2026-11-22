#include "Renderer/FrameBufferResource.h"
// These headers contain independent resource and string views. Keep the
// auxiliary views distinct from the general resource declaration.
#define wstring EffectsWstring
#define ClearColor EffectsClearColor
#define FrameBufferResource EffectsFrameBufferResource
#include "Renderer/FrameBufferEffects.h"
#undef FrameBufferResource
#undef ClearColor
#undef wstring
#define FrameBufferResource FloatFrameBufferResource
#include "Renderer/FBFloat32Resource.h"
#undef FrameBufferResource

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

    void SetColorFade(float value);
};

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
                void* effect = colorFadeEffect;
                ((Core*)&g_screenFrameBufferEffects)->VectorRemoveValue(&effect);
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
