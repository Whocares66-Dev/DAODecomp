#include <math.h>
#include <xmmintrin.h>

namespace Math {
struct Vector4f {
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
    static float ToAngle(const Vector3& v);
    static float* FromAngle(float* out, float angle);
};

class Angle {
public:
    static float Wrap(float angle, float lo, float hi);
};

class CCCreature;

class PlayerSteering {
public:
    CCCreature* creature;
    int pad4[(0x10 - 4) / 4];
    Math::Vector4f direction;

    void LimitTurnRate(float* direction, float dt);
};

__declspec(align(16)) struct AlignedVec4 {
    float x;
    float y;
    float z;
    float w;
};

// FUNCTION: 0x00763850
void PlayerSteering::LimitTurnRate(float* direction, float dt)
{
    static float s_maxTurnDegreesPerSecond = 360.0f;
    static float s_snapAngleDegrees = 100.0f;
    if (!(s_maxTurnDegreesPerSecond > 0.0f)) {
        return;
    }
    float d2 = direction[1] * direction[1] + direction[0] * direction[0] + direction[2] * direction[2];
    if (!(d2 > 0.0f)) {
        return;
    }
    Math::Vector4f* v = &this->direction;
    float mm = v->y * v->y + v->x * v->x + v->z * v->z;
    if (!(mm > 0.0f)) {
        return;
    }
    float dot = v->y * direction[1] + v->x * direction[0] + direction[2] * v->z;
    double dd = dot;
    float ang = s_snapAngleDegrees * 0.017453279346227646;
    float cosv = (float)cos(ang);
    if (!((float)dd > cosv)) {
        return;
    }
    if (!(dot < 1.0f)) {
        return;
    }
    float a1 = Vector3::ToAngle(*(const Vector3*)v);
    float a2 = Vector3::ToAngle(*(const Vector3*)direction);
    float w = Angle::Wrap(a2 - a1, -180.0f, 180.0f);
    float angle;
    if (w > 0.0f) {
        angle = ((s_maxTurnDegreesPerSecond * dt + a1) < (w + a1)) ? (s_maxTurnDegreesPerSecond * dt + a1) : (w + a1);
    } else {
        angle = ((a1 - s_maxTurnDegreesPerSecond * dt) > (a1 + w)) ? (a1 - s_maxTurnDegreesPerSecond * dt) : (a1 + w);
    }
    AlignedVec4 tmp;
    float* result = Vector3::FromAngle((float*)&tmp, angle);
    *(__m128*)direction = *(__m128*)result;
}
