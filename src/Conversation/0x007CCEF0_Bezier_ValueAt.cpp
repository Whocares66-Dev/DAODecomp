namespace Bezier {
float __cdecl SolveParameter(void* points, float t);
}

namespace Bezier {
// FUNCTION: 0x007CCEF0
float __cdecl ValueAt(void* points, float t)
{
    const float* p = (const float*)points;
    float s = SolveParameter(points, t);
    float u = 1.0 - s;
    float a = 3.0 * u * u * s;
    float b = u * u * u;
    float d = 3.0 * u * s * s;
    float f = s * s * s;
    return a * p[3] + b * p[1] + d * p[5] + f * p[7];
}
}
