// Candidate for 0x006CA250 LookAt::RecomputeTargetRotation.
#include <xmmintrin.h>
// Add declarations used by this caller until the shared header exposes them.
#define Equals(...) Equals(__VA_ARGS__); static float ToAngle(const Vector3&); static float Elevation(const Vector3*)
#define Dot4(...) Dot4(__VA_ARGS__); static void* UnitW()
#define Conjugate(...) Conjugate(__VA_ARGS__); Quaternion Conjugate()
#include "Quaternion.h"
#undef Conjugate
#undef Dot4
#undef Equals

extern float g_minPitchDegrees;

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
            struct __declspec(align(16)) Direction : Vector3 {} dir;
            {
                AlignedVec4 diff;
                _mm_store_ps((float*)&diff, _mm_sub_ps(*(__m128*)&targetPosition, *(__m128*)&eyePosition));
                Vector3::Normalized(&dir, (const Vector3*)&diff);
            }
            {
                Quaternion r = Quaternion::FromYawPitchRoll(Vector3::ToAngle(dir), Vector3::Elevation(&dir), 0.0f);
                targetRotation = Quaternion::Multiply(eyeOrientation.Conjugate(), r);
            }
            targetRotation.Normalize();
            float yaw2 = Quaternion::Yaw(&targetRotation);
            float pitch2 = Quaternion::Pitch(&targetRotation);
            targetRotation = Quaternion::FromYawPitchRoll(Clamp(yaw2, 90.0f, -90.0f), Clamp(pitch2, 90.0f, -90.0f), 0.0f);
            dirty = 0;
            return;
        }
        targetRotation = neutralOffset;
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
