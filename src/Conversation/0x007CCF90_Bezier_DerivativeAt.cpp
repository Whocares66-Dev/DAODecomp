// Candidate for 0x007CCF90 Bezier::DerivativeAt.

namespace Bezier {
float __cdecl SolveParameter(void* points, float t);
}

namespace Bezier {
// FUNCTION: 0x007CCF90
float __cdecl DerivativeAt(const float* pointsTimeValue4, float t)
{
    float s = SolveParameter((void*)pointsTimeValue4, t);
    return ((3.0 - s * 12.0) + s * 9.0 * s) * pointsTimeValue4[3] +
           pointsTimeValue4[1] * ((s * 6.0 - 3.0 * s * s) - 3.0) +
           pointsTimeValue4[5] * (s * 6.0 - s * 9.0 * s) + pointsTimeValue4[7] * (3.0 * s * s);
}
}
