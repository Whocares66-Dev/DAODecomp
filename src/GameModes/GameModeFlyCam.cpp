#include "GameModeFlyCam.h"
#include "GameMode.h"
#include "Messages/MessageObserver.h"
#include "SmartData/IAttribute.h"
#include "Messages/MessageReceiver.h"
#include "Messages/Observer.h"
#include "Messages/Observable.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/Attribute.h"
#include "SmartData/InternalStorage.h"
#include "SmartData/NamedMemberLookup.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/SmartObject.h"
#include "CameraRig.h"
#include "Input.h"
#include "Quaternion.h"
#include "GameModeData.h"
#include "InputModes.h"
#include "EclipseGame.h"
#include "Eclipse/IPlatform.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Vector3.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "NoWinClassMacros.h"
extern const double DAT_00B1D690;
extern const double DAT_00B02CC0;
extern const double DAT_00B1D6A0;

Messages::ClassInfo GameModeFlyCam::s_classInfo = {-1, 0};

namespace SmartData
{
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute *, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup,
                  InternalStorage, ObserverNotification>
    ObjectAttribute;
}

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

__forceinline float GetAxis(int key)
{
    return Input::Get()->FloatValue(&key);
}
__forceinline int GetIntAxis(int key)
{
    return Input::Get()->IntValue(&key);
}
__forceinline bool IsKeyDown(int key)
{
    return Input::Get()->IsDown(&key);
}

// The input mode names are the caller's temporaries (no /GS buffer cookie, as
// the original): inline helpers taking them by const reference (AGENTS.md's
// string rules).
static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

extern Eclipse::IGraphicsInternal *g_graphics;
extern const float g_cameraFarClipDistance;
extern const float g_minPitchDegrees;
static __forceinline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}
struct __declspec(align(16)) AlignedVector
{
    Vector3 xyz;
    float w;
};

// From src/GameModes/0x0076D3C0_GameModeFlyCam_GameModeFlyCam.cpp
// FUNCTION: 0x0076D3C0
GameModeFlyCam::GameModeFlyCam(int a, void *b) : GameMode(a, b)
{
    modeNumber = 6;
}

// From src/GameModes/0x0076D400_GameModeFlyCam_GameModeFlyCam.cpp
// FUNCTION: 0x0076D400
GameModeFlyCam::~GameModeFlyCam()
{
}

// FUNCTION: 0x0076D450
Messages::ClassInfo *GameModeFlyCam::GetClassInfo()
{
    return StaticClassInfo();
}

// FUNCTION: 0x0076D4A0
void GameModeFlyCam::Enter()
{
    GameMode::Enter();
    {
        ActivateInputMode(0, L"GameModeFlyCam");
    }
    cameraRig->SetCollisionMode(0, true);
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    camera->SetNearFar(0.01f, g_cameraFarClipDistance);
}

// FUNCTION: 0x0076D620
int GameModeFlyCam::UpdateMouseLook()
{
    float yaw = -(float)GetIntAxis(0x1c) * 0.5;
    float pitch = -(float)GetIntAxis(0x1d) * 0.5;
    if (IsKeyDown(0x26))
    {
        struct __declspec(align(16))
        {
            Quaternion q;
            struct
            {
                int left, top, right, bottom;
            } rect;
        } look;
        EclipseGame::Get()->GetClientRect(&look.rect);
        yaw = Quaternion::Yaw(const_cast<Quaternion *>(&cameraRig->GetOrientation())) + yaw;
        pitch = Quaternion::Pitch(const_cast<Quaternion *>(&cameraRig->GetOrientation())) + pitch;
        float lower = pitch < DAT_00B1D6A0 ? g_minPitchDegrees : pitch;
        pitch = lower > DAT_00B02CC0 ? 90.0f : (pitch < DAT_00B1D6A0 ? g_minPitchDegrees : pitch);
        Quaternion::FromYawPitchRoll(&look.q, yaw, pitch, 0.0f);
        cameraRig->SetOrientation(&look.q, 0.0f, false);
        GetPlatform(EclipseGame::Get())->HoldCursor();
        _ReadWriteBarrier();
        return 1;
    }
    else
    {
        int key = 0x24;
        if (!IsKeyDown(key) && !IsKeyDown(0x25))
        {
            GetPlatform(EclipseGame::Get())->ReleaseCursor();
            return 1;
        }
        float speed = 1.0f;
        if (IsKeyDown(0x22))
            speed = s_fastSpeedFactor;
        if (IsKeyDown(0x23))
            speed = s_slowSpeedFactor;
        struct __declspec(align(16))
        {
            __declspec(align(16)) Vector3 dir;
            union __declspec(align(16)) {
                double rate;
                struct
                {
                    float x, y, z, w;
                } pos; // the new camera position, a Math::Vector4f
            } temp;
        } move;
        move.dir.y = 0.0f;
        move.dir.z = 0.0f;
        move.temp.rate = speed * DAT_00B1D690;
        move.dir.x = move.temp.rate * yaw;
        if (pitch > 0.10000000149011612 || pitch < -0.10000000149011612)
        {
            if (IsKeyDown(key))
                move.dir.y = speed * 0.25 * pitch;
            else if (IsKeyDown(0x25))
                move.dir.z = pitch * move.temp.rate;
        }
        CameraRig *__restrict rig = cameraRig;
        const Quaternion *__restrict orientation = &rig->orientation;
        AlignedVector rotated;
        const Vector3 *r = Quaternion::RotateVector(&rotated.xyz, orientation, &move.dir);
        _mm_store_ps(&move.temp.pos.x,
                     _mm_add_ps(_mm_load_ps(&r->x), *reinterpret_cast<const __m128 *>(&rig->finalPosition)));
        cameraRig->SetPosition((Math::Vector4f *)&move.temp.pos, 0.0f, 0);
        GetPlatform(EclipseGame::Get())->HoldCursor();
        return 1;
    }
}

// FUNCTION: 0x0076D950
bool GameModeFlyCam::UpdateAnalogInput(float dt)
{
    static unsigned s_guard;
    static float s_yawAxis[3];
    static float s_pitchAxis[3];
    static float s_moveSpeed = 6.0f;
    static float s_turnRate = 1.5f;

    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_yawAxis[0] = 0;
        s_yawAxis[1] = 0;
        s_yawAxis[2] = 1;
    }
    if ((s_guard & 2) == 0)
    {
        s_pitchAxis[0] = 1;
        s_guard = s_guard | 2;
        s_pitchAxis[1] = 0;
        s_pitchAxis[2] = 0;
    }

    struct MotionState
    {
        float yaw, pitch;
        Quaternion orientation;
        Math::Float4 position;
        Math::Float4 direction;
        Quaternion orientationCopy;
        Quaternion axis;
    } motion;
    AxisVector3 rotated;
    *(int *)&motion.yaw = 0x27;
    motion.yaw = Input::Get()->FloatValue((int *)&motion.yaw);
    *(int *)&motion.pitch = 0x28;
    motion.pitch = Input::Get()->FloatValue((int *)&motion.pitch);

    Quaternion *source = &cameraRig->orientation;
    motion.orientationCopy.x = source->x;
    motion.orientationCopy.y = source->y;
    motion.orientationCopy.z = source->z;
    motion.orientationCopy.w = source->w;
    motion.orientation.x = motion.orientationCopy.x;
    motion.orientation.y = motion.orientationCopy.y;
    motion.orientation.z = motion.orientationCopy.z;
    motion.orientation.w = motion.orientationCopy.w;
    if (motion.yaw != 0.0f)
    {
        float angle = -motion.yaw * s_turnRate * dt;
        motion.axis.FromAxisAngle(s_yawAxis, angle);
        motion.orientation = *Quaternion::Multiply((Quaternion *)&motion.position, motion.axis, motion.orientation);
    }
    if (motion.pitch != 0.0f)
    {
        float angle = motion.pitch * s_turnRate * dt;
        motion.axis.FromAxisAngle(s_pitchAxis, angle);
        motion.orientation = *Quaternion::Multiply((Quaternion *)&motion.position, motion.orientation, motion.axis);
    }
    if (motion.yaw != 0.0f || motion.pitch != 0.0f)
    {
        motion.orientationCopy.x = motion.orientation.x;
        motion.orientationCopy.y = motion.orientation.y;
        motion.orientationCopy.z = motion.orientation.z;
        motion.orientationCopy.w = motion.orientation.w;
        cameraRig->SetOrientation(&motion.orientationCopy, 0.0f, 0);
    }

    motion.yaw = GetAxis(0x29);
    float fwd = GetAxis(0x2a);

    motion.direction.x = 0.0f;
    motion.direction.y = 0.0f;
    motion.direction.z = 0.0f;

    __m128 accumulated;
    if (motion.yaw != 0.0f)
    {
        motion.position.x = motion.yaw;
        motion.position.y = 0;
        motion.position.z = 0;
        accumulated = _mm_add_ps(*(__m128 *)&motion.direction, *(__m128 *)&motion.position);
        *(__m128 *)&motion.direction = accumulated;
    }
    else
    {
        accumulated = *(__m128 *)&motion.direction;
    }
    if (fwd != 0.0f)
    {
        motion.position.x = 0;
        motion.position.y = fwd;
        motion.position.z = 0;
        *(__m128 *)&motion.direction = _mm_add_ps(*(__m128 *)&motion.position, accumulated);
    }
    float len = sqrtf(motion.direction.x * motion.direction.x + motion.direction.y * motion.direction.y +
                      motion.direction.z * motion.direction.z);
    if (len > 0.0f)
    {
        AxisVector3 *originalPos = (AxisVector3 *)(&cameraRig->finalPosition);
        motion.position.x = originalPos->x;
        motion.position.y = originalPos->y;
        motion.position.z = originalPos->z;
        if (len > 1.0f)
        {
            *(__m128 *)&motion.direction =
                *(__m128 *)Vector3::Normalized((Vector3 *)&motion.axis, (Vector3 *)&motion.direction);
        }
        accumulated =
            *(__m128 *)Quaternion::RotateVector((Vector3 *)&rotated, &motion.orientation, (Vector3 *)&motion.direction);
        float speed = s_moveSpeed * dt;

        motion.axis.x = speed;
        motion.axis.y = speed;
        motion.axis.z = speed;
        accumulated = _mm_mul_ps(*(__m128 *)&motion.axis, accumulated);
        *(__m128 *)&motion.direction = accumulated;
        *(__m128 *)&motion.position = _mm_add_ps(*(__m128 *)&motion.position, accumulated);
        cameraRig->SetPosition((Math::Vector4f *)&motion.position, 0.0f, 0);
    }
    return true;
}

// From src/GameModes/0x0076DD20_GameModeFlyCam_Clone.cpp
// FUNCTION: 0x0076DD20
SmartData::SmartObject *GameModeFlyCam::Clone()
{
    return new GameModeFlyCam(*this);
}

#pragma warning(push)
#pragma warning(disable : 4716)

// FUNCTION: 0x0076DDA0
int GameModeFlyCam::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
    }
} // HACK(0x0076DDA0): no return (C4716/C4715 off), the result is what EAX holds, as in the exe
#pragma warning(pop)

// FUNCTION: 0x0076DDF0
void GameModeFlyCam::Update(float dt)
{
    if (positionBlendFlag != 0)
    {
        if (!cameraRig->IsPositionBlending())
        {
            positionBlendFlag = 0;
        }
    }
    else
    {
        int key = 0x22;
        float speed = 1.0f;
        __declspec(align(16)) Vector3 move;
        move.x = 0.0f;
        move.y = 0.0f;
        move.z = 0.0f;
        if (Input::Get()->IsDown(&key))
        {
            speed = s_fastSpeedFactor;
        }
        key = 0x23;
        if (Input::Get()->IsDown(&key))
        {
            speed = s_slowSpeedFactor;
        }
        key = 0x1e;
        if (Input::Get()->IsDown(&key))
        {
            move.x = move.x - dt * 15.0 * speed;
        }
        key = 0x1f;
        if (Input::Get()->IsDown(&key))
        {
            move.x = dt * 15.0 * speed + move.x;
        }
        key = 0x20;
        if (Input::Get()->IsDown(&key))
        {
            move.y = dt * 15.0 * speed + move.y;
        }
        key = 0x21;
        if (Input::Get()->IsDown(&key))
        {
            move.y = move.y - dt * 15.0 * speed;
        }
        AlignedVector pos;
        pos.xyz.x = 0.0f;
        pos.xyz.y = 0.0f;
        pos.xyz.z = 0.0f;
        if (Vector3::NotEquals(&move, &pos.xyz))
        {
            CameraRig *rig = cameraRig;
            const Quaternion *__restrict orientation = &rig->orientation;
            AlignedVector rot;
            const Vector3 *rotated = Quaternion::RotateVector(&rot.xyz, orientation, &move);
            *reinterpret_cast<__m128 *>(&pos) = _mm_add_ps(*reinterpret_cast<const __m128 *>(&rig->finalPosition),
                                                           *reinterpret_cast<const __m128 *>(rotated));
            cameraRig->SetPosition(reinterpret_cast<Math::Vector4f *>(&pos), 0.0f, 0);
        }
        UpdateMouseLook();
        UpdateAnalogInput(dt);
    }
    GameMode::Update(dt);
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool GameModeFlyCam::IsBaseMode()
{
    return 1;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void GameModeFlyCam::RegisterMessageHandlers()
{}
