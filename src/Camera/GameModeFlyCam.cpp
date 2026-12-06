#include "PCH/GamePCH.h"
#include "GameModeFlyCam.h"
#include "CClientExoApp.h"
#include "MapWithDescriptor.h"
#include "GameMode.h"
#include "CameraRig.h"
#include "Input.h"
#include "Quaternion.h"
#include "InputModes.h"
#include "EclipseGame.h"
#include "Eclipse/IPlatform.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"
#include "Graphics/ICamera.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include <math.h>
#include <xmmintrin.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include "NoWinClassMacros.h"

extern const float g_minPitchDegrees = -90.0f;

const float GameModeFlyCam::s_slowSpeedFactor = 0.03f;
const float GameModeFlyCam::s_fastSpeedFactor = 22.0f;

extern Eclipse::IGraphicsInternal *g_graphics;

extern const float g_cameraFarClipDistance;

Messages::ClassInfo GameModeFlyCam::s_classInfo = {-1, 0};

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

static __forceinline void ActivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Activate(&slot, name);
}

static __forceinline void DeactivateInputMode(int slotIndex, const ECBase::ECString &name)
{
    int slot = slotIndex;
    InputModes::Get()->Deactivate(&slot, name);
}

static __forceinline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}

struct __declspec(align(16)) AlignedVector
{
    Vector3 xyz;
    float w;
    AlignedVector()
    {
    }
};

struct __declspec(align(16)) FlyCamLookFrame
{
    Quaternion q;
    struct
    {
        int left, top, right, bottom;
    } rect;
    FlyCamLookFrame()
    {
    }
    ~FlyCamLookFrame()
    {
    }
};

struct __declspec(align(16)) FlyCamMoveFrame
{
    __declspec(align(16)) Vector3 dir;
    union __declspec(align(16)) {
        double rate;
        struct
        {
            float x, y, z, w;
        } pos; // the new camera position, a Math::Vector4f
    } temp;
    FlyCamMoveFrame()
    {
    }
};

struct FlyCamMotionState
{
    float yaw, pitch;
    Quaternion orientation;
    Math::Float4 position;
    Math::Float4 direction;
    Quaternion orientationCopy;
    Quaternion axis;
    FlyCamMotionState()
    {
    }
    ~FlyCamMotionState()
    {
    }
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

// From src/GameModes/0x0076D560_GameModeFlyCam_Leave.cpp
// FUNCTION: 0x0076D560
void GameModeFlyCam::Leave(int arg)
{
    {
        DeactivateInputMode(0, L"GameModeFlyCam");
    }
    Graphics::ICamera *camera = static_cast<Graphics::ICamera *>(g_graphics->GetCurrentScene()->GetCamera());
    camera->SetNearFar(0.25f, g_cameraFarClipDistance);
    GameMode::Leave(arg);
}

// FUNCTION: 0x0076D620
int GameModeFlyCam::UpdateMouseLook()
{
    float yaw = -(float)GetIntAxis(0x1c) * 0.5;
    float pitch = -(float)GetIntAxis(0x1d) * 0.5;
    if (IsKeyDown(0x26))
    {
        FlyCamLookFrame look;
        EclipseGame::Get()->GetClientRect(&look.rect);
        yaw = Quaternion::Yaw(const_cast<Quaternion *>(&cameraRig->GetOrientation())) + yaw;
        pitch = Quaternion::Pitch(const_cast<Quaternion *>(&cameraRig->GetOrientation())) + pitch;
        float lower = -90.0 > (double)pitch ? g_minPitchDegrees : pitch;
        pitch = 90.0 < (double)lower ? 90.0f : (-90.0 > (double)pitch ? g_minPitchDegrees : pitch);
        new (&look.q) Quaternion(Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f));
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
        FlyCamMoveFrame move;
        move.dir.y = 0.0f;
        move.dir.z = 0.0f;
        move.temp.rate = speed * -0.25;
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
        _mm_store_ps(&move.temp.pos.x, _mm_add_ps(_mm_load_ps(&r->x), rig->finalPosition.v));
        cameraRig->SetPosition((Math::Vector4f *)&move.temp.pos, 0.0f, 0);
        GetPlatform(EclipseGame::Get())->HoldCursor();
        return 1;
    }
}

// FUNCTION: 0x0076D950
bool GameModeFlyCam::UpdateAnalogInput(float dt)
{
    static unsigned s_guard;
    static __declspec(align(16)) float s_yawAxis[4];
    static __declspec(align(16)) float s_pitchAxis[4];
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

    FlyCamMotionState motion;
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

// FUNCTION: 0x0076DDA0
void GameModeFlyCam::RegisterClass()
{
    if (StaticClassInfo()->id == -1)
    {
        if (GameMode::StaticClassInfo()->id == -1)
        {
            SmartData::SmartObject::RegisterClass();
            GameMode::RegisterMessageHandlers();
        }
    }
}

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
        Math::Vector4f pos(0.0f, 0.0f, 0.0f);
        if (Vector3::NotEquals(&move, reinterpret_cast<const Vector3 *>(&pos)))
        {
            CameraRig *rig = cameraRig;
            const Quaternion *__restrict orientation = &rig->orientation;
            Math::Vector4f rot;
            const Math::Vector4f *rotated = Quaternion::RotateVector(&rot, orientation, &move);
            pos.v = _mm_add_ps(rig->finalPosition.v, rotated->v);
            cameraRig->SetPosition(&pos, 0.0f, 0);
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
{
}

// FUNCTION: 0x00AD2AF0 `dynamic initializer for 'DAT_00c376f4''
// FUNCTION: 0x00AD7D80 `dynamic atexit destructor for 'DAT_00c376f4''
MapWithDescriptor DAT_00c376f4((LocString()));
// FUNCTION: 0x00AD2B20 `dynamic initializer for 'DAT_00c3772c''
// FUNCTION: 0x00AD7D90 `dynamic atexit destructor for 'DAT_00c3772c''
MapWithDescriptor DAT_00c3772c((LocString()));
// FUNCTION: 0x00AD2B50 `dynamic initializer for 'DAT_00c37764''
// FUNCTION: 0x00AD7DA0 `dynamic atexit destructor for 'DAT_00c37764''
MapWithDescriptor DAT_00c37764((LocString()));
// FUNCTION: 0x00AD2B80 `dynamic initializer for 'DAT_00c3779c''
// FUNCTION: 0x00AD7DB0 `dynamic atexit destructor for 'DAT_00c3779c''
MapWithDescriptor DAT_00c3779c((LocString()));
