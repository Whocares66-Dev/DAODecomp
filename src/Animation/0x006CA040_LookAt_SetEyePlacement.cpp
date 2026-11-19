// Candidate for 0x006CA040 LookAt::SetEyePlacement.
#include <xmmintrin.h>

struct Quaternion {
    float x, y, z, w;
    static Quaternion* Multiply(Quaternion* out, const Quaternion* a, const Quaternion* b);
};

struct LookAt {
    char pad0[0xe0];
    __m128 eyePosition;
    Quaternion eyeOrientation;
    Quaternion eyeRotation;
    Quaternion eyeOffsetRotation;
    char pad1[0x144 - 0x120];
    unsigned char dirty;

    void SetEyePlacement(void *eyePosition, void *rotation, void *offset);
};

// FUNCTION: 0x006CA040
void LookAt::SetEyePlacement(void *eyePosition, void *rotation, void *offset)
{
    if (eyePosition != 0) {
        *(__m128 *)&this->eyePosition = *(__m128 *)eyePosition;
    }
    if (rotation != 0) {
        eyeRotation.x = ((float *)rotation)[0];
        eyeRotation.y = ((float *)rotation)[1];
        eyeRotation.z = ((float *)rotation)[2];
        eyeRotation.w = ((float *)rotation)[3];
    }
    if (offset != 0) {
        eyeOffsetRotation.x = ((float *)offset)[0];
        eyeOffsetRotation.y = ((float *)offset)[1];
        eyeOffsetRotation.z = ((float *)offset)[2];
        eyeOffsetRotation.w = ((float *)offset)[3];
    }
    Quaternion tmp;
    Quaternion* p = Quaternion::Multiply(&tmp, &eyeRotation, &eyeOffsetRotation);
    float* src = (float*)p;
    float* dst = (float*)&eyeOrientation;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dirty = 1;
}
