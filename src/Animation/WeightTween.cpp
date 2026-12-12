#include "PCH/AnimationPCH.h"
#include "Animation/WeightTween.h"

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
void Animation::WeightTween::SetCurve(float *c, unsigned char fade)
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
        elapsedSeconds += dt;
        if (mode == 1 || mode == 2)
        {
            float x = elapsedSeconds * fractionPerSecond;
            if (!(x <= 0.0f))
            {
                if (x >= 1.0f)
                {
                    SetImmediate(targetWeight);
                    return currentWeight;
                }
                if (mode == 2)
                    x = x * x * (3.0 - 2.0 * x);
                currentWeight = (1.0f - x) * startWeight + targetWeight * x;
            }
            return currentWeight;
        }
        else if (mode == 3 && elapsedSeconds > 0.0f)
        {
            const float *p = curve;
            if (p[6] <= elapsedSeconds)
            {
                if (fadeIn != 0)
                {
                    SetImmediate(1.0f - p[7]);
                    return currentWeight;
                }
                SetImmediate(p[7]);
                return currentWeight;
            }
            float s = curveSearchStart;
            float lo = s;
            float hi = 1.0f;
            float loT = elapsedSeconds - dt;
            float hiT = p[6];
            double threshold = s_curveSearchThreshold;
            while (threshold < fabs(dt))
            {
                float t = (elapsedSeconds - loT) / (hiT - loT);
                s = (1.0f - t) * lo + hi * t;

                const double time0 = (1.0 - s) * (1.0 - s) * (1.0 - s) * p[0];
                const double time1 = s * 3.0 * (1.0 - s) * (1.0 - s) * p[2];
                const double time2 = s * 3.0 * s * (1.0 - s) * p[4];
                const double time3 = s * s * s * p[6];
                const float sampleTime = time0 + time1 + time2 + time3;
                dt = elapsedSeconds - sampleTime;
                if (dt > 0.0f)
                {
                    lo = s;
                    loT = sampleTime;
                }
                else
                {
                    hi = s;
                    hiT = sampleTime;
                }
            }

            const double weight0 = (1.0 - s) * (1.0 - s) * (1.0 - s) * p[1];
            const double weight1 = s * 3.0 * (1.0 - s) * (1.0 - s) * p[3];
            const double weight2 = s * 3.0 * s * (1.0 - s) * p[5];
            const double weight3 = s * s * s * p[7];
            currentWeight = weight0 + weight1 + weight2 + weight3;
            if (fadeIn != 0)
                currentWeight = 1.0f - currentWeight;
        }
    }
    return currentWeight;
}
