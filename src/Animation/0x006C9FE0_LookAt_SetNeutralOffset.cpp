struct Quat4 {
    float x;
    float y;
    float z;
    float w;
    Quat4& operator=(const Quat4& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};

namespace Quaternion {
Quat4* __cdecl FromYawPitchRoll(void* out, float yaw, float pitch, float roll);
}

struct LookAt {
    char pad0[0x134];
    Quat4 neutralOffset;
    unsigned char dirty;

    void SetNeutralOffset(float yaw, float pitch);
};

// FUNCTION: 0x006C9FE0
void LookAt::SetNeutralOffset(float yaw, float pitch)
{
    Quat4 q;
    neutralOffset = *Quaternion::FromYawPitchRoll(&q, yaw, pitch, 0.0f);
    dirty = 1;
}
