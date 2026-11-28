#include "FloatRamp.h"

// From src/Rendering/0x0045E0C0_FloatRamp_Begin.cpp
// FUNCTION: 0x0045E0C0
void FloatRamp::Begin(float *from, float *to, float duration)
{
    this->from = *from;
    this->to = *to;
    this->duration = duration;
    float zero = 0.0f;
    this->elapsed = zero;
    if (duration > zero)
    {
        this->current = *from;
        this->active = 1;
        return;
    }
    this->current = *to;
    this->active = 0;
}

// From src/Rendering/0x0045F080_FloatRamp_Advance.cpp
// FUNCTION: 0x0045F080
void FloatRamp::Advance(float dt)
{
    float zero = 0.0f;
    if (duration > zero && elapsed < duration)
    {
        dt = elapsed + dt;
        elapsed = dt;
        if (duration < elapsed)
        {
            elapsed = duration;
        }
        dt = elapsed / duration;
        t = dt;
        if (dt >= 1.0f)
        {
            t = 1.0f;
            active = 0;
            current = (to - from) * t + from;
            return;
        }
        current = (to - from) * t + from;
    }
}
