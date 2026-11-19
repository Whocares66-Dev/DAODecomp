#include <math.h>

namespace Math {
float __stdcall SineEase(void* from, void* to, float t);
}

// FUNCTION: 0x005CBC90
float __stdcall Math::SineEase(void* from, void* to, float t)
{
    float x = (float)(t * 3.1415927410125732 - 1.5707963705062866);
    float s = (float)sin(x);
    float h = (float)((s + 1.0) * 0.5);
    return (*(float*)to - *(float*)from) * h + *(float*)from;
}
