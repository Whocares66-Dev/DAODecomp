namespace Renderer {
class FrameBufferEffect {
public:
    virtual void vf00(int flags);
};
class FrameBufferEffects {
public:
    void Add(void* effect, unsigned char sort);
};
class FrameBufferResource {
public:
    int unk0;
    int kind;
    char pad8[0x28];
    float rangeMin;
};
class FBFloat32Resource {
public:
    void SetValue(float v);
};
}

namespace Core {
template<class T>
class Vector {
public:
    void VectorRemoveValue(const T& value);
};
}

extern Core::Vector<void*> g_screenFrameBufferEffects;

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
                ((Renderer::FrameBufferEffects*)&g_screenFrameBufferEffects)->Add(colorFadeEffect, 1);
            }
        } else {
            if (colorFadeValue != 0.0f) {
                g_screenFrameBufferEffects.VectorRemoveValue(colorFadeEffect);
            }
        }
        if (colorFadeEffect != 0 && colorFadeTime != 0) {
            switch (colorFadeTime->kind) {
            case 3:
                ((Renderer::FBFloat32Resource*)colorFadeTime)->SetValue(value);
                break;
            case 5:
                colorFadeTime->rangeMin = value;
                break;
            }
        }
    }
    colorFadeValue = value;
}
