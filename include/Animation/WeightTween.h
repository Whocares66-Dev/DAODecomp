#pragma once

#include <math.h>

namespace Animation
{
class WeightTween
{
  public:
    WeightTween();
    // Empty and out of line: folded into 0x005BDCF0 (Stub::NoOp); ~Entry 0x00811E30 calls it.
    ~WeightTween();
    void SetImmediate(float value);
    void SetCurve(void *c, unsigned char fade);
    void SetLinear(float target, float blend);
    void SetEased(float target, float blend);
    float Update(float dt);
    int unk0;   // +0x0 own, 7 files; also: ? data (used, 1 files)
    float unk4; // +0x4 own, 5 files; also: int unk4 (own, 1 files), float weight
                // (used, 1 files)
    union {
        float unk8;
        void *curve;
    };
    float unkC; // +0xC own, 5 files
    union {
        float unk10;
        unsigned char fadeIn;
    };
    volatile float unk14;
};
} // namespace Animation
