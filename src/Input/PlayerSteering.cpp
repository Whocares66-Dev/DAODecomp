#include "PlayerSteering.h"
typedef unsigned long DWORD;
class CCParty;
class CCMovement;
class CCModule;
class CCArea;
class Vector3
{
  public:
    float x, y, z;
    static float ToAngle(const Vector3 &);
    static float *FromAngle(float *, float);
    static Vector3 *Normalized(Vector3 *__restrict, const Vector3 *);
    static bool NotEquals(const Vector3 *, const Vector3 *);
};
namespace Angle
{
float Wrap(float, float, float);
}
class Input
{
  public:
    static Input *Get();
    bool IsDown(int *);
    bool IsDown(const int &);
    float FloatValue(int *);
    int IntValue(const int &);
};
class CameraRig
{
  public:
    unsigned char unk0;
    float unk4;
    float GetYawDegrees();
};
class CClientExoApp
{
  public:
    char pad0[0x100];
    unsigned char worldClocksStopped;
    CameraRig *GetCamera();
    CCCreature *GetControlledCreature();
    CCModule *GetModule();
};
extern CClientExoApp *g_clientExoApp;
class GameModeExplore
{
  public:
    static unsigned char s_steeringReset;
};
unsigned char GameModeExplore::s_steeringReset;
class MovementController
{
  public:
    int pad0[0xf0 / 4];
    int state;
    void SetState(int);
};
class CCCreature
{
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

    unsigned char driven;
    void TurnToAngle(float angle);
    void SteerDrive(float, float, float, unsigned int);
    CCParty *GetParty();
    CCMovement *Movement();
};

class CCParty
{
  public:
    char pad0[0x4a8];
    unsigned char runWalk;
    void MoveGroupTo(float *, bool);
};
class CCArea
{
};
class CCModule
{
  public:
    CCArea *CurrentArea();
};
struct CCMovement
{
    int pad0[0xc];
    Math::Vector4f vec;
};
extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk, not dllimport
__forceinline bool KeyDown(const int &key)
{
    return Input::Get()->IsDown((int *)&key);
}
__declspec(align(16)) struct AlignedVec4
{
    float x, y, z, w;
};
struct __declspec(align(16)) V4
{
    float x, y, z, w;
};
__declspec(align(16)) struct Vec4a
{
    float x, y, z, w;
};
// From src/Input/0x00763650_PlayerSteering_PlayerSteering.cpp
// FUNCTION: 0x00763650
PlayerSteering::PlayerSteering(void *c)
    : creature((CCCreature *)c), direction(0.0f, 0.0f, 0.0f), magnitude(0.0f), reverse(0), changed(0), unk28(0.0f),
      unk3C(0), cameraYaw(0.0f), unk3D(1), heading(0.0f), cameraTurning(0), facing(0.0f),
      lastMovePoint(0.0f, 0.0f, 0.0f), lastMoveTick(0)
{
}

// From src/Input/0x007636A0_PlayerSteering_ApplySteering.cpp
// FUNCTION: 0x007636A0
void PlayerSteering::ApplySteering()
{
    bool down;
    {
        int key = 0x19;
        down = Input::Get()->IsDown(&key);
    }
    if (!down)
    {
        float local;
        CameraRig *cam = (CameraRig *)g_clientExoApp->GetCamera();
        local = Angle::Wrap(cam->GetYawDegrees(), 0.0f, 360.0f);
        if (local != cameraYaw)
        {
            cameraYaw = local;
            changed = 1;
        }
    }
    float local = Angle::Wrap(Vector3::ToAngle(*(const Vector3 *)&direction) + cameraYaw, 0.0f, 360.0f);
    if (local != heading)
    {
        heading = local;
        changed = 1;
    }
    float face = local;
    if (reverse)
    {
        face = Angle::Wrap(local + 180.0, 0.0f, 360.0f);
    }
    if (face != facing)
    {
        facing = face;
        changed = 1;
    }
    if (changed != 0 || creature->driven == 0)
    {
        unsigned int flag;
        if (!(magnitude > 0.949999988079071) || reverse != 0)
        {
            flag = 0;
        }
        else
        {
            flag = 1;
        }
        creature->SteerDrive(heading, facing, cameraYaw, flag);
    }
}

// From src/Input/0x00763810_PlayerSteering_StopMoving.cpp
// FUNCTION: 0x00763810
void PlayerSteering::StopMoving()
{
    MovementController *mc = &creature->movementController;
    int s = mc->state;
    if (s != 0 && s != 3)
    {
        mc->SetState(3);
    }
}

// From src/Input/0x00763830_PlayerSteering_Reset.cpp
// FUNCTION: 0x00763830
void PlayerSteering::Reset()
{
    unk3C = 0;
    if (creature->driven == true)
    {
        StopMoving();
        return;
    }
}

// From src/Input/0x00763850_PlayerSteering_LimitTurnRate.cpp
// FUNCTION: 0x00763850
void PlayerSteering::LimitTurnRate(float *direction, float dt)
{
    static float s_maxTurnDegreesPerSecond = 360.0f;
    static float s_snapAngleDegrees = 100.0f;
    if (!(s_maxTurnDegreesPerSecond > 0.0f))
    {
        return;
    }
    float d2 = direction[1] * direction[1] + direction[0] * direction[0] + direction[2] * direction[2];
    if (!(d2 > 0.0f))
    {
        return;
    }
    Math::Vector4f *v = &this->direction;
    float mm = v->y * v->y + v->x * v->x + v->z * v->z;
    if (!(mm > 0.0f))
    {
        return;
    }
    float dot = v->y * direction[1] + v->x * direction[0] + direction[2] * v->z;
    double dd = dot;
    float ang = s_snapAngleDegrees * 0.017453279346227646;
    float cosv = (float)cos(ang);
    if (!((float)dd > cosv))
    {
        return;
    }
    if (!(dot < 1.0f))
    {
        return;
    }
    float a1 = Vector3::ToAngle(*(const Vector3 *)v);
    float a2 = Vector3::ToAngle(*(const Vector3 *)direction);
    float w = Angle::Wrap(a2 - a1, -180.0f, 180.0f);
    float angle;
    if (w > 0.0f)
    {
        angle = ((s_maxTurnDegreesPerSecond * dt + a1) < (w + a1)) ? (s_maxTurnDegreesPerSecond * dt + a1) : (w + a1);
    }
    else
    {
        angle = ((a1 - s_maxTurnDegreesPerSecond * dt) > (a1 + w)) ? (a1 - s_maxTurnDegreesPerSecond * dt) : (a1 + w);
    }
    AlignedVec4 tmp;
    float *result = Vector3::FromAngle((float *)&tmp, angle);
    *(__m128 *)direction = *(__m128 *)result;
}

// From src/Input/0x00763A00_PlayerSteering_ReadInput.cpp
// FUNCTION: 0x00763A00
void PlayerSteering::ReadInput(float *out, int unused)
{
    void *c = g_clientExoApp->GetControlledCreature();
    if (c != 0)
    {
        EffectsHolder *h = (EffectsHolder *)((char *)c + 0x70);
        if ((h->GetEffectsFlags() & 0x81) != 0)
        {
            return;
        }
    }
    if (creature->GetParty() == 0)
    {
        return;
    }
    unsigned char walk = creature->GetParty()->runWalk;

    bool bVar3 = KeyDown(2) || KeyDown(6);
    bool bVar4 = KeyDown(3);
    bool bVar5 = KeyDown(5) || (KeyDown(0x1b) && KeyDown(0xe));
    bool bVar6 = KeyDown(4) || (KeyDown(0x1a) && KeyDown(0xe));

    float local_10 = bVar3 ? (walk ? 1.0f : 0.5f) : 0.0f;
    float local_c = bVar4 ? (walk ? 1.0f : 0.5f) : 0.0f;
    float local_4 = bVar6 ? (walk ? 1.0f : 0.5f) : 0.0f;
    float fVar2 = bVar5 ? (walk ? 1.0f : 0.5f) : 0.0f;
    out[1] = local_10 - local_c;
    out[0] = fVar2 - local_4;
}

// From src/Input/0x00763C10_PlayerSteering_ReadAnalogAxes.cpp
// FUNCTION: 0x00763C10
float *PlayerSteering::ReadAnalogAxes(float *out)
{
    V4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    out[0] = v.x;
    out[1] = v.y;
    out[2] = v.z;
    int key = 0x39;
    if (!Input::Get()->IsDown(&key))
    {
        key = 0;
        out[0] = Input::Get()->FloatValue(&key);
        key = 1;
        out[1] = Input::Get()->FloatValue(&key);
    }
    return out;
}

// From src/Input/0x00763C90_PlayerSteering_StopIfNoInput.cpp
// FUNCTION: 0x00763C90
void PlayerSteering::StopIfNoInput()
{
    if (creature->driven == true && direction.x == 0.0f && direction.y == 0.0f && direction.z == 0.0f)
    {
        StopMoving();
        return;
    }
}

// From src/Input/0x00763CD0_PlayerSteering_UpdateDirection.cpp
// FUNCTION: 0x00763CD0
void PlayerSteering::UpdateDirection(float dt)
{
    static unsigned char s_skipRamp;
    CameraRig *cam = (CameraRig *)g_clientExoApp->GetCamera();
    V4 tmp;
    V4 vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    {
        unsigned char flag;
        ReadInput(&vec.x, &flag);
    }
    if (vec.x == 0.0f && vec.y == 0.0f && vec.z == 0.0f)
    {
        float *p = ReadAnalogAxes(&tmp.x);
        *(__m128 *)&vec = *(__m128 *)p;
        if ((vec.x != 0.0f || vec.y != 0.0f || vec.z != 0.0f) && s_skipRamp == 0 && !(cam->unk4 >= 0.0f) &&
            cam->unk0 == 0)
        {
            cam->unk4 = 0.5f;
        }
    }
    else
    {
        cam->unk0 = 0;
        cam->unk4 = -1.0f;
    }
    float mag = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
    mag = sqrtf(mag);
    if (mag > 1e-6f)
    {
        Math::Vector4f *n = (Math::Vector4f *)Vector3::Normalized((Vector3 *)&tmp, (const Vector3 *)&vec);
        *(__m128 *)&vec = *(__m128 *)n;
    }
    LimitTurnRate(&vec.x, dt);
    changed |= (reverse != 0) | Vector3::NotEquals((const Vector3 *)&vec, (const Vector3 *)&direction);
    changed |= (mag != magnitude);
    _mm_store_ps(&direction.x, *(__m128 *)&vec);
    magnitude = mag;
    reverse = false;
    if (GameModeExplore::s_steeringReset != 0)
    {
        cameraTurning = 0;
        return;
    }
    bool bVar1 = Input::Get()->IsDown(0x0e) && !Input::Get()->IsDown(0x19);
    bool moving = Input::Get()->IntValue(0x0b) != 0;
    bool bVar2 = Input::Get()->IsDown(0x1a) || Input::Get()->IsDown(0x1b);
    if ((!bVar1 || !moving) && !bVar2)
    {
        if (cameraTurning == 0)
        {
            return;
        }
        cameraTurning = 0;
        CCCreature *creature = (CCCreature *)g_clientExoApp->GetControlledCreature();
        CameraRig *camera = (CameraRig *)g_clientExoApp->GetCamera();
        if (creature == 0)
        {
            return;
        }
        if (camera == 0)
        {
            return;
        }
        Vector3 *pos = (Vector3 *)&tmp;
        pos->x = creature->unk130;
        pos->y = creature->unk134;
        pos->z = creature->unk138;
        float yaw = camera->GetYawDegrees();
        float w = Angle::Wrap((float)((double)yaw - Vector3::ToAngle(*pos)), -180.0f, 180.0f);
        float a = fabsf(w);
        if (!(a > 90.0f))
        {
            return;
        }
        if (creature->movementController.state == 0)
        {
            if (creature->IsDead() != 0)
            {
                return;
            }
            creature->TurnToAngle(yaw);
            return;
        }
    }
    cameraTurning = 1;
}

// From src/Input/0x00764020_PlayerSteering_MoveToPoint.cpp
// FUNCTION: 0x00764020
bool PlayerSteering::MoveToPoint(Math::Vector4f *position, int unused)
{
    Vec4a v;
    _mm_store_ps((float *)&v, _mm_sub_ps(*(__m128 *)&lastMovePoint, *(__m128 *)position));
    DWORD now = GetTickCount();
    float zero = 0.0f;
    float d2 = v.x * v.x + v.y * v.y + zero * zero;
    if (now - lastMoveTick >= 1000 || !(d2 < 0.01f))
    {
        CCModule *m = g_clientExoApp->GetModule();
        if (m->CurrentArea() != 0)
        {
            m = g_clientExoApp->GetModule();
            m->CurrentArea();
        }
        CCMovement *mv = creature->Movement();
        Math::Vector4f *mp = &mv->vec;
        v.x = mp->x;
        v.y = mp->y;
        mp = (Math::Vector4f *)((char *)mp + 0);
        v.z = mp->z;
        _mm_store_ps((float *)&v, _mm_sub_ps(*(__m128 *)position, *(__m128 *)&v));
        float len = v.x * v.x + v.y * v.y + v.z * v.z;
        len = (float)sqrt((double)len);
        if (0.10000000149011612 <= len)
        {
            if (creature->GetParty() != 0)
            {
                creature->GetParty()->MoveGroupTo((float *)position, true);
            }
        }
        lastMoveTick = now;
        *(__m128 *)&lastMovePoint = *(__m128 *)position;
    }
    return true;
}

// From src/Input/0x00764150_PlayerSteering_Update.cpp
// FUNCTION: 0x00764150
void PlayerSteering::Update(float dt)
{
    if (!creature->IsDead())
    {
        UpdateDirection(dt);
        if (direction.x != 0.0f || direction.y != 0.0f || direction.z != 0.0f)
        {
            ApplySteering();
            changed = 0;
            _ReadWriteBarrier();
            return;
        }
        if (!g_clientExoApp->worldClocksStopped && creature->driven)
        {
            StopMoving();
            changed = 0;
            return;
        }
    }
    changed = 0;
}
