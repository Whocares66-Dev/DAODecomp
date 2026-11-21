#include <math.h>
#include <xmmintrin.h>

struct Vector3 {
    float x;
    float y;
    float z;
    static float ToAngle(const Vector3& v);
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

__declspec(align(16)) struct Vector4f {
    float x;
    float y;
    float z;
    float w;
};

struct Quaternion {
    float x;
    float y;
    float z;
    float w;
    static Quaternion* FromYawPitchRoll(Quaternion* out, float yaw, float pitch, float roll);
    static Vector3* RotateVector(Vector3* out, const Quaternion& q, const Vector3* v);
};

struct Angle {
    static float Wrap(float angle, float lo, float hi);
};

class MovementController {
public:
    char pad0[0x90];
    Vector4f desiredFacing;
    char pad1[0xf0 - 0xa0];
    int state;
    char pad2[0xf8 - 0xf4];
    bool hasMoveTarget;
    void* DirectionToTarget(void* out, void* input);
    void TurnTowardMovement(void* param_1);
};

// FUNCTION: 0x00A63B20
void MovementController::TurnTowardMovement(void* param_1)
{
    Vector4f desiredDirection;
    Vector4f rotatedDirection;
    desiredDirection.x = desiredFacing.x;
    desiredDirection.y = desiredFacing.y;
    desiredDirection.z = desiredFacing.z;
    if (hasMoveTarget) {
        *(__m128*)&desiredDirection = *(__m128*)DirectionToTarget(&rotatedDirection, param_1);
    }
    if ((desiredDirection.x == 0.0f && desiredDirection.y == 0.0f && desiredDirection.z == 0.0f) || state == 0) {
        return;
    }
    Vector4f* v = (Vector4f*)((char*)param_1 + 0x10);
    float a = Vector3::ToAngle(*(Vector3*)v);
    float b = Vector3::ToAngle(*(Vector3*)&desiredDirection);
    float d = Angle::Wrap(b - a, -180.0f, 180.0f);
    float absoluteDelta = fabsf(d);
    float magnitude = absoluteDelta;
    if (magnitude > 1e-06f) {
        float elapsedSeconds = (float)*(int*)((char*)param_1 + 0x30) * 0.001f;
        float turnSeconds = (float)(0.4f - (magnitude / 180.0) * 0.2800000086426735);
        double t;
        if (d > 0.0f) {
            t = (elapsedSeconds / turnSeconds) * 180.0;
            if (d < t) t = d;
        } else {
            t = (-elapsedSeconds / turnSeconds) * 180.0;
            if (d > t) t = d;
        }
        volatile float yaw = (float)t;
        // The quaternion and normalized direction share the temporary buffer.
        union { Quaternion rotation; Vector4f normalized; } scratch;
        Quaternion::RotateVector((Vector3*)&rotatedDirection, *Quaternion::FromYawPitchRoll(&scratch.rotation, yaw, 0.0f, 0.0f), (Vector3*)v);
        *(__m128*)v = *(__m128*)Vector3::Normalized((Vector3*)&scratch.normalized, (Vector3*)&rotatedDirection);
    }
}
