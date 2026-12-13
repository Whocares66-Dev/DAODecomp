#pragma once
#include "Math/SineEase.h"

class FloatRamp
{
  public:
    // Inline: Renderer::FBFloat32Resource's constructor 0x0045F180 zeroes fraction,
    // active, elapsed, duration and saved in its own body, and SetValue
    // 0x0045ED90 clears active, fraction, elapsed and duration (no call in either).
    FloatRamp()
    {
        fraction = 0.0f;
        active = 0;
        elapsed = 0.0f;
        duration = 0.0f;
        saved = 0.0f;
    }
    void Stop()
    {
        active = 0;
        fraction = 0.0f;
        elapsed = 0.0f;
        duration = 0.0f;
    }
    void Begin(float *from, float *to, float duration);
    void Advance(float dt);
    float from;           // +0x0
    float to;             // +0x4
    float duration;       // +0x8
    float current;        // +0xC
    float saved;          // +0x10 roof fade saved by GameModeController::ShowRoofsForScene (0x006403F0)
    float elapsed;        // +0x14
    float fraction;       // +0x18
    unsigned char active; // +0x1C
  protected:
    struct Uninitialized
    {
    };
    explicit FloatRamp(Uninitialized)
    {
    }

    Math::SineEase ease; // +0x1D, used by SineFade::Advance
};
