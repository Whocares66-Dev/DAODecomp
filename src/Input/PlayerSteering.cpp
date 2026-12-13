#include "PCH/GamePCH.h"
#include "PlayerSteering.h"
#include "MapWithDescriptor.h"
#include "Angle.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "CameraRig.h"
#include "GameModeExplore.h"
#include "Input.h"
#include "MovementPath.h"

extern "C" unsigned long __stdcall GetTickCount(); // called through the import thunk, not dllimport
inline bool KeyDown(const int &key)
{
    return Input::Get()->IsDown(&key);
}
inline int KeyIntValue(const int &key)
{
    return Input::Get()->IntValue(&key);
}
// From src/Input/0x00763650_PlayerSteering_PlayerSteering.cpp
// FUNCTION: 0x00763650
PlayerSteering::PlayerSteering(CCCreature *c)
    : creature(c), direction(0.0f, 0.0f, 0.0f), magnitude(0.0f), reverse(0), changed(0), unk28(0.0f), unk3C(0),
      cameraYaw(0.0f), unk3D(1), heading(0.0f), cameraTurning(0), facing(0.0f), lastMovePoint(0.0f, 0.0f, 0.0f),
      lastMoveTick(0)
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
        CameraRig *cam = g_clientExoApp->GetCamera();
        local = Angle::Wrap(cam->GetYawDegrees(), 0.0f, 360.0f);
        if (local != cameraYaw)
        {
            cameraYaw = local;
            changed = 1;
        }
    }
    float local = Angle::Wrap(Vector3::ToAngle(direction) + cameraYaw, 0.0f, 360.0f);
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
    if (changed != 0 || creature->movementController.driven == 0)
    {
        creature->SteerDrive(heading, facing, cameraYaw, (magnitude > 0.949999988079071 && reverse == 0) ? 1 : 0);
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
    if (creature->movementController.driven == true)
    {
        StopMoving();
        return;
    }
}

// From src/Input/0x00763850_PlayerSteering_LimitTurnRate.cpp
// FUNCTION: 0x00763850
void PlayerSteering::LimitTurnRate(Math::Vector4f *direction, float dt)
{
    static float s_maxTurnDegreesPerSecond = 360.0f;
    static float s_snapAngleDegrees = 100.0f;
    if (!(s_maxTurnDegreesPerSecond > 0.0f))
    {
        return;
    }
    float d2 = direction->y * direction->y + direction->x * direction->x + direction->z * direction->z;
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
    float dot = v->y * direction->y + v->x * direction->x + direction->z * v->z;
    const float snapRadians = s_snapAngleDegrees * 0.017453279346227646;
    const float snapCosine = cosf(snapRadians);
    if (!(dot > snapCosine))
    {
        return;
    }
    if (!(dot < 1.0f))
    {
        return;
    }
    float a1 = Vector3::ToAngle(*v);
    float a2 = Vector3::ToAngle(*direction);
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
    Math::Vector4f tmp;
    direction->v = Vector3::FromAngle(&tmp, angle)->v;
}

// From src/Input/0x00763A00_PlayerSteering_ReadInput.cpp
// FUNCTION: 0x00763A00
void PlayerSteering::ReadInput(Math::Vector4f *out, unsigned char *unused)
{
    CCCreature *c = g_clientExoApp->GetControlledCreature();
    if (c != 0)
    {
        if ((c->GetEffectsFlags() & 0x81) != 0)
        {
            return;
        }
    }
    if (creature->GetParty() == 0)
    {
        return;
    }
    unsigned char walk = creature->GetParty()->runWalk;

    bool positiveY = KeyDown(2) || KeyDown(6);
    bool negativeY = KeyDown(3);
    bool positiveX = KeyDown(5) || (KeyDown(0x1b) && KeyDown(0xe));
    bool negativeX = KeyDown(4) || (KeyDown(0x1a) && KeyDown(0xe));

    float positiveYAmount = positiveY ? (walk ? 1.0f : 0.5f) : 0.0f;
    float negativeYAmount = negativeY ? (walk ? 1.0f : 0.5f) : 0.0f;
    float negativeXAmount = negativeX ? (walk ? 1.0f : 0.5f) : 0.0f;
    float positiveXAmount = positiveX ? (walk ? 1.0f : 0.5f) : 0.0f;
    out->y = positiveYAmount - negativeYAmount;
    out->x = positiveXAmount - negativeXAmount;
}

// From src/Input/0x00763C10_PlayerSteering_ReadAnalogAxes.cpp
// FUNCTION: 0x00763C10
Math::Vector4f *PlayerSteering::ReadAnalogAxes(Math::Vector4f *out)
{
    Math::Vector4f v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    out->x = v.x;
    out->y = v.y;
    out->z = v.z;
    int key = 0x39;
    if (!Input::Get()->IsDown(&key))
    {
        key = 0;
        out->x = Input::Get()->FloatValue(&key);
        key = 1;
        out->y = Input::Get()->FloatValue(&key);
    }
    return out;
}

// From src/Input/0x00763C90_PlayerSteering_StopIfNoInput.cpp
// FUNCTION: 0x00763C90
void PlayerSteering::StopIfNoInput()
{
    if (creature->movementController.driven == true && direction.x == 0.0f && direction.y == 0.0f &&
        direction.z == 0.0f)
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
    CameraRig *cam = g_clientExoApp->GetCamera();
    Math::Vector4f vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    {
        unsigned char flag;
        ReadInput(&vec, &flag);
    }
    if (vec.x == 0.0f && vec.y == 0.0f && vec.z == 0.0f)
    {
        Math::Vector4f axes;
        vec.v = ReadAnalogAxes(&axes)->v;
        if ((vec.x != 0.0f || vec.y != 0.0f || vec.z != 0.0f) && s_skipRamp == 0 && !(cam->trailCountdown >= 0.0f) &&
            cam->trailing == 0)
        {
            cam->trailCountdown = 0.5f;
        }
    }
    else
    {
        cam->trailing = 0;
        cam->trailCountdown = -1.0f;
    }
    float mag = vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
    mag = sqrtf(mag);
    if (mag > Math::EPSILON)
    {
        Math::Vector4f normalized;
        vec.v = Vector3::Normalized(&normalized, &vec)->v;
    }
    LimitTurnRate(&vec, dt);
    changed |= (reverse != 0) | Vector3::NotEquals(&vec, &direction);
    changed |= (mag != magnitude);
    _mm_store_ps(&direction.x, vec.v);
    magnitude = mag;
    reverse = false;
    if (GameModeExplore::s_steeringReset != 0)
    {
        cameraTurning = 0;
        return;
    }
    const bool steeringModifier = KeyDown(0x0e) && !KeyDown(0x19);
    bool moving = KeyIntValue(0x0b) != 0;
    const bool turnKeyDown = KeyDown(0x1a) || KeyDown(0x1b);
    if ((!steeringModifier || !moving) && !turnKeyDown)
    {
        if (cameraTurning == 0)
        {
            return;
        }
        cameraTurning = 0;
        CCCreature *creature = g_clientExoApp->GetControlledCreature();
        CameraRig *camera = g_clientExoApp->GetCamera();
        if (creature == 0)
        {
            return;
        }
        if (camera == 0)
        {
            return;
        }
        Math::Vector4f facing;
        facing.x = creature->orientation.x;
        facing.y = creature->orientation.y;
        facing.z = creature->orientation.z;
        const float yaw = camera->GetYawDegrees();
        const float relativeYaw = Angle::Wrap(yaw - Vector3::ToAngle(facing), -180.0f, 180.0f);
        const float turnDegrees = fabsf(relativeYaw);
        if (!(turnDegrees > 90.0f))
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
    Math::Vector4f v;
    _mm_store_ps(&v.x, _mm_sub_ps(lastMovePoint.v, position->v));
    const unsigned long now = GetTickCount();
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
        MovementPath *mv = creature->Movement();
        Math::Vector4f *mp = &mv->goal.position;
        v.x = mp->x;
        v.y = mp->y;
        v.z = mp->z;
        _mm_store_ps(&v.x, _mm_sub_ps(position->v, v.v));
        const float distanceSquared = v.x * v.x + v.y * v.y + v.z * v.z;
        const float distance = sqrtf(distanceSquared);
        if (0.1f <= distance)
        {
            if (creature->GetParty() != 0)
            {
                creature->GetParty()->MoveGroupTo(position, true);
            }
        }
        lastMoveTick = now;
        lastMovePoint.v = position->v;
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
        if (!g_clientExoApp->worldClocksStopped && creature->movementController.driven)
        {
            StopMoving();
            changed = 0;
            return;
        }
    }
    changed = 0;
}

// Folded with Stub::NoOp (0x005BDCF0) â€” referenced by CCCreatureLifecycle.cpp.
PlayerSteering::~PlayerSteering()
{
}

MapWithDescriptor DAT_00c371bc((LocString()));
MapWithDescriptor DAT_00c371f4((LocString()));
MapWithDescriptor DAT_00c3722c((LocString()));
MapWithDescriptor DAT_00c37264((LocString()));

// FUNCTION: 0x00AD2560 `dynamic initializer for 'DAT_00c371bc''
// FUNCTION: 0x00AD2590 `dynamic initializer for 'DAT_00c371f4''
// FUNCTION: 0x00AD25C0 `dynamic initializer for 'DAT_00c3722c''
// FUNCTION: 0x00AD25F0 `dynamic initializer for 'DAT_00c37264''
// FUNCTION: 0x00AD7B00 `dynamic atexit destructor for 'DAT_00c371bc''
// FUNCTION: 0x00AD7B10 `dynamic atexit destructor for 'DAT_00c371f4''
// FUNCTION: 0x00AD7B20 `dynamic atexit destructor for 'DAT_00c3722c''
// FUNCTION: 0x00AD7B30 `dynamic atexit destructor for 'DAT_00c37264''
