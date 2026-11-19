// Candidate for 0x0064C3F0 ScreenFade::ScreenFade.

namespace Renderer {
class FrameBufferEffect;
class FrameBufferResource;
}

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

    ScreenFade();
};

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
