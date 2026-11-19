// Candidate for 0x006C23F0 CameraRigBehaviour::CameraRigBehaviour.

struct Vector4f {
    float x, y, z, w;
};

struct Quaternion {
    float x, y, z, w;
};

class CameraRigBehaviour {
public:
    CameraRigBehaviour();
    int kind;
    int key;
    int pad08[2];
    Vector4f targetOrOffset;
    Vector4f startOrFocus;
    float farRadius;
    float yaw;
    float pitch;
    float unk3C;
    float closeRadius;
    float unk44;
    float closePitch;
    float unk4C;
    Vector4f focus;
    Quaternion targetOrientation;
    Quaternion startOrientation;
    float progress;
    float duration;
    float fromValue;
    float toValue;
    int easeOrObject;
    int unk94[3];
};

// FUNCTION: 0x006C23F0
CameraRigBehaviour::CameraRigBehaviour()
{
    targetOrOffset.x = 0.0f;
    targetOrOffset.y = 0.0f;
    targetOrOffset.z = 0.0f;
    startOrFocus.x = 0.0f;
    startOrFocus.y = 0.0f;
    startOrFocus.z = 0.0f;
    farRadius = 0.0f;
    yaw = 0.0f;
    pitch = 0.0f;
    closeRadius = 0.0f;
    unk44 = 0.0f;
    closePitch = 0.0f;
    focus.x = 0.0f;
    focus.y = 0.0f;
    focus.z = 0.0f;
    targetOrientation.x = 0.0f;
    targetOrientation.y = 0.0f;
    targetOrientation.z = 0.0f;
    targetOrientation.w = 1.0f;
    startOrientation.w = 1.0f;
    startOrientation.x = 0.0f;
    startOrientation.y = 0.0f;
    startOrientation.z = 0.0f;
}
