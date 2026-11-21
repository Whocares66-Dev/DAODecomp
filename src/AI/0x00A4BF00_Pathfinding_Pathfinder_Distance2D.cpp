#include <math.h>

namespace Pathfinding {
class Pathfinder { public: float Distance2D(float* a, float* b); };
};

// FUNCTION: 0x00A4BF00
float Pathfinding::Pathfinder::Distance2D(float* a, float* b)
{
    static float s_sqrt2 = sqrt(2.0f);
    float d0 = a[0] - b[0];
    float dx = (float)fabs(d0);
    float d1 = a[1] - b[1];
    float dy = (float)fabs(d1);
    if (!(dy > dx + 9.999999974752427e-07) && dx - 9.999999974752427e-07 <= dy)
        return dx * s_sqrt2;
    if (!(0.0 > dx + 9.999999974752427e-07) && dx - 9.999999974752427e-07 <= 0.0)
        return dy;
    if (!(0.0 > dy + 9.999999974752427e-07) && dy - 9.999999974752427e-07 <= 0.0)
        return dx;
    double s = dy; s *= s; s += (double)dx * dx;
    return (float)sqrt((float)s);
}

