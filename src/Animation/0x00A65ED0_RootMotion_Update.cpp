// Candidate for 0x00A65ED0 RootMotion::Update. Check: python tools/daocheck.py <this file>
#include <math.h>
#include <xmmintrin.h>
extern const float DAT_00B59720;

namespace Math {
struct Vector4f {
    Vector4f() {}
    __forceinline Vector4f(const Vector4f& other) { *(__m128*)this = *(__m128*)&other; }
    float x;
    float y;
    float z;
    float w;
};
}

class Vector3 {
public:
    float x;
    float y;
    float z;
    static float Magnitude(const Vector3& v);
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    static Math::Vector4f* FromYawPitchRoll(Math::Vector4f* out, float yaw, float pitch, float roll);
    static float Yaw(Quaternion* q);
    static Quaternion* Multiply(Quaternion* out, const Quaternion& a, const Quaternion& b);
    Quaternion* Conjugate(Quaternion* out);
    float* GetYAxis(float* out);
};

class AnimClip {
public:
    int GetLengthMs();
    bool GetRootTranslation(int timeMs, const Math::Vector4f* base, const Quaternion* q, float scale, Math::Vector4f* out);
    bool GetRootRotation(int timeMs, const Math::Vector4f* base, float scale, Math::Vector4f* out);
};

class RootMotion {
public:
    bool Update(Math::Vector4f* outPos, Math::Vector4f* outOrient, int dt);
    void Reset();
private:
    Math::Vector4f position;
    Math::Vector4f baseOrientation;
    Math::Vector4f currentOrientation;
    float playRate;
    float translationScale;
    float yawScale;
    int clipTimeMs;
    AnimClip* clip;
    char pad0[0xc];
    Math::Vector4f targetPosition;
    float targetYaw;
    int endTimeMs;
    unsigned char hasTargetPosition;
    unsigned char hasTargetYaw;
    unsigned char runWithoutClip;
    char pad1[0x1];
    float pauseFactor;
};

static __forceinline __m128 SubtractPosition(Math::Vector4f target, Math::Vector4f start)
{
    return _mm_sub_ps(*(__m128*)&target, *(__m128*)&start);
}

// FUNCTION: 0x00A65ED0
bool RootMotion::Update(Math::Vector4f* outPos, Math::Vector4f* outOrient, int dt)
{
    __declspec(align(16)) Math::Vector4f d, temp, extra;
    Math::Vector4f* posOut = outPos;
    Math::Vector4f* oriOut = outOrient;
    float ratio;
    float t = (float)dt;
    volatile int zero = 0;
    bool result = false;
    int step = (int)(playRate * t * pauseFactor);
    if (!(step > 0)) {
        return false;
    }

    clipTimeMs += step;
    if (clip != 0 || runWithoutClip != 0) {
    if (clipTimeMs < endTimeMs) {
        ratio = (float)(t / (float)(endTimeMs - clipTimeMs));
        if (1.0 < ratio) {
            ratio = 1.0f;
        }
        if (hasTargetPosition) {

            *(__m128*)&d = SubtractPosition(targetPosition, position);
            float mag = Vector3::Magnitude(*(Vector3*)&d);
            if (mag > 0.000001f) {

                Math::Vector4f* nn = (Math::Vector4f*)Vector3::Normalized((Vector3*)&temp, (const Vector3*)&d);

                *(__m128*)&d = *(__m128*)nn;
                float s = mag * ratio;

                temp.x = d.x * s;
                temp.y = d.y * s;
                temp.z = d.z * s;
                *(__m128*)&position = _mm_add_ps(*(__m128*)&position, *(__m128*)&temp);
            }
        }
        if (hasTargetYaw) {

            Quaternion::FromYawPitchRoll(&temp, targetYaw, 0.0f, 0.0f);
            Quaternion* orientation = (Quaternion*)&baseOrientation;
            Quaternion* conj = orientation->Conjugate((Quaternion*)&extra);
            Quaternion::Multiply((Quaternion*)&d, *(Quaternion*)&temp, *conj);
            float fVar8 = Quaternion::Yaw(orientation);
            float fVar9 = Quaternion::Yaw((Quaternion*)&d);
            if ((float)fabs(fVar9) > 0.000001f) {
                Math::Vector4f* p = Quaternion::FromYawPitchRoll(&extra, (float)(fVar9 * ratio) + fVar8, 0.0f, 0.0f);
                orientation->x = p->x;
                orientation->y = p->y;
                orientation->z = p->z;
                orientation->w = p->w;
            }
        }
    }
    if (clip != 0) {
        bool wrapped = false;
        if (clipTimeMs > clip->GetLengthMs()) {
            clipTimeMs = clip->GetLengthMs();
            wrapped = true;
        }

        Math::Vector4f* src;
        if (hasTargetYaw) {
            src = Quaternion::FromYawPitchRoll(&extra, targetYaw, 0.0f, 0.0f);
        } else {
            src = &currentOrientation;
        }
        d.x = src->x;
        d.y = src->y;
        d.z = src->z;
        d.w = src->w;
        clip->GetRootTranslation(clipTimeMs, &position, (const Quaternion*)&d, translationScale, posOut);
        clip->GetRootRotation(clipTimeMs, &baseOrientation, yawScale, oriOut);
        if (wrapped) {
            Reset();
        }
        result = true;
    } else {
    if (hasTargetPosition) {
        *(__m128*)posOut = *(__m128*)&position;
        result = true;
    }
    if (hasTargetYaw) {

        float* r = ((Quaternion*)&baseOrientation)->GetYAxis((float*)&extra);
        *(__m128*)oriOut = *(__m128*)r;
        result = true;
    }
    }
    }
    return result;
}
