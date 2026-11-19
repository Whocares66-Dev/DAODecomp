namespace Renderer {
class FrameBufferEffect {
public:
    virtual void vf00(int flags);
};
class FrameBufferResource;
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

    void Release();
};

// FUNCTION: 0x0064C540
void ScreenFade::Release()
{
    if (colorFadeValue == 0.0f && colorFadeEffect != 0) {
        colorFadeEffect->vf00(1);
    }
    colorFadeEffect = 0;
    colorFadeTime = 0;
    g_screenFrameBufferEffects.VectorRemoveValue(blurEffect);
    Renderer::FrameBufferEffect* p = blurEffect;
    if (p != 0) {
        p->vf00(1);
    }
    blurEffect = 0;
}
