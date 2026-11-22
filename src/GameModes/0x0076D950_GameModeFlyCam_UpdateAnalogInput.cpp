// Candidate for 0x0076D950 GameModeFlyCam::UpdateAnalogInput.
#include "Quaternion.h"

class Input {
public:
    static Input* Get();
    float FloatValue(const int* key);
};

class CameraRig {
public:
    char pad0[0x70];
    AxisVector3 finalPosition;
    char pad1[0x90 - 0x70 - sizeof(AxisVector3)];
    Quaternion orientation;
    void SetOrientation(const Quaternion* q, float f, int i);
    void SetPosition(const Math::Vector4f* p, float f, int i);
};

struct GameModeData {
    CameraRig* cameraRig;
};

class GameModeFlyCam {
public:
    char pad0[0x58];
    GameModeData GameMode_data;
    bool UpdateAnalogInput(float dt);
};

__forceinline void* operator new(unsigned int, Quaternion* p) { return p; }

__forceinline float GetAxis(int key) { return Input::Get()->FloatValue(&key); }

// FUNCTION: 0x0076D950
bool GameModeFlyCam::UpdateAnalogInput(float dt)
{
    static unsigned s_guard;
    static float s_yawAxis[3];
    static float s_pitchAxis[3];
    static float s_moveSpeed = 6.0f;
    static float s_turnRate = 1.5f;

    if ((s_guard & 1) == 0) {
        s_guard = s_guard | 1;
        s_yawAxis[0] = 0;
        s_yawAxis[1] = 0;
        s_yawAxis[2] = 1;
    }
    if ((s_guard & 2) == 0) {
        s_pitchAxis[0] = 1;
        s_guard = s_guard | 2;
        s_pitchAxis[1] = 0;
        s_pitchAxis[2] = 0;
    }

    struct MotionState {
        float yaw, pitch;
        Quaternion orientation;
        Vec4 position;
        Vec4 direction;
        Quaternion orientationCopy;
        Quaternion axis;
    } motion;
    AxisVector3 rotated;
    *(int*)&motion.yaw = 0x27;
    motion.yaw = Input::Get()->FloatValue((int*)&motion.yaw);
    *(int*)&motion.pitch = 0x28;
    motion.pitch = Input::Get()->FloatValue((int*)&motion.pitch);

    Quaternion* source = &GameMode_data.cameraRig->orientation;
    motion.orientationCopy.x = source->x; motion.orientationCopy.y = source->y; motion.orientationCopy.z = source->z; motion.orientationCopy.w = source->w;
    motion.orientation.x = motion.orientationCopy.x;
    motion.orientation.y = motion.orientationCopy.y;
    motion.orientation.z = motion.orientationCopy.z;
    motion.orientation.w = motion.orientationCopy.w;
    if (motion.yaw != 0.0f) {
        float angle = -motion.yaw * s_turnRate * dt;
        motion.axis.FromAxisAngle(s_yawAxis, angle);
        motion.orientation = *new ((Quaternion*)&motion.position) Quaternion(Quaternion::Multiply(motion.axis, motion.orientation));
    }
    if (motion.pitch != 0.0f) {
        float angle = motion.pitch * s_turnRate * dt;
        motion.axis.FromAxisAngle(s_pitchAxis, angle);
        motion.orientation = *new ((Quaternion*)&motion.position) Quaternion(Quaternion::Multiply(motion.orientation, motion.axis));
    }
    if (motion.yaw != 0.0f || motion.pitch != 0.0f) {
        motion.orientationCopy.x = motion.orientation.x; motion.orientationCopy.y = motion.orientation.y; motion.orientationCopy.z = motion.orientation.z; motion.orientationCopy.w = motion.orientation.w;
        GameMode_data.cameraRig->SetOrientation(&motion.orientationCopy, 0.0f, 0);
    }

    motion.yaw = GetAxis(0x29);
    float fwd = GetAxis(0x2a);

    motion.direction.x = 0.0f;
    motion.direction.y = 0.0f;
    motion.direction.z = 0.0f;

    __m128 accumulated;
    if (motion.yaw != 0.0f) {
        motion.position.x = motion.yaw; motion.position.y = 0; motion.position.z = 0;
        accumulated = _mm_add_ps(*(__m128*)&motion.direction, *(__m128*)&motion.position);
        *(__m128*)&motion.direction = accumulated;
    } else {
        accumulated = *(__m128*)&motion.direction;
    }
    if (fwd != 0.0f) {
        motion.position.x = 0; motion.position.y = fwd; motion.position.z = 0;
        *(__m128*)&motion.direction = _mm_add_ps(*(__m128*)&motion.position, accumulated);
    }
    float len = sqrtf(motion.direction.x * motion.direction.x + motion.direction.y * motion.direction.y + motion.direction.z * motion.direction.z);
    if (len > 0.0f) {
    AxisVector3* originalPos = &GameMode_data.cameraRig->finalPosition;
    motion.position.x = originalPos->x; motion.position.y = originalPos->y; motion.position.z = originalPos->z;
    if (len > 1.0f) {
        *(__m128*)&motion.direction = *(__m128*)Vector3::Normalized((Vector3*)&motion.axis, (Vector3*)&motion.direction);
    }
    accumulated = *(__m128*)Quaternion::RotateVector((Vector3*)&rotated, &motion.orientation, (Vector3*)&motion.direction);
    float speed = s_moveSpeed * dt;

    motion.axis.x = speed; motion.axis.y = speed; motion.axis.z = speed;
    accumulated = _mm_mul_ps(*(__m128*)&motion.axis, accumulated);
    *(__m128*)&motion.direction = accumulated;
    *(__m128*)&motion.position = _mm_add_ps(*(__m128*)&motion.position, accumulated);
    GameMode_data.cameraRig->SetPosition((Math::Vector4f*)&motion.position, 0.0f, 0);
    }
    return true;
}

