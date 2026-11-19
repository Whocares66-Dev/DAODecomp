// Candidate for 0x00A65BD0 RootMotion::Start.

#include <xmmintrin.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};
}

class Quaternion {
public:
    static float Yaw(void* q);
    static Math::Vector4f* FromYawPitchRoll(Math::Vector4f* out, float yaw, float pitch, float roll);
};

class AnimClip {
public:
    bool HasGobAnim();
};

class RootMotion {
public:
    void Start(void* clip, void* pos, void* orientation, float rate);
private:
    Math::Vector4f position;
    Math::Vector4f baseOrientation;
    Math::Vector4f currentOrientation;
    float playRate;
    float translationScale;
    float yawScale;
    int clipTimeMs;
    void* clip;
};

// FUNCTION: 0x00A65BD0
void RootMotion::Start(void* clip, void* pos, void* orientation, float rate)
{
    clipTimeMs = 0;
    if (clip != 0 && ((AnimClip*)clip)->HasGobAnim()) {
        this->clip = clip;
    } else {
        this->clip = 0;
    }
    *(__m128*)&position = *(__m128*)pos;
    Math::Vector4f tmp;
    Math::Vector4f* r = Quaternion::FromYawPitchRoll(&tmp, Quaternion::Yaw(orientation), 0.0f, 0.0f);
    baseOrientation.x = r->x;
    baseOrientation.y = r->y;
    baseOrientation.z = r->z;
    baseOrientation.w = r->w;
    currentOrientation.x = baseOrientation.x;
    currentOrientation.y = baseOrientation.y;
    currentOrientation.z = baseOrientation.z;
    currentOrientation.w = baseOrientation.w;
    playRate = rate;
    translationScale = 1.0f;
    yawScale = 1.0f;
}
