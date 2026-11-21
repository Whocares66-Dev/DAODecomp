// Candidate for 0x006CA250 LookAt::RecomputeTargetRotation.
#include <xmmintrin.h>

extern float g_minPitchDegrees;

__declspec(align(16)) struct Vector3 {
    float x, y, z;
    static void Normalized(Vector3* __restrict out, const Vector3* v);
    static float Elevation(const Vector3* v);
    static float ToAngle(const Vector3& v);
};

struct Quaternion {
    float x, y, z, w;
    __forceinline void Set(const Quaternion& q) { x=q.x; y=q.y; z=q.z; w=q.w; }
    Quaternion* Conjugate(Quaternion* __restrict out);
    void Normalize();
    static Quaternion Multiply(const Quaternion& a, const Quaternion& b);
    static Quaternion FromYawPitchRoll(float yaw, float pitch, float roll);
    static float Yaw(Quaternion* q);
    static float Pitch(Quaternion* q);
};

namespace Math {
struct Vector4f {
    float x, y, z, w;
    static void* UnitW();
};
}

struct LookAt {
    char pad0[0xdc];
    int state;
    Math::Vector4f eyePosition;
    Quaternion eyeOrientation;
    char pad1[0x120 - 0x100];
    Math::Vector4f targetPosition;
    unsigned char hasTarget;
    char pad2[0x134 - 0x131];
    Quaternion neutralOffset;
    unsigned char dirty;
    char pad3[0x15c - 0x145];
    Quaternion targetRotation;

    void RecomputeTargetRotation();
};

__declspec(align(16)) struct AlignedVec4 {
    float x, y, z, w;
};

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))
__forceinline float Clamp(float value, float maximum, float minimum)
{
    return MINM(MAXM(value, minimum), maximum);
}

// FUNCTION: 0x006CA250
void LookAt::RecomputeTargetRotation()
{
    if (state == 1) {
        if (hasTarget != 0) {
            Vector3 dir;
            {
                AlignedVec4 diff;
                _mm_store_ps((float*)&diff, _mm_sub_ps(*(__m128*)&targetPosition, *(__m128*)&eyePosition));
                Vector3::Normalized(&dir, (const Vector3*)&diff);
            }
            {
                Quaternion r = Quaternion::FromYawPitchRoll(Vector3::ToAngle(dir), Vector3::Elevation(&dir), 0.0f);
                Quaternion conj;
                targetRotation.Set(Quaternion::Multiply(*eyeOrientation.Conjugate(&conj), r));
            }
            targetRotation.Normalize();
            float yaw2 = Quaternion::Yaw(&targetRotation);
            float pitch2 = Quaternion::Pitch(&targetRotation);
            targetRotation.Set(Quaternion::FromYawPitchRoll(Clamp(yaw2, 90.0f, -90.0f), Clamp(pitch2, 90.0f, -90.0f), 0.0f));
            dirty = 0;
            return;
        }
        targetRotation.Set(neutralOffset);
        dirty = 0;
        return;
    }
    float* v = (float*)Math::Vector4f::UnitW();
    targetRotation.x = v[0];
    targetRotation.y = v[1];
    targetRotation.z = v[2];
    targetRotation.w = v[3];
    dirty = 0;
}
