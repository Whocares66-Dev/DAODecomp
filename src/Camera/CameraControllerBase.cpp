#include "PCH/GamePCH.h"
#include "CameraControllerBase.h"

#include "Angle.h"
#include "CameraRig.h"
#include "CCModule.h"
#include "CClientExoApp.h"
#include "EclipseGame.h"
#include "Input.h"
#include "Math/MathEpsilon.h"
#include "Rect.h"
#include "TutorialControl.h"
#include "Game/ScriptConstants.h"

extern template void std::list<unsigned int>::push_back(const unsigned int &value);

// CameraControllerBase tuning constants in .rdata (0x00B24538..0x00B24553).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kCameraKeyTurnMin = 0.1f;       // 0x00B24538 (ReadInput)
extern const float kCameraKeyTurnMax = 1.0f;       // 0x00B2453C
extern const float kCameraKeyTurnAccel = 3.0f;     // 0x00B24540
extern const float kCameraOrbitMouseScale = 0.04f; // 0x00B24544
extern const float kCameraKeyZoomSpeed = 5.0f;     // 0x00B24548

const float CameraControllerBase::s_noTargetHeight = -9999.0f;

extern const float kCameraDefaultScale = 1.0f; // 0x00B24550

float CameraControllerBase::s_inputCurveGainA = 1.25f;
float CameraControllerBase::s_inputCurveGainB = 4.0f;
extern CClientOptions *g_ClientOptions;

#define DAO_MAX(a, b) ((a) > (b) ? (a) : (b))
#define DAO_MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(v, lo, hi) DAO_MIN(DAO_MAX(v, lo), hi)

// Input::RegisterInputNames registers these camera controls at 0x00895F10.
namespace
{
enum CameraInput
{
    LookAndRunForward = 6,
    ControlCameraYaw = 7,
    ControlCameraZoom = 8,
    ControlCameraIncreasePitch = 9,
    ControlCameraDecreasePitch = 10,
    CameraControlMode_Yaw = 11,
    CameraControlMode_Pitch = 12,
    CameraControlMode_Zoom = 13,
    CameraControlMode = 14,
    CameraControlMode_SuppressZoom = 15,
    CameraPanMode = 16,
    CameraPanMode_Horizontal = 17,
    CameraPanMode_Vertical = 18,
    ControlCameraUp = 19,
    ControlCameraDown = 20,
    ControlCameraLeft = 21,
    ControlCameraRight = 22,
    ControlCameraZoomIn = 23,
    ControlCameraZoomOut = 24,
    MoveCameraLeft = 26,
    MoveCameraRight = 27,
    CursorPosition = 43
};
} // namespace

// Both wheel handlers check ControlCameraZoomIn (0x17).
// FUNCTION: 0x007EDB60
void CameraControllerBase::AddWheelZoomIn()
{
    if (!InputIsDown(ControlCameraZoomIn))
    {
        ++wheelNotches;
    }
}

// FUNCTION: 0x007EDB90
void CameraControllerBase::AddWheelZoomOut()
{
    if (!InputIsDown(ControlCameraZoomIn))
    {
        --wheelNotches;
    }
}

// FUNCTION: 0x007EDBC0
void CameraControllerBase::ClearWheelAccumulator()
{
    wheelNotches = 0;
}

// FUNCTION: 0x007EDBD0
void CameraControllerBase::ApplyZoomDelta(float delta)
{
    if (delta == 0.0f && blocked == 0)
    {
        return;
    }
    float step = delta * zoomStep;
    zoomSetting = zoomSetting + step;
    OnZoomChanged(step);
}

// FUNCTION: 0x007EDC10
Math::Vector4f *CameraControllerBase::GetOrbitOffset(Math::Vector4f *out)
{
    Vector3::FromSpherical(out, farRadius, rig->measuredYaw, rig->measuredPitch);
    return out;
}

// FUNCTION: 0x007EDC40
Math::Vector4f CameraControllerBase::GetPivotOffset()
{
    return Math::Vector4f(0.0f, 0.0f, targetHeight);
}

// FUNCTION: 0x007EDC60
void CameraControllerBase::ReadInput(float *yaw, float *pitch, float *zoom, float dt, unsigned int *horizontal,
                                     int *vertical, char *directional)
{
    static const double s_orbitMouseScale = 0.04f;
    static const double s_minOrbitRate = -20.0;

    if (horizontal && vertical)
    {
        bool up = InputIsDown(ControlCameraUp);
        bool down = InputIsDown(ControlCameraDown);
        bool left = InputIsDown(ControlCameraLeft);
        bool right = InputIsDown(ControlCameraRight);
        if (directional)
            *directional = (up || down || left || right) ? 1 : 0;
        *horizontal = left ? -1 : right ? 1 : 0;
        *vertical = up ? 1 : down ? -1 : 0;
    }

    *zoom = 0.0f;
    *pitch = 0.0f;
    *yaw = 0.0f;
    *yaw = InputFloat(ControlCameraYaw);
    *zoom = InputFloat(ControlCameraZoom);
    if (*zoom != 0.0f)
        lastInputAnalog = 1;

    int dx = 0, dy = 0;
    bool look = InputIsDown(CameraControlMode);
    bool pan = InputIsDown(CameraPanMode);
    if ((look || pan) && !lookLatched)
    {
        bool activate = true;
        float threshold = g_ClientOptions->debugOptions.delayCameraLookTime.Get();
        int useTime = threshold > 0.0f;
        int distance = static_cast<int>(g_ClientOptions->debugOptions.delayCameraLookOffset.Get());
        int useDistance = distance > 0;
        bool instant = pan || InputIsDown(LookAndRunForward);
        if ((useTime || useDistance) && !instant)
        {
            lookLatchTime += dt;
            if (look)
            {
                lookLatchSum += InputInt(CameraControlMode_Yaw);
                if (!IsTacticalView())
                    lookLatchSum += InputInt(CameraControlMode_Pitch);
                if (!InputIsDown(CameraControlMode_SuppressZoom))
                    lookLatchSum += InputInt(CameraControlMode_Zoom);
            }
            activate = (useTime && lookLatchTime > threshold) || (useDistance && lookLatchSum > distance) ||
                       lookLatchSum < -distance;
        }
        if (activate)
        {
            lookLatched = 1;
            lookLatchTime = 0.0f;
            lookLatchSum = 0;
        }
    }
    else if (lookLatched && !look)
    {
        EclipseGame *game = EclipseGame::Get();
        game->platform->ReleaseCursor();
        if (!pan)
        {
            lookLatchTime = 0.0f;
            lookLatched = 0;
            lookLatchSum = 0;
        }
    }

    if (lookLatched)
    {
        if (look)
        {
            dx = InputInt(CameraControlMode_Yaw);
            if (!IsTacticalView())
                dy = InputInt(CameraControlMode_Pitch);
            if (!InputIsDown(CameraControlMode_SuppressZoom))
                dy = InputInt(CameraControlMode_Zoom);
            EclipseGame *game = EclipseGame::Get();
            game->platform->HoldCursor();
        }
        else if (pan && (!directional || !*directional))
        {
            if (horizontal && vertical)
            {
                *horizontal = -InputInt(CameraPanMode_Horizontal);
                *vertical = -InputInt(CameraPanMode_Vertical);
            }
        }
    }

    if (*yaw != 0.0f || *zoom != 0.0f || !(dt > Math::EPSILON))
    {
        *yaw = *yaw * *yaw * *yaw;
        *zoom = *zoom * *zoom * *zoom;
        *yaw = s_inputCurveGainA * *yaw;
        *zoom = *zoom * s_inputCurveGainB;
        *yaw = g_ClientOptions->mouseSensitivity.Get() * *yaw;
        *pitch = g_ClientOptions->mouseSensitivity.Get() * *pitch;
        *zoom = g_ClientOptions->mouseSensitivity.Get() * *zoom;
    }
    else
    {
        float factor = 0.05f / dt;
        float sx = g_ClientOptions->mouseSensitivity.Get() * s_orbitMouseScale;
        float sy = g_ClientOptions->mouseSensitivity.Get() * s_orbitMouseScale;
        *yaw = CLAMP(dx * sx * factor, s_minOrbitRate, 20.0f);
        if (dy)
        {
            float y = CLAMP(dy * sy * factor, s_minOrbitRate, 20.0f);
            if (!IsTacticalView())
                *pitch = y;
            else
                *zoom = y * -1.0f;
        }
        else
        {
            if (InputIsDown(ControlCameraZoomIn))
                *zoom = g_ClientOptions->mouseZoomSensitivity.Get() * dt * kCameraKeyZoomSpeed;
            else if (InputIsDown(ControlCameraZoomOut))
                *zoom = -dt * g_ClientOptions->mouseZoomSensitivity.Get() * kCameraKeyZoomSpeed;
            else
                *zoom = wheelNotches;
        }
        if (dx || dy || *zoom != 0.0f)
            lastInputAnalog = 0;
        if (*yaw == 0.0f)
        {
            if (lookLatched != 1 && InputIsDown(MoveCameraLeft))
            {
                keyTurnRate = keyTurnRate - dt * kCameraKeyTurnAccel;
                *yaw = keyTurnRate = CLAMP(keyTurnRate, -kCameraKeyTurnMax, -kCameraKeyTurnMin);
            }
            else if (lookLatched != 1 && InputIsDown(MoveCameraRight))
            {
                keyTurnRate = dt * kCameraKeyTurnAccel + keyTurnRate;
                *yaw = keyTurnRate = CLAMP(keyTurnRate, kCameraKeyTurnMin, kCameraKeyTurnMax);
            }
            else
                keyTurnRate = 0.0f;
        }
    }

    if (lookLatched || IsTacticalCamera())
    {
        CameraRig *cameraRig = rig;
        cameraRig->trailCountdown = -1.0f;
        cameraRig->trailing = 0;
    }
    if (g_ClientOptions->invertXAxis.Get())
        *yaw *= -1.0f;
    if (g_ClientOptions->invertYAxis.Get())
        *pitch *= -1.0f;
    if (InputIsDown(ControlCameraIncreasePitch))
    {
        *pitch = *pitch + 0.4f;
        lastInputAnalog = 0;
    }
    else if (InputIsDown(ControlCameraDecreasePitch))
    {
        *pitch = *pitch - 0.4f;
        lastInputAnalog = 0;
    }

    if (directional && !*directional && horizontal && vertical)
    {
        int edgeWidth = g_ClientOptions->debugOptions.screenEdgePanningPixels.Get();
        if (g_ClientOptions->screenEdgePanning.Get() && edgeWidth > 0 && !pan)
        {
            // ReadInput passes a 16-byte-aligned client rectangle to the platform.
            __declspec(align(16)) Rect clientRect;
            Input::AxisPoint cursor;
            InputAxisPair(&cursor, CursorPosition);
            EclipseGame *game = EclipseGame::Get();
            game->platform->GetClientRect(&clientRect);
            if (cursor.x != -1 && cursor.y != -1)
            {
                bool top = cursor.y < clientRect.y + edgeWidth;
                bool bottom = cursor.y > clientRect.y + clientRect.h - edgeWidth - 1;
                bool left = cursor.x < clientRect.x + edgeWidth;
                bool right = cursor.x > clientRect.x + clientRect.w - edgeWidth - 1;
                *directional = (top || bottom || left || right) ? 1 : 0;
                *horizontal = left ? -1 : right ? 1 : 0;
                *vertical = top ? 1 : bottom ? -1 : 0;
            }
            else
            {
                *directional = 0;
                *horizontal = 0;
                *vertical = 0;
            }
        }
    }
}

// FUNCTION: 0x007EE680
void CameraControllerBase::OnZoomChanged(float delta)
{
    zoomSetting = CLAMP(zoomSetting, zoomLeast, zoomMost);
    field_0x28 = 0.0f;
    if ((zoomMost == zoomSetting || delta > 0.0f) && g_clientExoApp->GetModule() &&
        g_clientExoApp->GetModule()->tutorialControl)
    {
        CCModule *module = g_clientExoApp->GetModule();
        module->tutorialControl->SendEvent(ScriptConst::EVENT_TYPE_TRAINING_MAXIMUM_ZOOM_IN, 0);
    }
    blocked = 0;
}

#undef CLAMP
#undef DAO_MIN
#undef DAO_MAX

// FUNCTION: 0x007EE750
float CameraControllerBase::GetZoomRange()
{
    return fabsf(zoomLeast) + fabsf(zoomMost);
}

// FUNCTION: 0x007EE770
float CameraControllerBase::NormalizeZoom(float zoom)
{
    float result = 0.0f;
    float range = GetZoomRange();
    if (range > 0.0f)
    {
        float a = fabsf(zoomLeast);
        zoom = a + zoom;
        result = zoom / range;
    }
    return result;
}

// FUNCTION: 0x007EE7D0
float CameraControllerBase::GetNormalizedZoom()
{
    return NormalizeZoom(zoomSetting);
}

// FUNCTION: 0x007EE7E0
float CameraControllerBase::Zoom()
{
    float t = rig->zoom;
    return (1.0f - t) * zoomLeast + zoomMost * t;
}

// FUNCTION: 0x007EE810
CCCreature *CameraControllerBase::FindCreature(unsigned int id)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(id);
    if (obj != 0)
    {
        return obj->GetCreature();
    }
    return 0;
}

// FUNCTION: 0x007EE840
void CameraControllerBase::SetTarget(unsigned int id)
{
    if (id != targetId)
    {
        CCCreature *target = FindCreature(id);
        CCCreature *previous = FindCreature(targetId);
        if (target != 0 && previous != 0)
        {
            targetChanged = 1;
        }
        targetId = id;
        OnTargetChanged(target, previous);
    }
}

// FUNCTION: 0x007EE880
void CameraControllerBase::TurnBehind(unsigned int id)
{
    CCCreature *creature = FindCreature(id);
    if (creature != 0)
    {
        float yaw = Angle::Wrap(Vector3::ToAngle(creature->orientation) + 270.0f, 0.0f, 360.0f);
        rig->SetYaw(yaw * 0.017453279346227646f);
    }
}

static inline void CalculateCameraPlace(Math::Vector4f &sum, CameraControllerBase &camera, const CCCreature &target,
                                        const Math::Vector4f &pivot)
{
    Math::Vector4f orbit;
    sum.v = _mm_add_ps(target.position.v, pivot.v);
    sum.v = _mm_add_ps(camera.GetOrbitOffset(&orbit)->v, sum.v);
}

// FUNCTION: 0x007EE8F0
Math::Vector4f *CameraControllerBase::GetCameraPlace(Math::Vector4f *out)
{
    unsigned int id = targetId;
    CCCreature *target = FindCreature(id);
    if (!target)
    {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return out;
    }
    Math::Vector4f sum;
    CalculateCameraPlace(sum, *this, *target, GetPivotOffset());
    out->x = sum.x;
    out->y = sum.y;
    out->z = sum.z;
    return out;
}

// FUNCTION: 0x007EE980
void CameraControllerBase::SyncZoomToScene()
{
    rig->SetZoom(GetNormalizedZoom());
}

// FUNCTION: 0x007EE9A0
void CameraControllerBase::ResetBehind()
{
    TurnBehind(targetId);
}

// FUNCTION: 0x007EE9B0
CameraControllerBase::CameraControllerBase(CameraRig *cameraRig)
    : farRadius(0.0f), lookLatchTime(0.0f), closeRadius(1.0f), rig(cameraRig), targetId(0xffffffff), field_0x28(0.0f),
      lookLatched(0), targetHeight(0.0f), lookLatchSum(0), field30(0.0f), field24(0), resetPending(0), blocked(0),
      followedObjects(0)
{
    zoomSetting = 0.0f;
    wheelNotches = 0;
    targetChanged = 0;
    zoomStep = 0.4f;
    hadInput = 0;
    {
        float &dst = scriptZoomTarget;
        pitchLock = 1;
        dst = s_noTargetHeight;
    }
    field54 = 0.0f;
    zoomLeast = -1.0f;
    zoomMost = 1.0f;
    keyTurnRate = 0.0f;
}

// FUNCTION: 0x007EEA40
CameraControllerBase::~CameraControllerBase()
{
}

__forceinline bool CameraControllerBase::ReadCreatureHeight(unsigned int target, float &height)
{
    CCCreature *creature = FindCreature(target);
    if (creature)
    {
        bool followed;
        {
            unsigned int id = creature->CGameObject_data.Get();
            followed = followedObjects.Contains(&id);
        }
        height = creature->GetHeight(followed);
        return true;
    }
    return false;
}

// FUNCTION: 0x007EEA70
void CameraControllerBase::UpdateTargetHeight(float dt)
{
    static float s_targetHeightEaseSeconds = 0.15f;
    float height = 0.0f;
    ReadCreatureHeight(targetId, height);

    float distance = fabsf(height - targetHeight);
    float ease = s_targetHeightEaseSeconds > Math::EPSILON ? s_targetHeightEaseSeconds : Math::EPSILON;
    float speed = distance / ease;
    if (distance < Math::EPSILON)
    {
        targetHeight = height;
        return;
    }
    dt = speed * dt < distance ? speed * dt : distance;
    if (height < targetHeight)
        dt *= -1.0f;
    targetHeight = dt + targetHeight;
}

// FUNCTION: 0x007EEB70
void CameraControllerBase::Update(float dt)
{
    if (resetPending != 0)
    {
        ResetBehind();
        resetPending = 0;
    }
    UpdateTargetHeight(dt);
    Math::Vector4f place;
    float yaw, pitch, zoomIn;
    ReadInput(&yaw, &pitch, &zoomIn, dt, 0, 0, 0);
    hadInput = yaw == 0.0f && pitch == 0.0f && zoomIn == 0.0f ? 0 : 1;

    int lockMode = pitchLock;
    if (pitchLock == 1)
    {
        pitch = 0.0f;
    }
    rig->orbitBlendMode = lockMode;
    CameraRig *ratesRig = rig;
    ratesRig->yawRate = -yaw;
    ratesRig->pitchRate = -pitch;
    if (scriptZoomTarget != -9999.0f)
    {
        if (dt != 65505.0)
        {
            if (scriptZoomTarget > zoomSetting)
            {
                float zoom = dt + zoomSetting;
                zoomSetting = zoom;
                if (zoomMost < zoom)
                {
                    zoomSetting = zoomMost;
                    scriptZoomTarget = -9999.0f;
                }
            }
            else
            {
                float zoom = zoomSetting - dt;
                zoomSetting = zoom;
                if (zoom < zoomLeast)
                {
                    zoomSetting = zoomLeast;
                    scriptZoomTarget = -9999.0f;
                }
            }
        }
    }
    else
    {
        ApplyZoomDelta(zoomIn);
    }
    rig->SetZoom(GetNormalizedZoom());
    if (rig->IsPositionBlending())
    {
        CameraRig *r = rig;
        const Math::Vector4f *p = GetCameraPlace(&place);
        r->SetPositionTarget(p);
    }
    ClearWheelAccumulator();
}

// FUNCTION: 0x007EED00
void CameraControllerBase::SetObjectFollowed(unsigned int objectId, bool follow)
{
    Core::ListQueue<unsigned int> *list = &followedObjects;
    if (follow)
    {
        list->push_back(objectId);
        return;
    }
    list->ListRemoveValue(&objectId);
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::IsCameraAboveRoofCutoff()
{
    return false;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::IsPanDragging()
{
    return false;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::IsTacticalCamera()
{
    return false;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::IsTacticalView()
{
    return false;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::vf3C()
{
    return false;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::vf44()
{
    return false;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CameraControllerBase::SendCameraTelemetry()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CameraControllerBase::SnapToTarget()
{
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void CameraControllerBase::vf18()
{
}

// Shared empty implementation at 0x00738C90 (ret 8).
void CameraControllerBase::vf28(ObjectId, const Math::Vector4f *)
{
}

// The exe folds this with Stub::ReturnTrue (0x004137C0).
bool CameraControllerBase::vf40()
{
    return true;
}
