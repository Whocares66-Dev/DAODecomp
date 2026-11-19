#include <math.h>

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() {}
    Vector4f(const Vector4f& o) { x = o.x; y = o.y; z = o.z; w = o.w; }
    ~Vector4f() {}
    Vector4f& operator=(const Vector4f& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; }
};
}

class AnimClip {
public:
    int GetLengthMs();
    void GetGobRotation(int lengthMs, Math::Vector4f* out);
};

class Quaternion {
public:
    static float Yaw(Math::Vector4f* q);
    static float Pitch(Math::Vector4f* q);
    static float Roll(Math::Vector4f q);
    static Math::Vector4f* FromYawPitchRoll(Math::Vector4f* out, float yaw, float pitch, float roll);
    static Math::Vector4f* Multiply(Math::Vector4f* out, const Math::Vector4f* a, const Math::Vector4f* b);
};

class RootMotion {
public:
    void SetYawScale(float scale);
private:
    Math::Vector4f position;
    Math::Vector4f baseOrientation;
    Math::Vector4f currentOrientation;
    float playRate;
    float translationScale;
    float yawScale;
    int clipTimeMs;
    AnimClip* clip;
    Math::Vector4f targetPosition;
};

// FUNCTION: 0x00A65D10
void RootMotion::SetYawScale(float scale)
{
    yawScale = scale;
    scale = (float)(scale - 1.0);
    scale = (float)fabs(scale);
    if (scale > 1e-6f) {
        if (clip != 0) {
            Math::Vector4f local;
            local.x = 0.0f;
            local.y = 0.0f;
            local.z = 0.0f;
            local.w = 1.0f;
            clip->GetGobRotation(clip->GetLengthMs(), &local);
            float yawT = (float)((yawScale - 1.0) * Quaternion::Yaw(&local));
            float pitchT = (float)((yawScale - 1.0) * Quaternion::Pitch(&local));
            float rollT = (float)((yawScale - 1.0) * Quaternion::Roll(local));
            Math::Vector4f q;
            Quaternion::FromYawPitchRoll(&q, yawT, pitchT, rollT);
            Math::Vector4f m;
            Math::Vector4f* p = Quaternion::Multiply(&m, &q, &baseOrientation);
            currentOrientation.x = p->x;
            currentOrientation.y = p->y;
            currentOrientation.z = p->z;
            currentOrientation.w = p->w;
        }
    } else {
        currentOrientation.x = baseOrientation.x;
        currentOrientation.y = baseOrientation.y;
        currentOrientation.z = baseOrientation.z;
        currentOrientation.w = baseOrientation.w;
    }
}
