#include "Math/Vector4f.h"
#include <xmmintrin.h>
#include <math.h>

__declspec(align(16)) class Vector3 {
public:
    float x, y, z;

    Vector3() : x(0.0f), y(0.0f), z(0.0f) {}
    static Vector3 __cdecl ToSpherical(const Vector3* v);
};

class Stub {
public:
    int GetDword_0x0();
};

namespace Multithreading {

class TaskGroup {
public:
    void RunNextTask();
    void RunInline();
    char pad0[0x18];
    unsigned char flag18;
    unsigned char flag19;
    char pad1[2];
    Stub waiter;
};

}

// From src/Core/0x004D4650_Math_Vector4f_NormalizeW.cpp
// FUNCTION: 0x004D4650
Math::Vector4f* Math::Vector4f::NormalizeW() {
    float s = (-fabsf(w) >= 0.0f) ? 1.0f : w;
    float r = 1.0f / s;
    __declspec(align(16)) float t[4];
    t[0] = r;
    t[1] = r;
    t[2] = r;
    t[3] = r;
    __m128 b = _mm_load_ps(t);
    __m128 v = _mm_load_ps(&x);
    v = _mm_mul_ps(v, b);
    _mm_store_ps(&x, v);
    return this;
}

// From src/Core/0x004D4A40_Vector3_ToSpherical.cpp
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

// From src/Core/0x004D7CA0_Multithreading_TaskGroup_RunInline.cpp
// FUNCTION: 0x004D7CA0
void Multithreading::TaskGroup::RunInline()
{
    do {
        RunNextTask();
    } while (waiter.GetDword_0x0() >= 0);
    this->flag19 = 1;
    this->flag18 = 1;
}
