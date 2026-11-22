// Candidate for 0x006A7AE0 CCCreature::UpdateBodyTilt. Check: python tools/daocheck.py <this file>
#include "Quaternion.h"

class AnimBase {
public:
    void* GetOrientation(void* outQuat);
    bool SetOrientation(void* orientation);
};

class CCObject {
public:
    unsigned char IsRootMotionClipHeld();
};

class CCCreature : public CCObject {
public:
    void UpdateTerrainTilt();
    char pad0[0x154];
    AnimBase* anim154;           // 0x154
    char pad1[0xB20 - 0x158];
    int movementState;           // 0xB20
    char pad2[0xB30 - 0xB24];
    float bodyTiltA;             // 0xB30
    float bodyTiltB;             // 0xB34
    float unkB38;         // 0xB38
    float unkB3C;         // 0xB3C
    unsigned char unkB40;
    unsigned char applyAtOnce;   // 0xB41
    void UpdateBodyTilt(float dt);
};

// Retain the scalar-copy lifetime of the by-value orientation temporary.
struct BodyTiltQuaternion : Quaternion {
    BodyTiltQuaternion(const Quaternion& q) { x = q.x; y = q.y; z = q.z; w = q.w; }
    ~BodyTiltQuaternion() {}
};
__forceinline float TiltRoll(const Quaternion& q) {
    typedef float (__cdecl *RollWithScalarCopy)(BodyTiltQuaternion);
    return reinterpret_cast<RollWithScalarCopy>(&Quaternion::Roll)(q);
}

__forceinline float TiltAbs(float v) { return fabsf(v); }
// FUNCTION: 0x006A7AE0
void CCCreature::UpdateBodyTilt(float dt)
{
    static volatile float s_bodyTiltRateScaleMode2 = 0.2f;
    static volatile float s_bodyTiltRateScaleMode1 = 0.8f;
    static volatile float s_bodyTiltRateScaleRootMotion = 0.1f;
    UpdateTerrainTilt();
    float rate = 1.0f;
    if (movementState == 2) rate = s_bodyTiltRateScaleMode2;
    else if (movementState == 1) rate = s_bodyTiltRateScaleMode1;
    else if (movementState == 0 && IsRootMotionClipHeld()) rate = s_bodyTiltRateScaleRootMotion;
    float pitch, roll, yaw;
    Quaternion q;
    anim154->GetOrientation(&q);
    yaw = Quaternion::Yaw(&q);
    pitch = Quaternion::Pitch(&q);
    roll = TiltRoll(q);
    float newPitch;
    float diff = TiltAbs(bodyTiltA - pitch);
    if (diff < 1e-6f || applyAtOnce) newPitch = bodyTiltA;
    else {
        float step = unkB38 * rate * dt < diff ? unkB38 * rate * dt : diff;
        if (bodyTiltA < pitch) step = (float)(step * -1.0);
        newPitch = step + pitch;
    }
    float newRoll;
    diff = TiltAbs(bodyTiltB - roll);
    if (diff < 1e-6f || applyAtOnce) newRoll = bodyTiltB;
    else {
        float step = unkB3C * rate * dt < diff ? unkB3C * rate * dt : diff;
        if (bodyTiltB < roll) step = (float)(step * -1.0);
        newRoll = step + roll;
    }
    if (newPitch == pitch && newRoll == roll) return;
    Quaternion o = Quaternion::FromYawPitchRoll(yaw, newPitch, newRoll);
    anim154->SetOrientation(&o);
}
