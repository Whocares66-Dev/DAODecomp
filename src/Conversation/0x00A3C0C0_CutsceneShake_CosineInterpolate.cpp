// Candidate for 0x00A3C0C0 CutsceneShake_CosineInterpolate.
#include <math.h>

// FUNCTION: 0x00A3C0C0
float __cdecl CutsceneShake_CosineInterpolate(float a, float b, float x)
{
    x = (float)cos((float)(x * 3.1415927410125732));
    double f = (1.0 - x) * 0.5;
    return (float)(f * b + a * (1.0 - f));
}
