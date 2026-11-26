#include <math.h>

__declspec(align(16)) class Vector3 {
public:
    float x, y, z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    static Vector3 __cdecl ToSpherical(const Vector3* v);
};

// FUNCTION: 0x004D4A40
Vector3 __cdecl Vector3::ToSpherical(const Vector3* v)
{
    volatile float arg;
    float x = v->x;
    float y = v->y;
    float z = v->z;
    Vector3 out;

    out.x = sqrtf(x*x + y*y + z*z);
    out.y = atan2f(y, x);
    out.z = 0.0f;
    if (out.x > 0.0f) {
        // Keep the original float rounding before comparing in double precision.
        arg = z / out.x;
        double c = arg;
        float lo = -1.0 > c ? -1.0f : (float)c;
        if (1.0 < (volatile float&)lo) {
            arg = 1.0f;
            volatile float angle = (float)acos((double)arg);
            out.z = angle;
            return out;
        }
        if (-1.0 > c) {
            arg = -1.0f;
            volatile float angle = (float)acos((double)arg);
            out.z = angle;
            return out;
        }
        volatile float angle = (float)acos(c);
        out.z = angle;
    }
    return out;
}
