#include <math.h>
#include <xmmintrin.h>

namespace Math {
union Vector4f {
    struct {
        float x, y, z, w;
    };
};
}

class Vector3 {
public:
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
};

struct FMOD_VECTOR {
    float x, y, z;
};

namespace FMOD {
class Event {
public:
    static void __stdcall set3DAttributes(Event* self, const FMOD_VECTOR* a, const FMOD_VECTOR* b, const FMOD_VECTOR* c);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    bool HasEvent(bool anyState);
    char pad0[0x50];
    Math::Vector4f orientation;
    int pad1[0x12];
    FMOD::Event* unkA8;
    void Set3DOrientation(const float* forward);
};
}

// FUNCTION: 0x005BF660
void EclipsePrivate::CContent_FMOD::Set3DOrientation(const float* forward)
{
    float len = sqrtf((forward[0] * forward[0] + forward[1] * forward[1]) + forward[2] * forward[2]);
    struct { FMOD_VECTOR pos; Math::Vector4f orient; } locals;
    __m128 o;
    if (!(len > 1.001 || len < 0.9999)) {
        o = *(__m128*)Vector3::Normalized((Vector3*)&locals.orient, (const Vector3*)forward);
    } else {
        locals.orient.x = 0.0f;
        locals.orient.y = -1.0f;
        locals.orient.z = 0.0f;
        o = *(__m128*)&locals.orient;
    }
    *(__m128*)&locals.orient = o;
    *(__m128*)&orientation = o;
    if (HasEvent(true)) {

        locals.pos.x = locals.orient.x;
        locals.pos.y = locals.orient.y;
        locals.pos.z = locals.orient.z;
        FMOD::Event::set3DAttributes(unkA8, 0, 0, &locals.pos);
    }
}


