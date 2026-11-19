// Candidate for 0x006C3270 CameraRig::GetOrbitPlace. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>

class CameraRig {
public:
    char pad0[0x20];
    float measuredPitch;
    char pad1[0x30 - 0x24];
    int collisionMode;
    void* OrbitFarOffset(void* out);
    void* GetOrbitCentre(void* out);
    float* GetOrbitPlace(float* out);
};

struct Vec4f {
    float x, y, z, w;
};

class Vector3 {
public:
    static void* __cdecl FromSphericalVector(void* out, void* v);
};

// FUNCTION: 0x006C3270
float* CameraRig::GetOrbitPlace(float* out)
{
    Vec4f local40;
    Vec4f local30;
    Vec4f local20;
    void* v = OrbitFarOffset(&local30);
    float* p = (float*)Vector3::FromSphericalVector(&local40, v);
    float* q = (float*)GetOrbitCentre(&local20);
    *(__m128*)out = _mm_add_ps(*(__m128*)p, *(__m128*)q);
    return out;
}
