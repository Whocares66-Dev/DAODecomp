#pragma once

class Bezier
{
  public:
    // Each control point stores its time followed by its value.
    static float __cdecl SolveParameter(const float points[4][2], float t);
    static float __cdecl ValueAt(const float points[4][2], float t);
    static float __cdecl DerivativeAt(const float points[4][2], float t);

  private:
    static __forceinline float CubicCoordinate(const float points[4][2], unsigned int coordinate, float s)
    {
        float u = 1.0 - s;
        float w0 = u * u * u;
        float w1 = 3.0 * u * u * s;
        float w2 = 3.0 * u * s * s;
        float w3 = s * s * s;
        return w1 * points[1][coordinate] + w0 * points[0][coordinate] + w2 * points[2][coordinate] +
               w3 * points[3][coordinate];
    }
};
