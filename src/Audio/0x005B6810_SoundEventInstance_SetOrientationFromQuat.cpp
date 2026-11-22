// Candidate for 0x005B6810 SoundEventInstance::SetOrientationFromQuat.

// The two verified headers have distinct definitions of this support type.
#define Vector4f CContentVector4f
#include "EclipsePrivate/CContent.h"
#undef Vector4f
#include "Quaternion.h"

class SoundEventInstance {
public:
    char pad0[0x70];
    EclipsePrivate::CContent* content;
    void SetOrientationFromQuat(const float* quat_xyzw);
};

// FUNCTION: 0x005B6810
void SoundEventInstance::SetOrientationFromQuat(const float* quat_xyzw)
{
    if (content)
    {
        __declspec(align(16)) float out[4];
        __declspec(align(16)) float v[4];
        v[0] = 0.0f;
        v[1] = 1.0f;
        v[2] = 0.0f;
        Quaternion::RotateVector(reinterpret_cast<Vector3*>(out),
            reinterpret_cast<const Quaternion*>(quat_xyzw),
            reinterpret_cast<const Vector3*>(v));
        content->Set3DOrientation(out);
    }
}
