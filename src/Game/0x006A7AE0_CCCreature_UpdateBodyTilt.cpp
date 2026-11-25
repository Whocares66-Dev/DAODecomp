// Candidate for 0x006A7AE0 CCCreature::UpdateBodyTilt. Check: python tools/daocheck.py <this file>
#include "CCCreature.h"
#include "Quaternion.h"
#include "AnimBase.h"
#include <math.h>

__forceinline float TiltAbs(float v) { return fabsf(v); }

// FUNCTION: 0x006A7AE0
void CCCreature::UpdateBodyTilt(float dt)
{
    static volatile float s_bodyTiltRateScaleMode2 = 0.2f;
    static volatile float s_bodyTiltRateScaleMode1 = 0.8f;
    static volatile float s_bodyTiltRateScaleRootMotion = 0.1f;
    UpdateTerrainTilt();
    float rate = 1.0f;
    if (movementController.state == 2) rate = s_bodyTiltRateScaleMode2;
    else if (movementController.state == 1) rate = s_bodyTiltRateScaleMode1;
    else if (movementController.state == 0 && IsRootMotionClipHeld()) rate = s_bodyTiltRateScaleRootMotion;
    float pitch, roll, yaw;
    Quaternion q;
    animBase->GetOrientation(&q);
    yaw = Quaternion::Yaw(&q);
    pitch = Quaternion::Pitch(&q);
    roll = Quaternion::Roll(q);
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
    animBase->SetOrientation(&o);
}