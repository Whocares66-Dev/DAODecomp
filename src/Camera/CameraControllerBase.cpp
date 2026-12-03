#include "CameraControllerBase.h"

#include "Angle.h"
#include "CameraRig.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CGameObject.h"
#include "CClientExoApp.h"
#include "CClientOptions.h"
#include "EclipseGame.h"
#include "Input.h"
#include "Rect.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "TutorialControl.h"
#include <intrin.h>
#include <math.h>

extern const double g_cameraYawOffsetDegrees = 270.0;
extern const double DAT_00AF14C0;
extern const float DAT_00AF2670;
extern const float DAT_00B24554;

template __declspec(noinline) void std::list<unsigned int>::push_back(const unsigned int &value);

const float CameraControllerBase::s_noTargetHeight = -9999.0f;

float CameraControllerBase::s_inputCurveGainA = 1.25f;
float CameraControllerBase::s_inputCurveGainB = 4.0f;
extern CClientOptions *g_ClientOptions;

template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

template <> inline __declspec(noinline) float SmartData::Attribute<float>::Get() const throw()
{
    return this->value;
}

#define DAO_MAX(a, b) ((a) > (b) ? (a) : (b))
#define DAO_MIN(a, b) ((a) < (b) ? (a) : (b))
#define CLAMP(v, lo, hi) DAO_MIN(DAO_MAX(v, lo), hi)

static __forceinline int InputInt(int key)
{
    return Input::Get()->IntValue(&key);
}

static __forceinline float InputFloat(int key)
{
    return Input::Get()->FloatValue(&key);
}

static __forceinline bool InputIsDown(int key)
{
    return Input::Get()->IsDown(&key);
}

static __forceinline int *InputAxisPair(int *out, int key)
{
    return Input::Get()->AxisPair(out, &key);
}

static __forceinline void HoldCursor(EclipseGame *game)
{
    game->platform->HoldCursor();
}

static __forceinline void ReleaseCursor(EclipseGame *game)
{
    game->platform->ReleaseCursor();
}

static __forceinline void ReadClientRect(EclipseGame *game, Rect &rect)
{
    game->platform->GetClientRect(&rect.x);
}

// FUNCTION: 0x007EDB60
void CameraControllerBase::AddWheelZoomIn()
{
    int code = 0x17;
    if (!Input::Get()->IsDown(&code))
    {
        wheelNotches++;
    }
}

// FUNCTION: 0x007EDB90
void CameraControllerBase::AddWheelZoomOut()
{
    int key = 0x17;
    if (!Input::Get()->IsDown(&key))
    {
        wheelNotches = wheelNotches - 1;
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
    CameraRig *r = rig;
    Vector3::FromSpherical(out, farRadius, r->measuredYaw, r->measuredPitch);
    return out;
}

// FUNCTION: 0x007EDC40
float *CameraControllerBase::GetPivotOffset(float *out)
{
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = targetHeight;
    return out;
}

// FUNCTION: 0x007EDC60
void CameraControllerBase::ReadInput(float *yaw, float *pitch, float *zoom, float dt, unsigned int *horizontal,
                                     int *vertical, char *directional)
{
    static const double s_orbitMouseScale = 0.03999999910593033;
    static const double s_minOrbitRate = -20.0;

    if (horizontal && vertical)
    {
        bool up = InputIsDown(0x13);
        bool down = InputIsDown(0x14);
        bool left = InputIsDown(0x15);
        bool right = InputIsDown(0x16);
        if (directional)
            *directional = (up || down || left || right) ? 1 : 0;
        *horizontal = left ? -1 : right ? 1 : 0;
        *vertical = up ? 1 : down ? -1 : 0;
    }

    *zoom = 0.0f;
    *pitch = 0.0f;
    *yaw = 0.0f;
    *yaw = InputFloat(7);
    *zoom = InputFloat(8);
    if (*zoom != 0.0f)
        lastInputAnalog = 1;

    int dx = 0, dy = 0;
    bool look = InputIsDown(14);
    bool pan = InputIsDown(16);
    if ((look || pan) && !lookLatched)
    {
        bool activate = true;
        float threshold = g_ClientOptions->debugOptions.delayCameraLookTime.Get();
        int useTime = threshold > 0.0f;
        int distance = (int)g_ClientOptions->debugOptions.delayCameraLookOffset.Get();
        int useDistance = distance > 0;
        bool instant = pan || InputIsDown(6);
        if ((useTime || useDistance) && !instant)
        {
            lookLatchTime += dt;
            if (look)
            {
                lookLatchSum += InputInt(11);
                if (!IsTacticalView())
                    lookLatchSum += InputInt(12);
                if (!InputIsDown(15))
                    lookLatchSum += InputInt(13);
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
        ReleaseCursor(EclipseGame::Get());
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
            dx = InputInt(11);
            if (!IsTacticalView())
                dy = InputInt(12);
            if (!InputIsDown(15))
                dy = InputInt(13);
            HoldCursor(EclipseGame::Get());
        }
        else if (pan && (!directional || !*directional))
        {
            if (horizontal && vertical)
            {
                *horizontal = -InputInt(17);
                *vertical = -InputInt(18);
            }
        }
    }

    if (*yaw != 0.0f || *zoom != 0.0f || !(dt > 0.000001f))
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
        float factor = (float)(0.05000000074505806 / dt);
        float sx = (float)(g_ClientOptions->mouseSensitivity.Get() * s_orbitMouseScale);
        float sy = (float)(g_ClientOptions->mouseSensitivity.Get() * s_orbitMouseScale);
        *yaw = (float)CLAMP(dx * sx * factor, s_minOrbitRate, 20.0);
        if (dy)
        {
            float y = (float)CLAMP(dy * sy * factor, s_minOrbitRate, 20.0);
            if (!IsTacticalView())
                *pitch = y;
            else
                *zoom = (float)(y * -1.0);
        }
        else
        {
            if (InputIsDown(23))
                *zoom = (float)(g_ClientOptions->mouseZoomSensitivity.Get() * dt * 5.0);
            else if (InputIsDown(24))
                *zoom = (float)(-dt * g_ClientOptions->mouseZoomSensitivity.Get() * 5.0);
            else
                *zoom = (float)wheelNotches;
        }
        if (dx || dy || *zoom != 0.0f)
            lastInputAnalog = 0;
        if (*yaw == 0.0f)
        {
            if (lookLatched != 1 && InputIsDown(26))
            {
                keyTurnRate = (float)(keyTurnRate - dt * 3.0);
                *yaw = keyTurnRate = (float)CLAMP(keyTurnRate, -1.0f, -0.1f);
            }
            else if (lookLatched != 1 && InputIsDown(27))
            {
                keyTurnRate = (float)(dt * 3.0 + keyTurnRate);
                *yaw = keyTurnRate = (float)CLAMP(keyTurnRate, 0.1f, 1.0f);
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
        *yaw = (float)(*yaw * -1.0);
    if (g_ClientOptions->invertYAxis.Get())
        *pitch = (float)(*pitch * -1.0);
    if (InputIsDown(9))
    {
        *pitch = (float)(*pitch + 0.4000000059604645);
        lastInputAnalog = 0;
    }
    else if (InputIsDown(10))
    {
        *pitch = (float)(*pitch - 0.4000000059604645);
        lastInputAnalog = 0;
    }

    if (directional && !*directional && horizontal && vertical)
    {
        int width = g_ClientOptions->debugOptions.screenEdgePanningPixels.Get();
        if (g_ClientOptions->attr1F8.Get() && width > 0 && !pan)
        {
            __declspec(align(16)) Rect rect;
            int cursor[2];
            InputAxisPair(cursor, 43);
            ReadClientRect(EclipseGame::Get(), rect);
            if (cursor[0] != -1 && cursor[1] != -1)
            {
                bool top = cursor[1] < rect.y + width;
                bool bottom = cursor[1] > rect.y + rect.h - width - 1;
                bool left = cursor[0] < rect.x + width;
                bool right = cursor[0] > rect.x + rect.w - width - 1;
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

#undef CLAMP
#undef DAO_MIN
#undef DAO_MAX

// FUNCTION: 0x007EE680
void CameraControllerBase::OnZoomChanged(float param_1)
{
    float fVar1;
    CCModule *pCVar2;

    if (zoomSetting > zoomLeast)
    {
        fVar1 = zoomSetting;
    }
    else
    {
        fVar1 = zoomLeast;
    }
    if (fVar1 < zoomMost)
    {
        if (zoomSetting > zoomLeast)
        {
            fVar1 = zoomSetting;
        }
        else
        {
            fVar1 = zoomLeast;
        }
    }
    else
    {
        fVar1 = zoomMost;
    }
    zoomSetting = fVar1;
    field_0x28 = 0.0f;
    if (((zoomMost == fVar1) || (param_1 > 0.0f)) && (pCVar2 = g_clientExoApp->GetModule(), pCVar2 != 0) &&
        (pCVar2 = g_clientExoApp->GetModule(), pCVar2->field_0x498 != 0))
    {
        pCVar2 = g_clientExoApp->GetModule();
        pCVar2->field_0x498->SendEvent(0x429, 0);
    }
    blocked = 0;
}

// FUNCTION: 0x007EE750
__declspec(noinline) float CameraControllerBase::GetZoomRange()
{
    float a = fabsf(zoomLeast);
    return a + fabsf(zoomMost);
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
        const Vector3 &orientation = reinterpret_cast<const Vector3 &>(creature->orientation);
        float yaw = Angle::Wrap((float)(Vector3::ToAngle(orientation) + g_cameraYawOffsetDegrees), 0.0f, DAT_00AF2670);
        rig->SetYaw((float)(yaw * DAT_00AF14C0));
    }
}

// FUNCTION: 0x007EE8F0
Math::Vector4f *CameraControllerBase::GetCameraPlace(Math::Vector4f *out)
{
    CCCreature *target;
    unsigned int id = targetId;
    target = FindCreature(id);
    if (!target)
    {
        out->x = 0.0f;
        out->y = 0.0f;
        out->z = 0.0f;
        return out;
    }
    Math::Vector4f pivot, orbit, sum;
    const float *p = GetPivotOffset(&pivot.x);
    *reinterpret_cast<__m128 *>(&sum) =
        _mm_add_ps(*reinterpret_cast<const __m128 *>(&target->position), *reinterpret_cast<const __m128 *>(p));
    const Math::Vector4f *o = GetOrbitOffset(&orbit);
    *reinterpret_cast<__m128 *>(&sum) =
        _mm_add_ps(*reinterpret_cast<const __m128 *>(o), *reinterpret_cast<const __m128 *>(&sum));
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
CameraControllerBase::CameraControllerBase(CameraRig *param_1)
    : farRadius(0.0f), lookLatchTime(0.0f), closeRadius(1.0f), rig(param_1), targetId(0xffffffff), field_0x28(0.0f),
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
            _ReadWriteBarrier();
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
    float ease = DAT_00B24554 < s_targetHeightEaseSeconds ? s_targetHeightEaseSeconds : DAT_00B24554;
    float speed = distance / ease;
    if (distance < DAT_00B24554)
    {
        targetHeight = height;
        return;
    }
    dt = speed * dt < distance ? speed * dt : distance;
    if (height < targetHeight)
        dt = (float)(dt * -1.0);
    targetHeight = dt + targetHeight;
}

// FUNCTION: 0x007EEB70
void CameraControllerBase::Update(float dt)
{
    CameraControllerBase *self = this;
    if (resetPending != 0)
    {
        ResetBehind();
        resetPending = 0;
    }
    UpdateTargetHeight(dt);
    Math::Vector4f place;
    struct
    {
        float pitch, yaw, zoomIn;
    } input;
    ReadInput(&input.yaw, &input.pitch, &input.zoomIn, dt, 0, 0, 0);
    int hasInput = (input.yaw == 0.0f && input.pitch == 0.0f && input.zoomIn == 0.0f) ? 0 : 1;
    self->hadInput = hasInput;

    int lockMode = self->pitchLock;
    if (self->pitchLock == 1)
    {
        input.pitch = 0.0f;
    }
    self->rig->orbitBlendMode = lockMode;
    CameraRig *ratesRig = self->rig;
    ratesRig->yawRate = -input.yaw;
    ratesRig->pitchRate = -input.pitch;
    if (self->scriptZoomTarget != -9999.0f)
    {
        if (dt != 65505.0)
        {
            if (self->scriptZoomTarget > self->zoomSetting)
            {
                input.zoomIn = dt + self->zoomSetting;
                self->zoomSetting = input.zoomIn;
                if (self->zoomMost < input.zoomIn)
                {
                    self->zoomSetting = self->zoomMost;
                    self->scriptZoomTarget = -9999.0f;
                }
            }
            else
            {
                input.zoomIn = self->zoomSetting - dt;
                self->zoomSetting = input.zoomIn;
                if (input.zoomIn < self->zoomLeast)
                {
                    self->zoomSetting = self->zoomLeast;
                    self->scriptZoomTarget = -9999.0f;
                }
            }
        }
    }
    else
    {
        ApplyZoomDelta(input.zoomIn);
    }
    self->rig->SetZoom(GetNormalizedZoom());
    if (self->rig->IsPositionBlending())
    {
        CameraRig *r = self->rig;
        const Math::Vector4f *p = GetCameraPlace(&place);
        r->SetPositionTarget(&p->v);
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
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::IsTacticalCamera()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::IsTacticalView()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::vf3C()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnFalse (0x005C5E80)
bool CameraControllerBase::vf44()
{
    return 0;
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
