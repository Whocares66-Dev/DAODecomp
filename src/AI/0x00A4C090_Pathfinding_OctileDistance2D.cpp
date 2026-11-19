#include <math.h>

class Pathfinding {
public:
    static float __stdcall OctileDistance2D(float* a, float* b);
};

// FUNCTION: 0x00A4C090
float __stdcall Pathfinding::OctileDistance2D(float* a, float* b)
{
    static unsigned s_guard;
    static float s_sqrt2;
    if ((s_guard & 1) == 0) {
        s_guard |= 1;
        volatile float t = (float)sqrt(2.0);
        s_sqrt2 = t;
    }
    float dx = fabs(a[0] - b[0]);
    float dy = fabs(a[1] - b[1]);
    if (dx > dy)
        return (dx - dy) + dy * s_sqrt2;
    return (dy - dx) + s_sqrt2 * dx;
}
