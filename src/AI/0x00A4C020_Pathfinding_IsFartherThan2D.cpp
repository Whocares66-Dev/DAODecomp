// Candidate for 0x00A4C020 Pathfinding::IsFartherThan2D.

#include <math.h>

namespace Pathfinding {
int __stdcall IsFartherThan2D(float* a, float* b, float r);
}

// FUNCTION: 0x00A4C020
int __stdcall Pathfinding::IsFartherThan2D(float* a, float* b, float r)
{
    float dx = fabsf(a[0] - b[0]);
    float dy = fabsf(a[1] - b[1]);
    if (dx * dx + dy * dy > r * r)
        return 1;
    return 0;
}
