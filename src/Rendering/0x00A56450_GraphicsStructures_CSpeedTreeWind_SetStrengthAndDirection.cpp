// Candidate for 0x00A56450 GraphicsStructures::CSpeedTreeWind::SetStrengthAndDirection.
#include <xmmintrin.h>

namespace ECBase {
template<class T> struct ECDynArray {
    static T s_default;
};
}

namespace Math {
__declspec(align(16)) struct Vector4f {
    float x, y, z, w;
};
}

namespace GraphicsStructures {
class CSpeedTreeWind {
public:
    class WindInstance {
    public:
        char pad0[0x44];
        float unk44;
        float unk48;
        char pad1[0x4];
        float unk50;
        float unk54;
        float unk58;
        char pad2[0x4];
        float unk60;
        float unk64;
        float unk68;
        char pad3[0x4];
        float unk70;
        float unk74;
        float unk78;
    };
    char pad0[0x34];
    float strength;
    int pad1[2];
    Math::Vector4f direction;
    char pad2[0xD0 - 0x50];
    WindInstance** windInstances;
    unsigned int windInstanceCount;
    void SetStrengthAndDirection(float strength, void* direction, bool all);
};
}

#include <math.h>

class Vector3 {
public:
    float x;
    float y;
    float z;
    static __forceinline float* UnitX();
    static void Normalized(Vector3* __restrict out, const Vector3* v);
};

__forceinline float* Vector3::UnitX()
{
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_vector.x = 1.0f;
        s_vector.y = 0.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector.x;
}


void Vector3::Normalized(Vector3* __restrict out, const Vector3* v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f) {
        float* u = Vector3::UnitX();
        out->x = u[0];
        out->y = u[1];
        out->z = u[2];
        return;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
}


#define DAO_SLOT_BLOCK(IDX, COND) \
    pp = (COND) ? (WindInstance**)&ECBase::ECDynArray<WindInstance*>::s_default : &windInstances[IDX]; \
    w = *pp; \
    if (w != 0) { \
        w->unk44 = strength; w->unk54 = x; w->unk64 = y; w->unk74 = z; \
        if (all) { w->unk48 = strength; w->unk58 = x; w->unk68 = y; w->unk78 = z; } \
    }

// FUNCTION: 0x00A56450
void GraphicsStructures::CSpeedTreeWind::SetStrengthAndDirection(float strength, void* direction, bool all)
{
    if (strength > 1.0f) {
        strength = 1.0f;
    } else if (strength < 0.0f) {
        strength = 0.0f;
    }
    this->strength = strength;
    Math::Vector4f n;
    Vector3::Normalized((Vector3*)&n, (const Vector3*)direction);
    _mm_store_ps(&this->direction.x, *(__m128*)&n);
    unsigned int count = windInstanceCount;
    for (unsigned int i=0; i<count; ++i) {
        WindInstance** pp = i >= windInstanceCount ? &ECBase::ECDynArray<WindInstance*>::s_default : &windInstances[i];
        WindInstance* w = *pp;
        if (w) {
            w->unk44 = strength; w->unk54=n.x; w->unk64=n.y; w->unk74=n.z;
            if (all) { w->unk48=strength; w->unk58=n.x; w->unk68=n.y; w->unk78=n.z; }
        }
    }
}
