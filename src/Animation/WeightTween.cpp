#include "PCH/AnimationPCH.h"
#include "Animation/WeightTween.h"

__forceinline float Abs(float x)
{
    return (float)fabs(x);
}

struct Seg
{
    float lo, loT, hiS, hiT;
    double thr;
};

// From src/Animation/0x008150F0_Animation_WeightTween_WeightTween.cpp
// FUNCTION: 0x008150F0
Animation::WeightTween::WeightTween()
{
    currentWeight = 0.0f;
    interpolationMode = 0;
}

// the exe folds this empty body with Stub::NoOp (0x005BDCF0)
Animation::WeightTween::~WeightTween()
{
}

// From src/Animation/0x00815100_Animation_WeightTween_SetImmediate.cpp
// FUNCTION: 0x00815100
void Animation::WeightTween::SetImmediate(float value)
{
    interpolationMode = 0;
    currentWeight = value;
}

// From src/Animation/0x00815110_Animation_WeightTween_SetCurve.cpp
// FUNCTION: 0x00815110
void Animation::WeightTween::SetCurve(void *c, unsigned char fade)
{
    elapsedSeconds = 0.0f;
    curveSearchStart = 0.0f;
    interpolationMode = 3;
    curve = c;
    fadeIn = fade;
}

// From src/Animation/0x00815130_Animation_WeightTween_SetLinear.cpp
// FUNCTION: 0x00815130
void Animation::WeightTween::SetLinear(float target, float blend)
{
    if (target == currentWeight)
    {
        SetImmediate(target);
        return;
    }
    interpolationMode = 1;
    elapsedSeconds = 0.0f;
    float old = currentWeight;
    startWeight = old;
    targetWeight = target;
    fractionPerSecond = blend / fabsf(target - old);
}

// From src/Animation/0x00815190_Animation_WeightTween_SetEased.cpp
// FUNCTION: 0x00815190
void Animation::WeightTween::SetEased(float target, float blend)
{
    if (target != currentWeight)
    {
        interpolationMode = 2;
        elapsedSeconds = 0.0f;
        float old = currentWeight;
        startWeight = old;
        targetWeight = target;
        fractionPerSecond = blend / fabsf(target - old);
    }
}

// From src/Animation/0x008151F0_Animation_WeightTween_Update.cpp
// FUNCTION: 0x008151F0
float Animation::WeightTween::Update(float dt)
{
    static float s_curveSearchThreshold = 0.03333333507180214f;
    int mode = interpolationMode;
    if (mode != 0)
    {
        float sum = elapsedSeconds + dt;
        elapsedSeconds = sum;
        if (mode == 1 || mode == 2)
        {
            float x = sum * fractionPerSecond;
            if (!(x <= 0.0f))
            {
                if (x >= 1.0f)
                {
                    SetImmediate(targetWeight);
                    return (volatile float &)currentWeight;
                }
                if (mode == 2)
                    x = x * x * (3.0 - 2.0 * x);
                currentWeight = (1.0f - x) * startWeight + targetWeight * x;
            }
            return (volatile float &)currentWeight;
        }
        else if (mode == 3 && sum > 0.0f)
        {
            float *p = (float *)curve;
            if (p[6] <= sum)
            {
                if (fadeIn != 0)
                {
                    SetImmediate(1.0f - p[7]);
                    return (volatile float &)currentWeight;
                }
                SetImmediate(p[7]);
                return (volatile float &)currentWeight;
            }
            float s = curveSearchStart;
            Seg g;
            g.lo = s;
            g.hiS = 1.0f;
            g.loT = sum - dt;
            g.hiT = p[6];
            g.thr = s_curveSearchThreshold;
            while (g.thr < (float)fabs(dt))
            {
                s = (elapsedSeconds - g.loT) / (g.hiT - g.loT);
                s = (1.0f - s) * g.lo + g.hiS * s;

                float v = (1.0 - s) * (1.0 - s) * (1.0 - s) * p[0] + s * 3.0 * (1.0 - s) * (1.0 - s) * p[2] +
                          s * 3.0 * s * (1.0 - s) * p[4] + s * s * s * p[6];
                dt = elapsedSeconds - v;
                if (dt > 0.0f)
                {
                    g.lo = s;
                    g.loT = v;
                }
                else
                {
                    g.hiS = s;
                    g.hiT = v;
                }
            }

            currentWeight = (1.0 - s) * (1.0 - s) * (1.0 - s) * p[1] + s * 3.0 * (1.0 - s) * (1.0 - s) * p[3] +
                            s * 3.0 * s * (1.0 - s) * p[5] + s * s * s * p[7];
            if (fadeIn != 0)
            {
                currentWeight = 1.0f - currentWeight;
                return (volatile float &)currentWeight;
            }
        }
    }
    return (volatile float &)currentWeight;
}
