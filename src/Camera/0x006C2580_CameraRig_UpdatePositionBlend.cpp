#include <xmmintrin.h>

namespace Math {
    float __cdecl SineEaseLookup(float t);
}
namespace Vector3 {
    float* __cdecl Lerp(float* out, float* a, float* b, float t);
}

class PositionBlend {
public:
    char pad0[0x10];
    int from[4];
    int to[4];
    int pad1[(0x80 - 0x30) / 4];
    float t;
    float duration;
    int pad2[(0x90 - 0x88) / 4];
    int mode;
};

class CameraRig {
public:
    char pad0[0x80];
    __m128 rawPosition;
    bool UpdatePositionBlend(float dt, PositionBlend* b);
};

// FUNCTION: 0x006C2580
bool CameraRig::UpdatePositionBlend(float dt, PositionBlend* b)
{
    unsigned mode = b->mode;
    if (mode <= 3) {
        b->t = dt / b->duration + b->t;
    }
    if (b->t >= 1.0f) {
        rawPosition = *(__m128*)b->from;
        return true;
    }
    float local = b->t;
    switch (mode) {
    case 1:
        local = Math::SineEaseLookup(local);
        break;
    case 2: {
        double s = Math::SineEaseLookup(local);
        local = (float)(local * 0.5 + s * 0.5);
        break;
    }
    case 3: {
        double s = Math::SineEaseLookup((float)(local * 0.5 + 0.5));
        local = (float)((s - 0.5) + (s - 0.5));
        break;
    }
    }
    int out[4];
    rawPosition = *(__m128*)Vector3::Lerp((float*)out, (float*)b->to, (float*)b->from, local);
    return false;
}
