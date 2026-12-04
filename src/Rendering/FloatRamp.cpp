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
