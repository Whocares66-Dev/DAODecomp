// Candidate for 0x007CBA90 MeleeRing::StandPoint.
#include <xmmintrin.h>

__declspec(align(16)) struct Vector3 {
    float x, y, z, w;
};

namespace Math {
struct __declspec(align(16)) Vector4f {
    union {
        struct { float x, y, z, w; };
        __m128 value;
    };
    __forceinline Vector4f(__m128 v) : value(v) {}
    __forceinline void operator+=(__m128 v) { value = _mm_add_ps(value, v); }
};
}


namespace ECBase {
template<class T> class ECStaticArray {
public:
    static T s_default;
};
template<class T> T ECStaticArray<T>::s_default;
}

class MeleeRing {
public:
    class Place {
    public:
        unsigned int index;
        int unk4;
        bool disabled;
    };
    Math::Vector4f centre;
    char pad0[0x14];
    float offset;
    char pad1[0x48 - 0x28];
    Place** placesData;
    unsigned int placesCount;

    static float s_standPointMinStep;
    bool StandPoint(Math::Vector4f* out, unsigned int index, unsigned int areaId, float dist, float den, float space, bool nearOK);
    Vector3* PlaceDirection(Vector3* out, unsigned int* index);
    bool PointFits(float* point, int areaId, float radius);
};

float MeleeRing::s_standPointMinStep = 0.01f;

// FUNCTION: 0x007CBA90
bool MeleeRing::StandPoint(Math::Vector4f* out, unsigned int index, unsigned int areaId, float dist, float den, float space, bool nearOK)
{
    static float s_standPointStepFraction = 0.1f;
    Math::Vector4f* o = out;
    MeleeRing::Place** pp;
    if (index >= placesCount)
        pp = &ECBase::ECStaticArray<MeleeRing::Place*>::s_default;
    else
        pp = placesData + index;

    Vector3 dir;
    PlaceDirection(&dir, &(*pp)->index);

    Vector3 sc;
    sc.x = dir.x * den;
    sc.y = dir.y * den;
    sc.z = dir.z * den;

    Vector3 pt;
    *(__m128*)&pt = _mm_add_ps(*(__m128*)&centre, *(__m128*)&sc);
    if (PointFits((float*)&pt, areaId, space)) {
        *(__m128*)o = *(__m128*)&pt;
        return true;
    }
    if (nearOK) {
        double fVar1 = s_standPointStepFraction * (den - dist);
        float fVar2 = (float)(fVar1 > s_standPointMinStep ? fVar1 : s_standPointMinStep);

        float r = den - fVar2;
        double dd = dist;
        if (dd < r) {
            do {
                Vector3 sc2;
                Math::Vector4f c(*(__m128*)&centre);
                sc2.x = *(volatile float*)&dir.x * r;
                sc2.y = *(volatile float*)&dir.y * r;
                sc2.z = dir.z * r;
                c += *(__m128*)&sc2;
                *(__m128*)&pt = c.value;
                if (PointFits((float*)&pt, areaId, space)) {
                    *(__m128*)o = *(__m128*)&pt;
                    return true;
                }
                r = r - fVar2;
            } while (dd < r);
        }
    }
    return false;
}


