#include "CameraControllerBase.h"

#include "Angle.h"
#include "CameraRig.h"
#include "CCCreature.h"
#include "CCModule.h"
#include "CGameObject.h"
#include "CClientExoApp.h"
#include "Input.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "TutorialControl.h"
#include <intrin.h>
#include <math.h>

extern double g_cameraYawOffsetDegrees;
extern double DAT_00AF14C0;
extern float DAT_00AF2670;
extern float DAT_00B24554;

template <> void std::list<unsigned int>::push_back(const unsigned int &value);
template <> void Core::ListQueue<unsigned int>::ListRemoveValue(const unsigned int *value);

const float CameraControllerBase::s_noTargetHeight = -9999.0f;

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
