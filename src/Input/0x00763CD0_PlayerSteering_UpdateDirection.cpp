#include <math.h>
#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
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
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
    static bool NotEquals(const Vector3* a, const Vector3* b);
    static float ToAngle(const Vector3& v);
};

class Angle {
public:
    static float Wrap(float angle, float lo, float hi);
};

class Input {
public:
    static Input* Get();
    bool IsDown(const int& key);
    int IntValue(const int& key);
};

class CameraRig {
public:
    unsigned char unk0;
    float unk4;
    float GetYawDegrees();
};

class CCCreature;
class CClientExoApp {
public:
    CameraRig* GetCamera();
    CCCreature* GetControlledCreature();
};
extern CClientExoApp* g_clientExoApp;

class GameModeExplore {
public:
    static unsigned char s_steeringReset;
};
unsigned char GameModeExplore::s_steeringReset;

class MovementController {
public:
    int pad0[0xf0 / 4];
    int state;
};

class CCCreature {
public:
    virtual void vf000();
virtual void vf004();
virtual void vf008();
virtual void vf00C();
virtual void vf010();
virtual void vf014();
virtual void vf018();
virtual void vf01C();
virtual void vf020();
virtual void vf024();
virtual void vf028();
virtual void vf02C();
virtual void vf030();
virtual void vf034();
virtual void vf038();
virtual void vf03C();
virtual void vf040();
virtual void vf044();
virtual void vf048();
virtual void vf04C();
virtual void vf050();
virtual void vf054();
virtual void vf058();
virtual void vf05C();
virtual void vf060();
virtual void vf064();
virtual void vf068();
virtual void vf06C();
virtual void vf070();
virtual void vf074();
virtual void vf078();
virtual void vf07C();
virtual void vf080();
virtual void vf084();
virtual void vf088();
virtual void vf08C();
virtual void vf090();
virtual void vf094();
virtual void vf098();
virtual void vf09C();
virtual void vf0A0();
virtual void vf0A4();
virtual void vf0A8();
virtual void vf0AC();
virtual void vf0B0();
virtual void vf0B4();
virtual void vf0B8();
virtual void vf0BC();
virtual void vf0C0();
virtual void vf0C4();
virtual void vf0C8();
virtual void vf0CC();
virtual void vf0D0();
virtual void vf0D4();
virtual void vf0D8();
virtual void vf0DC();
virtual void vf0E0();
virtual void vf0E4();
virtual void vf0E8();
virtual void vf0EC();
virtual void vf0F0();
virtual void vf0F4();
virtual void vf0F8();
virtual void vf0FC();
virtual void vf100();
virtual void vf104();
virtual void vf108();
virtual void vf10C();
virtual void vf110();
virtual void vf114();
virtual void vf118();
virtual void vf11C();
virtual void vf120();
virtual void vf124();
virtual void vf128();
virtual void vf12C();
virtual void vf130();
virtual void vf134();
virtual void vf138();
virtual void vf13C();
virtual void vf140();
virtual void vf144();
virtual void vf148();
virtual void vf14C();
virtual void vf150();
virtual void vf154();
virtual void vf158();
virtual void vf15C();
virtual void vf160();
virtual void vf164();
virtual void vf168();
virtual void vf16C();
virtual void vf170();
virtual void vf174();
virtual void vf178();
virtual void vf17C();
virtual void vf180();
virtual void vf184();
virtual void vf188();
virtual void vf18C();
virtual void vf190();
virtual void vf194();
virtual void vf198();
virtual void vf19C();
virtual void vf1A0();
virtual void vf1A4();
virtual void vf1A8();
virtual void vf1AC();
virtual void vf1B0();
virtual void vf1B4();
virtual void vf1B8();
virtual void vf1BC();
virtual void vf1C0();
virtual void vf1C4();
virtual void vf1C8();
virtual void vf1CC();
    virtual int IsDead();
    char pad4[0x130 - 4];
    float unk130;
    float unk134;
    float unk138;
    char pad13C[0xa30 - 0x13C];
    MovementController movementController;
    void TurnToAngle(float angle);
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

    void ReadInput(float* v, unsigned char* b);
    float* ReadAnalogAxes(float* out);
    void LimitTurnRate(float* direction, float dt);
    void UpdateDirection(float dt);
};

// FUNCTION: 0x00763CD0
void PlayerSteering::UpdateDirection(float dt)
{
    static unsigned char s_skipRamp;
    CameraRig* cam = (CameraRig*)g_clientExoApp->GetCamera();
    Math::Vector4f tmp;
    Math::Vector4f vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    { unsigned char flag; ReadInput(&vec.x, &flag); }
    if (vec.x == 0.0f && vec.y == 0.0f && vec.z == 0.0f) {
        float* p = ReadAnalogAxes(&tmp.x);
        *(__m128*)&vec = *(__m128*)p;
        if ((vec.x != 0.0f || vec.y != 0.0f || vec.z != 0.0f) && s_skipRamp == 0 &&
            !(cam->unk4 >= 0.0f) && cam->unk0 == 0) {
            cam->unk4 = 0.5f;
        }
    } else {
        cam->unk0 = 0;
        cam->unk4 = -1.0f;
    }
    float mag = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
    mag = sqrtf(mag);
    if (mag > 1e-6f) {
        Math::Vector4f* n = (Math::Vector4f*)Vector3::Normalized((Vector3*)&tmp, (const Vector3*)&vec);
        *(__m128*)&vec = *(__m128*)n;
    }
    LimitTurnRate(&vec.x, dt);
    changed |= (reverse != 0) | Vector3::NotEquals((const Vector3*)&vec, (const Vector3*)&direction);
    changed |= (mag != magnitude);
    _mm_store_ps(&direction.x, *(__m128*)&vec);
    magnitude = mag;
    reverse = false;
    if (GameModeExplore::s_steeringReset != 0) {
        cameraTurning = 0;
        return;
    }
    bool bVar1 = Input::Get()->IsDown(0x0e) && !Input::Get()->IsDown(0x19);
    bool moving = Input::Get()->IntValue(0x0b) != 0;
    bool bVar2 = Input::Get()->IsDown(0x1a) || Input::Get()->IsDown(0x1b);
    if ((!bVar1 || !moving) && !bVar2) {
        if (cameraTurning == 0) {
            return;
        }
        cameraTurning = 0;
        CCCreature* creature = (CCCreature*)g_clientExoApp->GetControlledCreature();
        CameraRig* camera = (CameraRig*)g_clientExoApp->GetCamera();
        if (creature == 0) {
            return;
        }
        if (camera == 0) {
            return;
        }
        Vector3* pos = (Vector3*)&tmp;
        pos->x = creature->unk130;
        pos->y = creature->unk134;
        pos->z = creature->unk138;
        float yaw = camera->GetYawDegrees();
        float w = Angle::Wrap((float)((double)yaw - Vector3::ToAngle(*pos)), -180.0f, 180.0f);
        float a = fabsf(w);
        if (!(a > 90.0f)) {
            return;
        }
        if (creature->movementController.state == 0) {
            if (creature->IsDead() != 0) {
                return;
            }
            creature->TurnToAngle(yaw);
            return;
        }
    }
    cameraTurning = 1;
}


