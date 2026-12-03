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
typedef char ScreenFade_off_blurEffect[offsetof(ScreenFade, blurEffect) == 0x0 ? 1 : -1];
typedef char ScreenFade_off_blurTime[offsetof(ScreenFade, blurTime) == 0x4 ? 1 : -1];
typedef char ScreenFade_off_blurFadeOutStart[offsetof(ScreenFade, blurFadeOutStart) == 0x8 ? 1 : -1];
typedef char ScreenFade_off_blurDirection[offsetof(ScreenFade, blurDirection) == 0xC ? 1 : -1];
typedef char ScreenFade_off_blurState[offsetof(ScreenFade, blurState) == 0x10 ? 1 : -1];
typedef char ScreenFade_off_colorFadeEffect[offsetof(ScreenFade, colorFadeEffect) == 0x14 ? 1 : -1];
typedef char ScreenFade_off_colorFadeTime[offsetof(ScreenFade, colorFadeTime) == 0x18 ? 1 : -1];
typedef char ScreenFade_off_colorFadeValue[offsetof(ScreenFade, colorFadeValue) == 0x1C ? 1 : -1];
typedef char ScreenFade_size[sizeof(ScreenFade) == 0x20 ? 1 : -1];
