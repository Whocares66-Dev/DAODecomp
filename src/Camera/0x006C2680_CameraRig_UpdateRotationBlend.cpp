struct Quat {
    float x, y, z, w;
};

struct RotationBlendSource {
    char pad0[0x60];
    Quat from;
    Quat to;
    float t;
    float duration;
    float elapsed;
    int pad1;
    int reverse;
};

namespace Math {
    float __cdecl SineEaseLookup(float t);
}

namespace Quaternion {
    void* __cdecl Slerp(void* out, void* a, void* b, float t);
}

class CameraRig {
public:
    char pad0[0x90];
    Quat orientation;
    bool UpdateRotationBlend(float dt, RotationBlendSource* src);
};

// FUNCTION: 0x006C2680
bool CameraRig::UpdateRotationBlend(float dt, RotationBlendSource* src)
{
    bool reverse = src->reverse != 0;
    Quat from;
    from.x = src->from.x;
    from.y = src->from.y;
    from.z = src->from.z;
    from.w = src->from.w;
    Quat to;
    to.x = src->to.x;
    to.y = src->to.y;
    to.z = src->to.z;
    to.w = src->to.w;
    float t = src->t;
    float prev = src->elapsed;
    if (t == 0.0f) {
    orientation.x = from.x;
    orientation.y = from.y;
    orientation.z = from.z;
    orientation.w = from.w;
    return true;
    }
    if (reverse == true) prev += dt / t; else prev += t * dt / src->duration;
    src->elapsed = prev;
    if (prev >= 1.0f) {
    orientation.x = from.x;
    orientation.y = from.y;
    orientation.z = from.z;
    orientation.w = from.w;
    return true;
    }
    prev = Math::SineEaseLookup(prev);
    Quat out;
    Quat* r = (Quat*)Quaternion::Slerp(&out, &to, &from, prev);
    orientation.x = r->x;
    orientation.y = r->y;
    orientation.z = r->z;
    orientation.w = r->w;
    return false;
}
