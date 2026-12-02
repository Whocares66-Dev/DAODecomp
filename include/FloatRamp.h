#pragma once
#include "Math/SineEase.h"

class FloatRamp
{
  public:
    // Inline: Renderer::FBFloat32Resource's constructor 0x0045F180 zeroes t,
    // active, elapsed, duration and +0x10 in its own body, and SetValue
    // 0x0045ED90 clears active, t, elapsed and duration (no call in either).
    FloatRamp()
    {
        t = 0.0f;
        active = 0;
        elapsed = 0.0f;
        duration = 0.0f;
        unk10 = 0.0f;
    }
    void Stop()
    {
        active = 0;
        t = 0.0f;
        elapsed = 0.0f;
        duration = 0.0f;
    }
    void Begin(float *from, float *to, float duration);
    void Advance(float dt);
    float from;     // +0x0 own, 2 files [type?]; also: float from (structs.csv, 1
                    // files)
    float to;       // +0x4 own, 2 files
    float duration; // +0x8 own, 2 files
    float current;  // +0xC own, 2 files
    union {
        float unk10;
        float saved;
    }; // +0x10, zeroed by the constructor; not read by Begin or Advance
    float elapsed; // +0x14 own, 2 files
    union {
        volatile float t;
        float fraction;
    }; // +0x18 own, 1 files [width from tsv]; also: float t
       // (structs.csv, 1 files)
    unsigned char active; // +0x1C own, 2 files; also: uint8_t active (structs.csv, 1 files)
  protected:
    struct Uninitialized
    {
    };
    explicit FloatRamp(Uninitialized)
    {
    }

    Math::SineEase ease; // +0x1D, used by SineFade::Advance   // +0x1D to the end, unproven
};
