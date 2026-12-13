// The original translation unit of the object 0x006C21C0..0x006C50B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CCParty.h"
#include "CameraRig.h"
#include "Math/MathEpsilon.h"
#include "Math/MathPi.h"
#include "Angle.h"
#include "CameraControllerExplore.h"
#include "CameraRigShake.h"
#include "CClientExoApp.h"
#include "CutscenePlayer.h"
#include "GameModeController.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/Vector3f.h"
#include "Math/VectorUA4f.h"
#include "World.h"
#include "dao_vc8_intrin.h"
#include "Math/Math.h"

namespace
{
enum BehaviourKind
{
    BehaviourPositionBlend = 0,
    BehaviourRotationBlend = 1,
    BehaviourOrbit = 2,
    BehaviourLookAt = 3,
    BehaviourCutsceneCamera = 4,
    BehaviourScalarBlend = 5
};

enum
{
    kCameraCollisionMask = 0x1024
};
} // namespace

typedef Map<unsigned int, float>::Tree NearFadeEntries;

template __declspec(noinline) void std::vector<CameraRigBehaviour *>::resize(size_type);

// CameraRig constants in .rdata, in the exe's order: the behaviour channel masks (0x00B107D0, AddBehaviour's own
// table), the update step (0x00B107E8) and the default limits (0x00B107EC). External linkage keeps the non-COMDAT
// .rdata block intact.
extern const float kCameraRigSubstepSeconds = 0.015f; // 0x00B107E8
const float CameraRig::s_defaultLimits[4] = {3.1241369247436523f, 0.017453279346227646f, 10.0f, 5.0f};

// FUNCTION: 0x00616C40 ECBase::ECDynArray<CameraRigBehaviour *>::At

// FUNCTION: 0x0069F650
bool CameraRig::IsTrailCountdownRunning()
{
    return trailCountdown >= 0.0f;
}

// From src/Camera/0x006C21C0_CameraRig_GetYawDegrees.cpp
// FUNCTION: 0x006C21C0
float CameraRig::GetYawDegrees()
{
    if (trailing)
        return Quaternion::Yaw(&orientation);
    return Angle::Wrap(yaw * 57.29582595825195f - 270.0f, -180.0f, 180.0f);
}

// From src/Camera/0x006C2220_CameraRig_UpdateScalarBlend.cpp
// FUNCTION: 0x006C2220
bool CameraRig::UpdateScalarBlend(float dt, CameraRigBehaviour *b)
{
    unsigned mode = b->easeKind;
    if (mode <= 3)
    {
        b->blendProgress = dt / b->blendDuration + b->blendProgress;
    }
    if (b->blendDuration != 0.0f && !(b->blendProgress >= 1.0f))
    {
        float f = b->blendProgress;
        switch (mode)
        {
        case 1:
            f = Math::SineEaseLookup(f);
            break;
        case 2: {
            float s = Math::SineEaseLookup(f);
            f = s * 0.5 + f * 0.5;
            break;
        }
        case 3: {
            float z = f * 0.5 + 0.5;
            double d = Math::SineEaseLookup(z) - 0.5;
            f = d + d;
            break;
        }
        }
        fieldOfViewDegrees = (b->scalarTo - b->scalarFrom) * f + b->scalarFrom;
        return false;
    }
    fieldOfViewDegrees = b->scalarTo;
    return true;
}

// From src/Camera/0x006C2320_CameraRig_GetCutsceneCameraView.cpp
// FUNCTION: 0x006C2320
bool CameraRig::GetCutsceneCameraView(Math::Vector4f *outPosition, Quaternion *outOrientation, float *outFov)
{
    if (cutscenePlayer->state == 3)
    {
        cutscenePlayer->GetCameraView(outPosition, outOrientation, outFov);
        return true;
    }
    return false;
}

// From src/Camera/0x006C2350_CameraRig_ClearPullIn.cpp
// FUNCTION: 0x006C2350
void CameraRig::ClearPullIn()
{
    pullIn = 0.0f;
    pullInReleaseSpeed = 0.0f;
}

// From src/Camera/0x006C2360_CameraRig_GetOrbitRadius.cpp
// FUNCTION: 0x006C2360
float CameraRig::GetOrbitRadius(CameraRigBehaviour *orbitRecord)
{
    return orbitRecord->closeSpherical.x * zoom + (1.0f - zoom) * orbitRecord->farSpherical.x;
}

// From src/Camera/0x006C2390_CameraRig_StartShake.cpp
// FUNCTION: 0x006C2390
bool CameraRig::StartShake(float frequencyX, float frequencyY, float amplitudeX, float amplitudeY, float seconds)
{
    CameraRigShake *s = shake;
    if (s->elapsed < s->length)
    {
        return false;
    }
    s->frequencyX = frequencyX;
    s->frequencyY = frequencyY;
    s->amplitudeX = amplitudeX;
    s->amplitudeY = amplitudeY;
    s->length = seconds;
    s->elapsed = 0.0f;
    return true;
}

// From src/Camera/0x006C23E0_CameraRig_GetShakeOffset.cpp
// FUNCTION: 0x006C23E0
Math::Vector4f *CameraRig::GetShakeOffset()
{
    return &shake->offset;
}

// From src/Camera/0x006C23F0_CameraRigBehaviour_CameraRigBehaviour.cpp
// FUNCTION: 0x006C23F0
inline CameraRigBehaviour::CameraRigBehaviour()
    : targetOrOffset(0.0f, 0.0f, 0.0f), startOrFocus(0.0f, 0.0f, 0.0f), farSpherical(0.0f, 0.0f, 0.0f),
      closeSpherical(0.0f, 0.0f, 0.0f), focus(0.0f, 0.0f, 0.0f), targetOrientation(0.0f, 0.0f, 0.0f, 1.0f),
      startOrientation(0.0f, 0.0f, 0.0f, 1.0f)
{
}

// From src/Camera/0x006C2440_CameraRigShake_Update.cpp
// FUNCTION: 0x006C2440
void CameraRigShake::Update(float dt)
{
    if (elapsed < length)
    {
        float ratio = elapsed / length;
        if (ratio >= 1.0f)
        {
            elapsed = length;
            offset.v = Math::Vector4f(0.0f, 0.0f, 0.0f).v;
        }
        else
        {
            double decay = 1.0 - ratio;
            float phaseX = frequencyX * ratio;
            float sine = sinf(phaseX);
            float scaleX = amplitudeX * decay;
            offset.x = sine * scaleX;
            float phaseY = frequencyY * ratio;
            float cosine = cosf(phaseY);
            float scaleY = amplitudeY * decay;
            offset.y = cosine * scaleY;
            offset.z = 0.0f;
            elapsed = dt + elapsed;
        }
    }
}

// From src/Camera/0x006C2520_CameraRig_SetObjectFade.cpp
// FUNCTION: 0x006C2520
void CameraRig::SetObjectFade(float alpha, unsigned int objectId)
{
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        obj->SetFade(alpha, false);
    }
}

// From src/Camera/0x006C2550_CameraRig_GetObjectFade.cpp
// FUNCTION: 0x006C2550
float CameraRig::GetObjectFade(unsigned int objectId)
{
    float fade = 1.0f;
    CCObject *obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0)
    {
        fade = obj->GetAppliedFade();
    }
    return fade;
}

// From src/Camera/0x006C2580_CameraRig_UpdatePositionBlend.cpp
// FUNCTION: 0x006C2580
bool CameraRig::UpdatePositionBlend(float dt, CameraRigBehaviour *b)
{
    unsigned mode = b->easeKind;
    if (mode <= 3)
    {
        b->blendProgress = dt / b->blendDuration + b->blendProgress;
    }
    if (b->blendProgress >= 1.0f)
    {
        rawPosition.v = b->targetOrOffset.v;
        return true;
    }
    float progress = b->blendProgress;
    switch (mode)
    {
    case 1:
        progress = Math::SineEaseLookup(progress);
        break;
    case 2: {
        double s = Math::SineEaseLookup(progress);
        progress = progress * 0.5f + s * 0.5f;
        break;
    }
    case 3: {
        double s = Math::SineEaseLookup(progress * 0.5f + 0.5f);
        progress = (s - 0.5) + (s - 0.5);
        break;
    }
    }
    Math::Vector4f position;
    rawPosition.v = Vector3::Lerp(&position, &b->startOrFocus, &b->targetOrOffset, progress)->v;
    return false;
}

// FUNCTION: 0x006C2680
bool CameraRig::UpdateRotationBlend(float dt, CameraRigBehaviour *src)
{
    bool amountIsDuration = src->amountIsDuration != 0;
    Quaternion target = src->targetOrientation;
    Quaternion start = src->startOrientation;
    float amount = src->rotationAmount;
    float progress = src->rotationProgress;
    if (amount == 0.0f)
    {
        orientation = target;
        return true;
    }
    if (amountIsDuration == true)
    {
        progress += dt / amount;
    }
    else
    {
        progress += amount * dt / src->rotationAngle;
    }
    src->rotationProgress = progress;
    if (progress >= 1.0f)
    {
        orientation = target;
        return true;
    }
    progress = Math::SineEaseLookup(progress);
    Quaternion out;
    orientation = *Quaternion::Slerp(&out, &start, &target, progress);
    return false;
}

// From src/Camera/0x006C27B0_CameraRig_UpdateCutsceneCamera.cpp
// FUNCTION: 0x006C27B0
bool CameraRig::UpdateCutsceneCamera(float dt, CameraRigBehaviour *record)
{
    float fov;
    Math::Vector4f position(0.0f, 0.0f, 0.0f);
    Quaternion rotation(0.0f, 0.0f, 0.0f, 1.0f);
    if (GetCutsceneCameraView(&position, &rotation, &fov))
    {
        rawPosition.v = position.v;
        finalPosition.v = position.v;
        orientation = rotation;
        fieldOfViewDegrees = fov;
    }
    return false;
}

// From src/Camera/0x006C2850_CameraRig_FindObject.cpp
// FUNCTION: 0x006C2850
CCObject *CameraRig::FindObject(unsigned int objectId)
{
    CGameObject *obj = g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0)
    {
        if (obj->AsObject() != 0)
        {
            return obj->AsObject();
        }
    }
    return 0;
}

// From src/Camera/0x006C2890_CameraRig_SetCollisionMode.cpp
// FUNCTION: 0x006C2890
void CameraRig::SetCollisionMode(int mode, bool clearPullIn)
{
    collisionMode = mode;
    if (clearPullIn)
    {
        ClearPullIn();
    }
}

// From src/Camera/0x006C28B0_CameraRig_IsSphereClear.cpp
// FUNCTION: 0x006C28B0
bool CameraRig::IsSphereClear(Math::Vector4f *position, bool wide)
{
    static float s_wideRadiusScale = 10.0f;
    bool result = false;
    World *world = g_clientExoApp->world;
    if (world != 0)
    {
        float radius = 0.25f;
        if (wide)
        {
            radius = s_wideRadiusScale * 0.25;
        }
        World::RaycastHit hit;
        result = world->OverlapSphereNearest(&hit, position, radius, kCameraCollisionMask);
    }
    return result == false;
}

// From src/Camera/0x006C2930_CameraRig_FlagControllerBlocked.cpp
// FUNCTION: 0x006C2930
void CameraRig::FlagControllerBlocked()
{
    CameraControllerExplore *controller = g_clientExoApp->gameModeController->cameraController;
    if (controller != 0)
    {
        controller->blocked = 1;
    }
}

// From src/Camera/0x006C2950_CameraRig_GetBehaviourCentre.cpp
// FUNCTION: 0x006C2950
Math::Vector4f *CameraRig::GetBehaviourCentre(Math::Vector4f *out, CameraRigBehaviour *record)
{
    CameraRigBehaviour *r = record;
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    CCObject *object = FindObject(r->objectId);
    if (object != 0)
    {
        out->v = object->position.v;
    }
    else
    {
        out->v = r->focus.v;
    }
    out->v = _mm_add_ps(out->v, r->targetOrOffset.v);
    return out;
}

// From src/Camera/0x006C29B0_CameraRig_OrbitCloseOffset.cpp
// FUNCTION: 0x006C29B0
Vector3 CameraRig::OrbitCloseOffset(const CameraRigBehaviour *src)
{
    Vector3 r;
    r.x = src->closeSpherical.x;
    r.y = measuredYaw;
    r.z = src->closeSpherical.z;
    return r;
}

// From src/Camera/0x006C29D0_CameraRig_OrbitFarOffset.cpp
// FUNCTION: 0x006C29D0
Math::Vector4f *CameraRig::OrbitFarOffset(Math::Vector4f *__restrict out)
{
    out->x = this->orbitFarRadius;
    out->y = this->measuredYaw;
    out->z = this->pitchKept;
    return out;
}

// From src/Camera/0x006C29F0_CameraRig_HasBehaviour.cpp
// FUNCTION: 0x006C29F0
bool CameraRig::HasBehaviour(int kind, int key)
{
    for (unsigned int i = 0; i < behaviours.InlineSize(); ++i)
    {
        if (behaviours[i]->key == key && behaviours[i]->kind == kind)
            return true;
    }
    return false;
}

// From src/Camera/0x006C2A90_CameraRig_FindBehaviour.cpp
// FUNCTION: 0x006C2A90
CameraRigBehaviour *CameraRig::FindBehaviour(int kind, int key)
{
    for (unsigned int i = 0; i < behaviours.InlineSize(); ++i)
    {
        if (behaviours[i]->key == key && behaviours[i]->kind == kind)
            return behaviours[i];
    }
    return 0;
}

// From src/Camera/0x006C2B60_CameraRig_SetPositionTarget.cpp
// FUNCTION: 0x006C2B60
bool CameraRig::SetPositionTarget(const Math::Vector4f *position)
{
    CameraRigBehaviour *b = FindBehaviour(BehaviourPositionBlend, 0);
    if (b != 0)
    {
        b->targetOrOffset.v = position->v;
        return true;
    }
    return false;
}

// From src/Camera/0x006C2B90_CameraRig_SetYaw.cpp
// FUNCTION: 0x006C2B90
void CameraRig::SetYaw(float value)
{
    CameraRigBehaviour *b = FindBehaviour(BehaviourOrbit, 0);
    if (b != 0)
    {
        b->farSpherical.y = value;
    }
    measuredYaw = value;
    yaw = value;
}

// From src/Camera/0x006C2BC0_CameraRig_SetPitch.cpp
// FUNCTION: 0x006C2BC0
void CameraRig::SetPitch(float pitch)
{
    CameraRigBehaviour *b = FindBehaviour(BehaviourOrbit, 0);
    if (b != 0)
    {
        b->farSpherical.z = pitch;
    }
    measuredPitch = pitch;
    pitchKept = pitch;
}

// From src/Camera/0x006C2BF0_CameraRig_SetZoom.cpp
// FUNCTION: 0x006C2BF0
void CameraRig::SetZoom(float value)
{
    CameraRigBehaviour *behaviour = FindBehaviour(BehaviourOrbit, 0);
    if (behaviour != 0)
    {
        behaviour->zoomTarget = value;
        return;
    }
    zoom = value;
}

static inline void OrbitDisplacement(Math::Vector4f &delta, const Math::Vector4f &position,
                                     const Math::Vector4f &centre)
{
    delta.v = _mm_sub_ps(position.v, centre.v);
}

// FUNCTION: 0x006C2C20
bool CameraRig::UpdateOrbit(float dt, CameraRigBehaviour *record)
{
    static float s_zoomEaseMaxSpeed = 2.0f;
    static float s_zoomEaseAcceleration = 20.0f;
    Math::Vector4f targetSpherical(record->farSpherical.x, 0.0f, record->farSpherical.z);
    Math::Vector4f position(rawPosition.x, rawPosition.y, rawPosition.z);
    Math::Vector4f centre;
    GetBehaviourCentre(&centre, record);
    Math::Vector4f delta;
    OrbitDisplacement(delta, position, centre);
    float yawVelocity = record->yawVelocity;
    float pitchVelocity = record->pitchVelocity;
    float acceleration = yawRate * 60.0f - yawVelocity * 20.0f;
    yawVelocity = acceleration * dt + yawVelocity;
    acceleration = pitchRate * 60.0f - pitchVelocity * 20.0f;
    pitchVelocity = acceleration * dt + pitchVelocity;
    Vector3f spherical = Vector3::ToSpherical(&delta);
    spherical.y += yawVelocity * dt;
    targetSpherical.z += pitchVelocity * dt;
    targetSpherical.z = min(max(targetSpherical.z, pitchMin), pitchMax);
    record->yawVelocity = yawVelocity;
    record->pitchVelocity = pitchVelocity;
    float newMeasuredYaw = spherical.y;
    float newYaw = yaw + yawVelocity * dt;
    float newMeasuredPitch = spherical.z;
    measuredRadius = spherical.x;
    const Math::Vector4f *offset = Vector3::FromSpherical(&delta, spherical.x, spherical.y, spherical.z);
    __m128 origin = _mm_load_ps(&centre.x);
    __m128 oldPosition = _mm_add_ps(_mm_load_ps(&offset->x), origin);
    float target = record->zoomTarget;
    float difference = fabs(zoom - target);
    if (!(difference < Math::EPSILON) && !snapZoom)
    {
        float accel = s_zoomEaseAcceleration * difference * dt;
        float speed = min(record->zoomSpeed + accel, s_zoomEaseMaxSpeed);
        record->zoomSpeed = speed;
        float step = min(speed * dt, difference);
        if (target < zoom)
            step = step * -1.0;
        zoom += step;
    }
    else
    {
        snapZoom = false;
        zoom = target;
        record->zoomSpeed = 0.0f;
    }
    switch (orbitBlendMode)
    {
    case 0:
        targetSpherical.x = GetOrbitRadius(record);
        break;
    case 1: {
        Vector3 close = OrbitCloseOffset(record);
        Math::Vector4f farOffset;
        OrbitFarOffset(&farOffset);
        float z = zoom;
        delta.x = close.x * z;
        delta.y = close.y * z;
        delta.z = close.z * z;
        float inv = 1.0f - zoom;
        Math::Vector4f farScaled(farOffset.x * inv, farOffset.y * inv, farOffset.z * inv);
        targetSpherical.v = _mm_add_ps(farScaled.v, delta.v);
        break;
    }
    }
    if (trailCountdown >= 0.0f)
    {
        trailCountdown -= dt;
        if (trailCountdown < 0.0f)
            trailing = true;
    }
    if (trailing == 1)
    {
        delta.v = _mm_sub_ps(oldPosition, origin);
        targetSpherical.y = atan2(delta.y, delta.x);
        newYaw = targetSpherical.y;
    }
    else
    {
        targetSpherical.y = newYaw;
    }
    const Math::Vector4f *finalOffset =
        Vector3::FromSpherical(&delta, targetSpherical.x, targetSpherical.y, targetSpherical.z);
    _mm_store_ps(&rawPosition.x, _mm_add_ps(_mm_load_ps(&finalOffset->x), centre.v));
    measuredYaw = newMeasuredYaw;
    yaw = newYaw;
    measuredPitch = newMeasuredPitch;
    record->farSpherical.z = targetSpherical.z;
    return false;
}

// From src/Camera/0x006C3010_CameraRig_UpdateLookAt.cpp
// FUNCTION: 0x006C3010
bool CameraRig::UpdateLookAt(float dt, CameraRigBehaviour *record)
{
    __m128 base;
    {
        unsigned int id = record->objectId;
        CCObject *obj = FindObject(id);
        if (obj != 0)
            base = obj->position.v;
        else
            base = record->startOrFocus.v;
    }
    __declspec(align(16)) Vector3 diff;
    __declspec(align(16)) Vector3 dir;
    _mm_store_ps(&diff.x, _mm_sub_ps(_mm_add_ps(record->targetOrOffset.v, base), rawPosition.v));
    Vector3::Normalized(&dir, &diff);
    Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(dir), Vector3::Elevation(&dir), 0.0f);
    q.Normalize();
    orientation = q;
    return false;
}

// From src/Camera/0x006C30D0_CameraRig_SetOrbit.cpp
// FUNCTION: 0x006C30D0
bool CameraRig::SetOrbit(const Math::Vector4f *offset, float closeRadius, float farRadius, float closePitch,
                         const Math::Vector4f *focus)
{
    bool ok = false;
    CameraRigBehaviour *beh = FindBehaviour(BehaviourOrbit, 0);
    if (beh != 0)
    {
        _mm_store_ps(&beh->targetOrOffset.x, offset->v);
        beh->farSpherical.x = farRadius;
        beh->closeSpherical.x = closeRadius;
        beh->closeSpherical.z = closePitch;
        if (focus)
        {
            _mm_store_ps(&beh->focus.x, focus->v);
        }
        ok = true;
    }
    orbitFarRadius = farRadius;
    return ok;
}

// FUNCTION: 0x006C3130
bool CameraRig::SetLookAt(const Math::Vector4f *position, const Math::Vector4f *target)
{
    bool ok = false;
    CameraRigBehaviour *b = FindBehaviour(BehaviourLookAt, 1);
    if (b != 0)
    {
        b->targetOrOffset.v = position->v;
        if (target != 0)
        {
            b->startOrFocus.v = target->v;
        }
        ok = true;
    }
    return ok;
}

// From src/Camera/0x006C3180_CameraRig_UpdateTacticalCollision.cpp
// FUNCTION: 0x006C3180
void CameraRig::UpdateTacticalCollision()
{
    if (!IsSphereClear(&rawPosition, false))
    {
        FlagControllerBlocked();
    }
}

// From src/Camera/0x006C31A0_CameraRig_GetOrbitCentre.cpp
// FUNCTION: 0x006C31A0
Math::Vector4f *CameraRig::GetOrbitCentre(Math::Vector4f *out)
{
    out->x = 0.0f;
    out->y = 0.0f;
    out->z = 0.0f;
    CameraRigBehaviour *record = FindBehaviour(BehaviourOrbit, 0);
    if (record != 0)
    {
        Math::Vector4f centre;
        out->v = GetBehaviourCentre(&centre, record)->v;
    }
    return out;
}

// FUNCTION: 0x006C31F0
Math::Vector4f *CameraRig::GetOrbitDirection(Math::Vector4f *out)
{
    Math::Vector4f v;
    Math::Vector4f *p = GetOrbitCentre(&v);
    __m128 r = rawPosition.v;
    __m128 c = p->v;
    v.v = _mm_sub_ps(c, r);
    Vector3::Normalized(out, &v);
    return out;
}

// From src/Camera/0x006C3240_CameraRig_IsPositionBlending.cpp
// FUNCTION: 0x006C3240
bool CameraRig::IsPositionBlending()
{
    return HasBehaviour(BehaviourPositionBlend, 0);
}

// From src/Camera/0x006C3250_CameraRig_HasLookAt.cpp
// FUNCTION: 0x006C3250
bool CameraRig::HasLookAt()
{
    return HasBehaviour(BehaviourLookAt, 1);
}

// From src/Camera/0x006C3260_CameraRig_HasOrbit.cpp
// FUNCTION: 0x006C3260
bool CameraRig::HasOrbit()
{
    return HasBehaviour(BehaviourOrbit, 0);
}

// From src/Camera/0x006C3270_CameraRig_GetOrbitPlace.cpp
// FUNCTION: 0x006C3270
Math::Vector4f *CameraRig::GetOrbitPlace(Math::Vector4f *out)
{
    Math::Vector4f spherical;
    Math::Vector4f offset;
    Math::Vector4f centre;
    const Math::Vector4f *farOffset = OrbitFarOffset(&spherical);
    const Math::Vector4f *positionOffset = Vector3::FromSphericalVector(&offset, farOffset);
    const Math::Vector4f *origin = GetOrbitCentre(&centre);
    out->v = _mm_add_ps(_mm_load_ps(&positionOffset->x), origin->v);
    return out;
}

static inline float LengthSquaredXYZ(const Math::Vector4f &v)
{
    return v.x * v.x + v.y * v.y + v.z * v.z;
}

static inline float PullInLength(__m128 v, Math::Vector4f &t)
{
    t.v = v;
    return sqrtf(LengthSquaredXYZ(t));
}

static inline void ScaleYZ(Math::Vector4f &dst, const Math::Vector4f &src, float s)
{
    dst.y = src.y * s;
    dst.z = s * src.z;
}

// From src/Camera/0x006C32C0_CameraRig_ApplyPullInHit.cpp
// FUNCTION: 0x006C32C0
void CameraRig::ApplyPullInHit(const Math::Vector4f *hitPosition, float dt)
{
    static float s_pullInRate = 15.0f;
    Math::Vector4f delta;
    Math::Vector4f offset;
    Math::Vector4f direction;
    Math::Vector4f centre;
    float wantedDistance = PullInLength(_mm_sub_ps(hitPosition->v, rawPosition.v), delta);

    GetOrbitCentre(&centre);
    offset.v = _mm_sub_ps(centre.v, rawPosition.v);
    float maxDistance = (0.0 < PullInLength(offset.v, delta) - 0.25) ? PullInLength(offset.v, delta) - 0.25 : 0.0;
    wantedDistance = wantedDistance < maxDistance ? wantedDistance : maxDistance;

    GetOrbitDirection(&direction);

    delta.x = direction.x * wantedDistance;
    ScaleYZ(delta, direction, wantedDistance);
    delta.v = _mm_sub_ps(_mm_add_ps(delta.v, rawPosition.v), finalPosition.v);
    float distanceSquared = LengthSquaredXYZ(delta);
    if (distanceSquared > Math::EPSILON)
    {
        Vector3::Normalized(&offset, &delta);
        orientation.GetYAxis(&delta);
        const float dot = offset.x * delta.x + offset.y * delta.y + offset.z * delta.z;
        if (dot < 0.0f)
        {
            return;
        }
    }
    if (fabs(wantedDistance - pullIn) > Math::EPSILON && pullIn < wantedDistance)
    {
        volatile float step = s_pullInRate * dt;
        double nextDistance = pullIn + step;
        float limitedDistance = (nextDistance < wantedDistance) ? nextDistance : wantedDistance;
        pullIn = limitedDistance;

        const float factor = pullIn;
        offset.x = factor * direction.x;
        ScaleYZ(offset, direction, factor);
        offset.v = _mm_add_ps(offset.v, rawPosition.v);
        World *world = g_clientExoApp->world;
        if (world == 0 || world->IsRayClear(&offset.x, &centre.x, kCameraCollisionMask, 0.0f))
        {
            pullInReleaseSpeed = 0.0f;
            return;
        }
    }
    pullIn = wantedDistance;
    pullInReleaseSpeed = 0.0f;
}

// From src/Camera/0x006C35A0_CameraRig_ReleasePullIn.cpp
// FUNCTION: 0x006C35A0
void CameraRig::ReleasePullIn(float dt)
{
    static float s_releaseSpeedRate = 10.0f;
    static volatile float s_releaseRateMode2Scale = 30.0f;
    static float s_releaseSpeedMax = 15.0f;
    if (!pullInReleaseAllowed)
    {
        return;
    }

    if (pullIn > Math::EPSILON)
    {
        float speed = pullInReleaseSpeed < s_releaseSpeedMax ? pullInReleaseSpeed : s_releaseSpeedMax;
        float nextPullIn = pullIn - speed * dt;
        if (!(nextPullIn > 0.0f))
        {
            nextPullIn = 0.0f;
        }
        if (collisionMode == 1 && (fabsf(nextPullIn - pullIn) > Math::EPSILON))
        {
            World *w = g_clientExoApp->world;
            if (w != 0)
            {
                Math::Vector4f direction;
                GetOrbitDirection(&direction);
                Math::Vector4f candidate;
                candidate.v = _mm_add_ps(rawPosition.v, Vector3::Scale3(direction, nextPullIn).v);
                World::RaycastHit hit;
                if (w->SweepCapsuleNearest(&hit, &finalPosition, &candidate, 0.25f, kCameraCollisionMask, 0))
                {
                    pullInReleaseSpeed = 0.0f;
                    return;
                }
            }
        }
        pullIn = nextPullIn;
        float acceleration = s_releaseSpeedRate;
        if (collisionMode == 2)
        {
            acceleration = s_releaseRateMode2Scale * acceleration;
        }
        pullInReleaseSpeed = acceleration * dt + pullInReleaseSpeed;
        return;
    }
    ClearPullIn();
}

// From src/Camera/0x006C3710_CameraRig_UpdatePullIn.cpp
// FUNCTION: 0x006C3710
void CameraRig::UpdatePullIn(float dt)
{
    CameraRigBehaviour *behaviour = FindBehaviour(BehaviourOrbit, 0);
    if (behaviour != 0)
    {
        Math::Vector4f centre;
        GetBehaviourCentre(&centre, behaviour);
        World *w = g_clientExoApp->world;
        if (w != 0)
        {
            World::RaycastHit hit;
            bool hitSomething = w->SweepCapsuleNearest(&hit, &centre, &rawPosition, 0.25f, kCameraCollisionMask, 0);
            if (hitSomething)
            {
                ApplyPullInHit(&hit.position, dt);
            }
        }
    }
}

// FUNCTION: 0x006C37A0
bool CameraRig::IsFadedObject(const unsigned int &id)
{
    NearFadeEntries &entries = nearFadeTargets.entries;
    NearFadeEntries::iterator end = entries.end();
    return entries.find(id) != end;
}

// FUNCTION: 0x006C37F0 ChunkPool<CameraRigBehaviour>::Release

// FUNCTION: 0x006C3910 ChunkPool<CameraRigBehaviour>::ReleaseAll

// From src/Camera/0x006C3960_CameraRig_RemoveBehaviour.cpp
// FUNCTION: 0x006C3960
void CameraRig::RemoveBehaviour(int kind, int key)
{
    for (unsigned int index = 0; index < behaviours.size(); index++)
    {
        if (behaviours[index]->key == key)
        {
            if (behaviours[index]->kind == kind)
            {
                CameraRigBehaviour *behaviour = behaviours[index];
                behaviours.RemoveAt(index);
                behaviourPool.Release(&behaviour);
            }
        }
    }
}

// FUNCTION: 0x006C3A30 ChunkPool<CameraRigBehaviour>::~ChunkPool

// FUNCTION: 0x006C3AE0 ChunkPool<CameraRigBehaviour>::Grow

// FUNCTION: 0x006C3B90 ChunkPool<CameraRigBehaviour>::Acquire

// From src/Camera/0x006C3C80_CameraRig_SetNearFadeTarget.cpp
// FUNCTION: 0x006C3C80
void CameraRig::SetNearFadeTarget(float target, unsigned int objectId)
{
    if (objectId != ~0u)
    {
        nearFadeTargets.entries[objectId] = target;
        return;
    }
    Map<unsigned int, float>::Iterator i;
    for (nearFadeTargets.Begin(i); i.valid; nearFadeTargets.Next(i))
    {
        objectId = nearFadeTargets.Key(i);
        nearFadeTargets.entries[objectId] = target;
    }
}

// From src/Camera/0x006C3D60_CameraRig_ReleaseAllBehaviours.cpp
// FUNCTION: 0x006C3D60
void CameraRig::ReleaseAllBehaviours()
{
    ECBase::ECDynArray<CameraRigBehaviour *> *arr = &behaviours;
    unsigned count = arr->size();
    for (unsigned i = 0; i < count; ++i)
    {
        behaviourPool.Release(&(*arr)[i]);
    }
    arr->Clear(false);
}

// FUNCTION: 0x006C3DD0 ChunkPool<CameraRigBehaviour>::ChunkPool

// FUNCTION: 0x006C3E60 ChunkPool<CameraRigBehaviour>::AcquireAndInit

// FUNCTION: 0x006C3E80
CameraRig::CameraRig()
    : unk60(0.0f, 0.0f, 0.0f), finalPosition(0.0f, 0.0f, 0.0f), rawPosition(0.0f, 0.0f, 0.0f),
      orientation(0.0f, 0.0f, 0.0f, 1.0f), nearFadeTargets(0.0f), behaviourPool(0x20), behaviours(0)
{
    CameraRigShake *s = new CameraRigShake;
    if (s != 0)
    {
        s->frequencyX = 0.0f;
        s->frequencyY = 0.0f;
        s->amplitudeX = 0.0f;
        s->amplitudeY = 0.0f;
        s->elapsed = 0.0f;
        s->length = 0.0f;
        s->offset.x = 0.0f;
        s->offset.y = 0.0f;
        s->offset.z = 0.0f;
    }
    else
    {
        s = 0;
    }
    pitchMax = s_defaultLimits[0];
    shake = s;
    orbitObjectId = (ObjectId)-1;
    pitchMin = s_defaultLimits[1];
    unk10 = s_defaultLimits[2];
    unk14 = s_defaultLimits[3];
    _mm_store_ps(&finalPosition.x, Math::Vector4f(0.0f, 0.0f, 0.0f).v);
    _mm_store_ps(&rawPosition.x, Math::Vector4f(0.0f, 0.0f, 0.0f).v);
    _mm_store_ps(&unk60.x, Math::Vector4f(0.0f, 0.0f, 0.0f).v);
    orientation = Quaternion(0.0f, 0.0f, 0.0f, 1.0f);
    float fov = 60.0f;
    trailing = 0;
    fieldOfViewDegrees = fov;
    cutscenePlayer = 0;
    collisionMode = 0;
    trailCountdown = -1.0f;
    pullInReleaseAllowed = 1;
    measuredYaw = 0.0f;
    measuredPitch = 1.5707964f;
    zoom = 0.0f;
    measuredRadius = 0.0f;
    pitchRate = 0.0f;
    yawRate = 0.0f;
    ClearPullIn();
    orbitBlendMode = 0;
    orbitFarRadius = 1.0f;
    unk2C = 1;
    pitchKept = 0.0f;
}

// From src/Camera/0x006C4070_CameraRig_CameraRig.cpp
// FUNCTION: 0x006C4070
CameraRig::~CameraRig()
{
    if (shake != 0)
    {
        delete shake;
    }
    shake = 0;
    ReleaseAllBehaviours();
}

static inline float ApproachFadeTarget(float current, float target, float step)
{
    if (target < current)
        return target < current - step ? current - step : target;
    return target > current + step ? current + step : target;
}

// FUNCTION: 0x006C4130
void CameraRig::FadeNearbyObjects(float dt)
{
    static float s_nearFadeTargetAlpha = 0.05f;
    static float s_nearFadeRate = 5.0f;
    SetNearFadeTarget(1.0f, ~0u);
    int mode = g_clientExoApp->GetGameMode();
    if (mode != 6 && mode != 4 && mode != 5)
    {
        World *world = g_clientExoApp->world;
        ECBase::ECDynArray<Math::CollisionOutputParameter> hits(0);
        world->OverlapSphere(&hits, &finalPosition.x, 0.25f, 2);
        for (unsigned i = 0; i < hits.size(); ++i)
        {
            Math::CollisionOutputParameter *hit = i < hits.size() ? &hits.ElementAt(i) : 0;
            SetNearFadeTarget(s_nearFadeTargetAlpha, hit->objectId);
        }
    }
    float step = s_nearFadeRate * dt;
    Map<unsigned, float>::Iterator it;
    for (nearFadeTargets.Begin(it); it.valid;)
    {
        unsigned id = nearFadeTargets.Key(it);
        float current = GetObjectFade(id);
        float target = nearFadeTargets.Value(it);
        target = ApproachFadeTarget(current, target, step);
        SetObjectFade(target, id);
        nearFadeTargets.Next(it);
        if (target == 1.0f)
            nearFadeTargets.entries.erase(id);
    }
}

// From src/Camera/0x006C4410_CameraRig_ClearBehaviours.cpp
// FUNCTION: 0x006C4410
void CameraRig::ClearBehaviours()
{
    ReleaseAllBehaviours();
    pitchRate = 0.0f;
    yawRate = 0.0f;
    zoom = 0.0f;
    measuredRadius = 0.0f;
}

// FUNCTION: 0x006C4430
unsigned int CameraRig::AddBehaviour(int kind, int key)
{
    static const unsigned int s_behaviourChannelMasks[6] = {1, 2, 3, 2, 7, 4};
    ChunkPool<CameraRigBehaviour> *pool = &behaviourPool;
    CameraRigBehaviour *acquired = pool->AcquireAndInit();
    acquired->kind = kind;

    unsigned int index = 0;
    CameraRigBehaviour *const rec = acquired;
    rec->key = key;
    for (; index < behaviours.size(); ++index)
    {
        if (behaviours[index]->key == key)
        {
            if (s_behaviourChannelMasks[behaviours[index]->kind] & s_behaviourChannelMasks[kind])
            {
                CameraRigBehaviour *removed = behaviours[index];
                behaviours.RemoveAt(index);
                pool->Release(&removed);
            }
            behaviours.InsertAt(rec, index);
            return index;
        }

        if (behaviours[index]->key > key)
        {
            behaviours.InsertAt(rec, index);
            return index;
        }
    }

    behaviours.push_back(rec);
    return behaviours.size() - 1;
}

// FUNCTION: 0x006C45F0
void CameraRig::SetPosition(const Math::Vector4f *p, float seconds, int easeKind)
{
    Math::Vector4f diff;
    diff.v = _mm_sub_ps(p->v, finalPosition.v);
    if (seconds == 0.0f || sqrtf((diff.x * diff.x + diff.y * diff.y) + diff.z * diff.z) < Math::EPSILON)
    {
        finalPosition.v = p->v;
        return;
    }
    unsigned i = AddBehaviour(BehaviourPositionBlend, 0);
    behaviours[i]->blendProgress = 0.0f;
    behaviours[i]->blendDuration = seconds;
    behaviours[i]->targetOrOffset.v = p->v;
    behaviours[i]->startOrFocus.v = finalPosition.v;
    behaviours[i]->easeKind = easeKind;
}

// FUNCTION: 0x006C4790
void CameraRig::StartOrbit(unsigned id, Math::Vector4f *offset, float closeRadius, float farRadius, float closePitch,
                           Math::Vector4f *focus)
{
    orbitObjectId = id;
    if (id == 0xffffffff && focus == 0)
    {
        RemoveBehaviour(BehaviourOrbit, 0);
        return;
    }
    unsigned idx = AddBehaviour(BehaviourOrbit, 0);
    behaviours[idx]->objectId = id;
    Math::Vector4f farOffset(farRadius, measuredYaw, measuredPitch);
    behaviours[idx]->targetOrOffset.v = offset->v;
    behaviours[idx]->startOrFocus.v = Math::Vector4f(0.0f, 0.0f, 0.0f).v;
    behaviours[idx]->farSpherical.v = farOffset.v;
    behaviours[idx]->yawVelocity = 0.0f;
    behaviours[idx]->pitchVelocity = 0.0f;
    behaviours[idx]->zoomTarget = zoom;
    behaviours[idx]->zoomSpeed = 0.0f;
    Math::Vector4f closeOffset(closeRadius, 0.0f, closePitch);
    behaviours[idx]->closeSpherical.v = closeOffset.v;
    if (focus != 0)
    {
        behaviours[idx]->focus.v = focus->v;
    }
    orbitFarRadius = farRadius;
    pitchKept = measuredPitch;
    yaw = measuredYaw;
}

// FUNCTION: 0x006C4A00
void CameraRig::StartLookAt(unsigned int objectId, const Math::Vector4f *offset, const Math::Vector4f *focus)
{
    if (objectId == 0xffffffff && focus == 0)
    {
        RemoveBehaviour(BehaviourLookAt, 1);
        return;
    }
    unsigned int idx = AddBehaviour(BehaviourLookAt, 1);
    behaviours[idx]->objectId = objectId;
    behaviours[idx]->targetOrOffset.v = offset->v;
    if (focus != 0)
    {
        behaviours[idx]->startOrFocus.v = focus->v;
    }
}

// From src/Camera/0x006C4AF0_CameraRig_SetCutscenePlayer.cpp
// FUNCTION: 0x006C4AF0
void CameraRig::SetCutscenePlayer(CutscenePlayer *player)
{
    cutscenePlayer = player;
    AddBehaviour(BehaviourCutsceneCamera, 0);
    SetCollisionMode(0, true);
}

// FUNCTION: 0x006C4B20
void CameraRig::SetFOV(float fov, float seconds, int easeKind)
{
    if (seconds == 0.0f)
    {
        fieldOfViewDegrees = fov;
        RemoveBehaviour(BehaviourScalarBlend, 3);
        return;
    }
    unsigned i = AddBehaviour(BehaviourScalarBlend, 3);
    behaviours[i]->easeKind = easeKind;
    behaviours[i]->blendProgress = 0.0f;
    behaviours[i]->blendDuration = seconds;
    behaviours[i]->scalarFrom = fieldOfViewDegrees;
    behaviours[i]->scalarTo = fov;
}

// FUNCTION: 0x006C4C60
void CameraRig::Update(float dtSeconds)
{
    static float s_maxStep = 0.14999999f;
    if (!(dtSeconds < s_maxStep))
    {
        dtSeconds = s_maxStep;
    }
    const double step = 0.015f;

    rawPosition.v = finalPosition.v;
    bool completed = false;
    int stepQuotient = static_cast<int>(dtSeconds / -step);
    float remainingSeconds = dtSeconds;
    if (0 < 1 - stepQuotient)
    {
        ECBase::ECDynArray<CameraRigBehaviour *> *list = &behaviours;
        int stepsLeft = 1 - stepQuotient;
        do
        {
            float stepSeconds;
            if (remainingSeconds < step)
                stepSeconds = remainingSeconds;
            else
                stepSeconds = step;
            for (unsigned index = 0; index < list->InlineSize(); ++index)
            {
                CameraRigBehaviour *behaviour = behaviours[index];
                switch (behaviour->kind)
                {
                case BehaviourPositionBlend:
                    completed = UpdatePositionBlend(stepSeconds, behaviour);
                    break;
                case BehaviourRotationBlend:
                    completed = UpdateRotationBlend(stepSeconds, behaviour);
                    break;
                case BehaviourOrbit:
                    completed = UpdateOrbit(stepSeconds, behaviour);
                    break;
                case BehaviourLookAt:
                    completed = UpdateLookAt(stepSeconds, behaviour);
                    break;
                case BehaviourCutsceneCamera:
                    completed = UpdateCutsceneCamera(stepSeconds, behaviour);
                    break;
                case BehaviourScalarBlend:
                    completed = UpdateScalarBlend(stepSeconds, behaviour);
                }
                if (completed)
                {
                    behaviourPool.Release(&behaviour);
                    behaviours.RemoveAt(index);
                    --index;
                }
            }
            --stepsLeft;
            remainingSeconds = remainingSeconds - step;
        } while (stepsLeft != 0);
    }
    switch (collisionMode)
    {
    case 1:
        UpdatePullIn(dtSeconds);
        break;
    case 3:
        UpdateTacticalCollision();
        break;
    }
    float pull = pullIn;
    Math::Vector4f orbitDirection;
    const Math::Vector4f *direction = GetOrbitDirection(&orbitDirection);
    Math::Vector4f off;
    off.x = direction->x * pull;
    off.y = direction->y * pull;
    off.z = direction->z * pull;
    finalPosition.v = _mm_add_ps(_mm_load_ps(&rawPosition.x), off.v);
    FadeNearbyObjects(dtSeconds);
    ReleasePullIn(dtSeconds);
    yawRate = 0.0f;
    pitchRate = 0.0f;
    shake->Update(dtSeconds);
}

// FUNCTION: 0x006C4EC0
void CameraRig::SetOrientation(Quaternion *q, float seconds, bool amountIsDuration)
{
    unsigned int i = AddBehaviour(BehaviourRotationBlend, 0);
    behaviours[i]->targetOrientation = *q;
    behaviours[i]->rotationAmount = seconds;
    behaviours[i]->amountIsDuration = amountIsDuration;
    behaviours[i]->startOrientation = orientation;
    if (seconds == 0.0f)
    {
        Update(0.0f);
        return;
    }
    behaviours[i]->rotationProgress = 0.0f;
    float duration = 0.0f;
    if (!amountIsDuration)
    {
        float c = min(Math::VectorUA4f::Dot4(&orientation.x, &q->x), 1.0f);
        duration = acosf(c) * 57.29582595825195f;
    }
    behaviours[i]->rotationAngle = duration;
}
