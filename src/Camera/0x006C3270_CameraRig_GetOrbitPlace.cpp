// Candidate for 0x006C3270 CameraRig::GetOrbitPlace. Check: python tools/daocheck.py <this file>

#include "CameraRig.h"
#include "Math/Vector3.h"
#include <xmmintrin.h>


struct Vec4f {
    float x, y, z, w;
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
