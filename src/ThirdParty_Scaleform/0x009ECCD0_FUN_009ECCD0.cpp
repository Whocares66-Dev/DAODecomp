#include <math.h>
// Tests two line segments against a tolerance.
// FUNCTION: 0x009ECCD0
bool FUN_009ECCD0(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4, float epsilon)
{
    float det = (y4-y3)*(x2-x1) - (x4-x3)*(y2-y1);
    if (fabs(det) < epsilon) return 1;
    float t = (y1-y3)*(x4-x3) - (x1-x3)*(y4-y3);
    t /= det;
    float u = (y1-y3)*(x2-x1) - (y2-y1)*(x1-x3);
    u /= det;
    return t >= 0.0f && t <= 1.0f && u >= 0.0f && u <= 1.0f;
}


