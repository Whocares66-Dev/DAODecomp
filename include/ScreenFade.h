#pragma once
// sizeof 0x20 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
namespace Renderer
{
class FrameBufferEffect;
class FrameBufferResource;
} // namespace Renderer

class ScreenFade
{
  public:
    void CreateEffects();           // 0x0064C630
    void Release();                 // 0x0064C540
    ScreenFade();                   // 0x0064C3F0
    ~ScreenFade();                  // 0x005BDCF0 (folded destructor)
    void SetBlurState(int mode);    // 0x0064C420
    void SetColorFade(float value); // 0x0064C5A0

    Renderer::FrameBufferEffect *blurEffect;         // +0x0 structs.csv
    Renderer::FrameBufferResource *blurTime;         // +0x4
    Renderer::FrameBufferResource *blurFadeOutStart; // +0x8
    Renderer::FrameBufferResource *blurDirection;    // +0xC
    int blurState;                                   // +0x10
    Renderer::FrameBufferEffect *colorFadeEffect;    // +0x14
    Renderer::FrameBufferResource *colorFadeTime;    // +0x18
    float colorFadeValue;                            // +0x1C
};
