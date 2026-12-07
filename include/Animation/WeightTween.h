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
    void SetCurve(float *c, unsigned char fade);
    void SetLinear(float target, float blend);
    void SetEased(float target, float blend);
    float Update(float dt);
    int interpolationMode;
    float currentWeight;
    union {
        float startWeight;
        float *curve;
    };
    union {
        float targetWeight;
        float curveSearchStart;
    };
    union {
        float fractionPerSecond;
        unsigned char fadeIn;
    };
    volatile float elapsedSeconds;
};
} // namespace Animation
