// Candidate for 0x005B64C0 SoundManager::SetListenerOrientationFromQuat.

#include "Quaternion.h"  // verified class header (tools/adopt.py)
class SoundManager {
public:
    char pad0[0x2C];
    float conversationDistanceScale;

    void SetListenerOrientation(void* forward, void* up);
    void SetListenerOrientationFromQuat(float* quat);
};

struct __declspec(align(16)) Work {
    float v[3];
    float gap0;
    float fwd[3];
    float gap[1];
    float up[3];
};

// FUNCTION: 0x005B64C0
void SoundManager::SetListenerOrientationFromQuat(float* quat)
{
    Work w;

    w.v[0] = 0.0f;
    w.v[1] = 1.0f;
    w.v[2] = 0.0f;
    Quaternion::RotateVector(reinterpret_cast<Vector3*>(w.up), reinterpret_cast<const Quaternion*>(quat), reinterpret_cast<const Vector3*>(w.v));

    w.v[0] = 0.0f;
    w.v[1] = 0.0f;
    w.v[2] = -1.0f;
    Quaternion::RotateVector(reinterpret_cast<Vector3*>(w.fwd), reinterpret_cast<const Quaternion*>(quat), reinterpret_cast<const Vector3*>(w.v));

    SetListenerOrientation(w.up, w.fwd);
}
