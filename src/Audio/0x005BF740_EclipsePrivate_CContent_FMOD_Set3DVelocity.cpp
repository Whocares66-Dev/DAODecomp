#include <xmmintrin.h>

namespace FMOD {
class Event {
public:
    static void __stdcall set3DAttributes(Event* self, const float* pos, const float* vel, const float* alt);
};
}

namespace EclipsePrivate {
class CContent_FMOD {
public:
    int pad0[24];
    __m128 velocity;
    int pad1[(0xA8 - 0x70) / 4];
    FMOD::Event* unkA8;
    bool HasEvent(bool flag);
    void Set3DVelocity(const float* v);
};
}

// FUNCTION: 0x005BF740
void EclipsePrivate::CContent_FMOD::Set3DVelocity(const float* v)
{
    velocity = _mm_load_ps(v);
    if (HasEvent(true)) {
        float local[3] = { v[0], v[1], v[2] };
        FMOD::Event::set3DAttributes(unkA8, 0, local, 0);
    }
}
