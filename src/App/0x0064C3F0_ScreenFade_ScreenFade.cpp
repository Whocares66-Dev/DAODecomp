// Candidate for 0x0064C3F0 ScreenFade::ScreenFade.

#include "ScreenFade.h"
namespace Renderer {
class FrameBufferEffect;
class FrameBufferResource;
}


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
