#include <math.h>

class Vector3 {
public:
    float x;
    float y;
    float z;
    Vector3() {}
    Vector3(float a, float b, float c) : x(a), y(b), z(c) {}
    __forceinline float Dot(const Vector3& o) const { return x * o.x + y * o.y + z * o.z; }
    static float Length2D(float* v);
};

// FUNCTION: 0x00679FB0
float Vector3::Length2D(float* v)
{
    __declspec(align(16)) Vector3 t(v[0], v[1], 0.0f);
    return sqrtf(t.Dot(t));
}
