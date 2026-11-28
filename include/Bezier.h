#pragma once

class Bezier
{
  public:
    // Each control point stores its time followed by its value.
    static float __cdecl SolveParameter(const float points[4][2], float t);
    static float __cdecl ValueAt(const float points[4][2], float t);
    static float __cdecl DerivativeAt(const float points[4][2], float t);
};
