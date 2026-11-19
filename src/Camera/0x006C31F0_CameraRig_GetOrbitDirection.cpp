#include <xmmintrin.h>

class Vector3 {
public:
    float x, y, z, w;
    static void Normalized(void* out, void* in);
};

struct Vec4 {
    float x, y, z, w;
};

class CameraRig {
public:
    char pad0[0x18];
    float measuredYaw;
    char pad1[0x80 - 0x1C];
    __m128 rawPosition;
    void* GetOrbitCentre(void* out);
    void* GetOrbitDirection(void* out);
};

// FUNCTION: 0x006C31F0
void* CameraRig::GetOrbitDirection(void* out)
{
    Vec4 v;
    void* p = GetOrbitCentre(&v);
    __m128 r = rawPosition;
    __m128 c = *(__m128*)p;
    *(__m128*)&v = _mm_sub_ps(c, r);
    Vector3::Normalized(out, &v);
    return out;
}
