// Candidate for 0x007636A0 PlayerSteering::ApplySteering. Check: python tools/daocheck.py <this file>

class CCCreature;
class CameraRig;
class Input;
class CClientExoApp;
class Vector3;

namespace Math {
struct Vector4f {
    float x;
    float y;
    float z;
    float w;
    Vector4f() { x = 0.0f; y = 0.0f; z = 0.0f; }
};
}

class Vector3 {
public:
    float x;
    float y;
    float z;
    static float ToAngle(const Vector3& v);
};

class Angle {
public:
    static float Wrap(float angle, float lo, float hi);
};

class Input {
public:
    static Input* Get();
    bool IsDown(int* key);
};

class CameraRig {
public:
    float GetYawDegrees();
};

class CClientExoApp {
public:
    void* GetCamera();
};

extern CClientExoApp* g_clientExoApp;

class CCCreature {
public:
    int pad0[0xb24 / 4];
    unsigned char driven;
    void SteerDrive(float heading, float a, float b, unsigned int flag);
};

class PlayerSteering {
public:
    CCCreature* creature;
    int pad4[(0x10 - 4) / 4];
    Math::Vector4f direction;
    float magnitude;
    unsigned char reverse;
    unsigned char changed;
    unsigned char pad26[2];
    float unk28;
    int pad2C;
    float cameraYaw;
    float heading;
    float facing;
    unsigned char unk3C;
    unsigned char unk3D;
    unsigned char cameraTurning;
    unsigned char pad3F;
    Math::Vector4f lastMovePoint;
    unsigned int lastMoveTick;

    PlayerSteering(void* c);
    void ApplySteering();
};

// FUNCTION: 0x007636A0
void PlayerSteering::ApplySteering()
{
    bool down;
    { int key = 0x19; down = Input::Get()->IsDown(&key); }
    if (!down) {
        float local;
        CameraRig* cam = (CameraRig*)g_clientExoApp->GetCamera();
        local = Angle::Wrap(cam->GetYawDegrees(), 0.0f, 360.0f);
        if (local != cameraYaw) {
            cameraYaw = local;
            changed = 1;
        }
    }
    float local = Angle::Wrap(Vector3::ToAngle(*(const Vector3*)&direction) + cameraYaw, 0.0f, 360.0f);
    if (local != heading) {
        heading = local;
        changed = 1;
    }
    float face = local;
    if (reverse) {
        face = Angle::Wrap(local + 180.0, 0.0f, 360.0f);
    }
    if (face != facing) {
        facing = face;
        changed = 1;
    }
    if (changed != 0 || creature->driven == 0) {
        unsigned int flag;
        if (!(magnitude > 0.949999988079071) || reverse != 0) {
            flag = 0;
        } else {
            flag = 1;
        }
        creature->SteerDrive(heading, facing, cameraYaw, flag);
    }
}




