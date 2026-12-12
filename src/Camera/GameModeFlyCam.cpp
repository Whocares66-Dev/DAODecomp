#include "PCH/GamePCH.h"
#include "Rect.h"
#include "GameModeFlyCam.h"
#include "CClientExoApp.h"
#include "MapWithDescriptor.h"
#include "CameraRig.h"
#include "Input.h"
#include "InputModes.h"
#include "EclipseGame.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Graphics/ISceneInstance.h"

extern const float g_minPitchDegrees = -90.0f;

const float GameModeFlyCam::s_slowSpeedFactor = 0.03f;
const float GameModeFlyCam::s_fastSpeedFactor = 22.0f;

extern Eclipse::IGraphicsInternal *g_graphics;

Messages::ClassInfo GameModeFlyCam::s_classInfo = {-1, 0};

static inline Eclipse::IPlatform *GetPlatform(EclipseGame *game)
{
    return game->platform;
}

// From src/GameModes/0x0076D3C0_GameModeFlyCam_GameModeFlyCam.cpp
// FUNCTION: 0x0076D3C0
GameModeFlyCam::GameModeFlyCam(GameModeController *a, CameraRig *b) : GameMode(a, b)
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
    Graphics::ICamera *camera = g_graphics->GetCurrentScene()->GetCamera();
    camera->SetNearFar(0.01f, 4000.0f);
}

// From src/GameModes/0x0076D560_GameModeFlyCam_Leave.cpp
// FUNCTION: 0x0076D560
void GameModeFlyCam::Leave(int arg)
{
    {
        DeactivateInputMode(0, L"GameModeFlyCam");
    }
    Graphics::ICamera *camera = g_graphics->GetCurrentScene()->GetCamera();
    camera->SetNearFar(0.25f, 4000.0f);
    GameMode::Leave(arg);
}

// FUNCTION: 0x0076D620
int GameModeFlyCam::UpdateMouseLook()
{
    float yaw = -(float)InputInt(0x1c) * 0.5;
    float pitch = -(float)InputInt(0x1d) * 0.5;
    if (InputIsDown(0x26))
    {
        Rect clientRect;
        EclipseGame::Get()->GetClientRect(&clientRect);
        Quaternion &yawOrientation = cameraRig->orientation;
        yaw = Quaternion::Yaw(&yawOrientation) + yaw;
        Quaternion &pitchOrientation = cameraRig->orientation;
        pitch = Quaternion::Pitch(&pitchOrientation) + pitch;
        float lower = -90.0 > (double)pitch ? g_minPitchDegrees : pitch;
        pitch = 90.0 < (double)lower ? 90.0f : (-90.0 > (double)pitch ? g_minPitchDegrees : pitch);
        Quaternion orientation = Quaternion::FromYawPitchRoll(yaw, pitch, 0.0f);
        cameraRig->SetOrientation(&orientation, 0.0f, false);
        GetPlatform(EclipseGame::Get())->HoldCursor();
        return 1;
    }
    else
    {
        int key = 0x24;
        if (!InputIsDown(key) && !InputIsDown(0x25))
        {
            GetPlatform(EclipseGame::Get())->ReleaseCursor();
            return 1;
        }
        float speed = 1.0f;
        if (InputIsDown(0x22))
            speed = s_fastSpeedFactor;
        if (InputIsDown(0x23))
            speed = s_slowSpeedFactor;
        __declspec(align(16)) Vector3 direction;
        direction.y = 0.0f;
        direction.z = 0.0f;
        direction.x = speed * -0.25 * yaw;
        if (pitch > 0.10000000149011612 || pitch < -0.10000000149011612)
        {
            if (InputIsDown(key))
                direction.y = speed * 0.25 * pitch;
            else if (InputIsDown(0x25))
                direction.z = pitch * (speed * -0.25);
        }
        CameraRig *__restrict rig = cameraRig;
        const Quaternion *__restrict orientation = &rig->orientation;
        Math::Vector4f rotated;
        const Math::Vector4f *r = Quaternion::RotateVector(&rotated, orientation, &direction);
        {
            Math::Vector4f position;
            position.v = _mm_add_ps(_mm_load_ps(&r->x), rig->finalPosition.v);
            cameraRig->SetPosition(&position, 0.0f, 0);
        }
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

    Quaternion orientation;
    Quaternion orientationCopy;
    Math::Vector4f rotated;
    {
        Quaternion axis;
        Quaternion product;
        float yaw = InputFloat(0x27);
        float pitch = InputFloat(0x28);

        orientationCopy = cameraRig->orientation;
        orientation = orientationCopy;
        if (yaw != 0.0f)
        {
            float angle = -yaw * s_turnRate * dt;
            axis.FromAxisAngle(s_yawAxis, angle);
            orientation = *Quaternion::Multiply(&product, axis, orientation);
        }
        if (pitch != 0.0f)
        {
            float angle = pitch * s_turnRate * dt;
            axis.FromAxisAngle(s_pitchAxis, angle);
            orientation = *Quaternion::Multiply(&product, orientation, axis);
        }
        if (yaw != 0.0f || pitch != 0.0f)
        {
            orientationCopy = orientation;
            cameraRig->SetOrientation(&orientationCopy, 0.0f, 0);
        }
    }
    {
        Math::Vector4f position;
        Math::Vector4f direction;
        float strafe = InputFloat(0x29);
        float forward = InputFloat(0x2a);

        direction.x = 0.0f;
        direction.y = 0.0f;
        direction.z = 0.0f;

        __m128 accumulated;
        if (strafe != 0.0f)
        {
            position.x = strafe;
            position.y = 0;
            position.z = 0;
            accumulated = _mm_add_ps(direction.v, position.v);
            direction.v = accumulated;
        }
        else
        {
            accumulated = direction.v;
        }
        if (forward != 0.0f)
        {
            position.x = 0;
            position.y = forward;
            position.z = 0;
            direction.v = _mm_add_ps(position.v, accumulated);
        }
        float len = sqrtf(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
        if (len > 0.0f)
        {
            const Math::Vector4f *originalPos = &cameraRig->finalPosition;
            position.x = originalPos->x;
            position.y = originalPos->y;
            position.z = originalPos->z;
            Math::Vector4f scale;
            if (len > 1.0f)
            {
                direction.v = Vector3::Normalized(&scale, &direction)->v;
            }
            accumulated = Quaternion::RotateVector(&rotated, &orientation, (const Vector3 *)&direction)->v;
            float speed = s_moveSpeed * dt;

            scale.x = speed;
            scale.y = speed;
            scale.z = speed;
            accumulated = _mm_mul_ps(scale.v, accumulated);
            direction.v = accumulated;
            position.v = _mm_add_ps(position.v, accumulated);
            cameraRig->SetPosition(&position, 0.0f, 0);
        }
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
        bool moving;
        {
            const Vector3 origin(0.0f, 0.0f, 0.0f);
            moving = Vector3::NotEquals(&move, &origin);
        }
        if (moving)
        {
            CameraRig *rig = cameraRig;
            const Quaternion *__restrict orientation = &rig->orientation;
            Math::Vector4f rot;
            const Math::Vector4f *rotated = Quaternion::RotateVector(&rot, orientation, &move);
            Math::Vector4f pos;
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
