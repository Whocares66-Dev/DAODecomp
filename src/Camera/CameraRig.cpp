// The original translation unit of the object 0x006C21C0..0x006C50B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "CameraRig.h"
#include "Math/MathEpsilon.h"
#include "Angle.h"
#include "CameraControllerExplore.h"
#include "CameraRigShake.h"
#include "CClientExoApp.h"
#include "CutscenePlayer.h"
#include "GameModeController.h"
#include "Math/CollisionOutputParameter.h"
#include "Math/VectorUA4f.h"
#include "World.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

namespace ECBase
{
template <> __forceinline void ECDynArrayResizeDefault(std::vector<Math::CollisionOutputParameter> &v, unsigned int n)
{
    v.resize(n);
}

} // namespace ECBase

#pragma comment(                                                                                                       \
    linker,                                                                                                            \
    "/alternatename:?RemoveAt@?$ECDynArray@QAVCameraRigBehaviour@@@ECBase@@QAEXI@Z=?RemoveAt@?$ECDynArray@I@ECBase@@QAEXI@Z")

namespace Math
{
float __cdecl SineEaseLookup(float t);

}

// These template members are called out of line in the executable.
typedef Map<unsigned int, float>::Tree NearFadeEntries;

template <> std::vector<void *>::size_type std::vector<void *>::size() const;
template __declspec(noinline) void std::vector<CameraRigBehaviour *>::resize(size_type);

extern const float g_defaultFieldOfView = 1.5707964f;

extern const float DAT_00AE2E00;

// CameraRig constants in .rdata (0x00B107E8, 0x00B10800..0x00B10807; s_defaultLimits and 1e-6f are already emitted).
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kCameraRigSubstepSeconds = 0.015f; // 0x00B107E8
const float CameraRig::s_defaultLimits[4] = {3.1241369247436523f, 0.017453279346227646f, 10.0f, 5.0f};
extern const float kCameraRigPi = 3.1415927f; // 0x00B10800
extern const float kCameraRigZero = 0.0f;     // 0x00B10804

static __forceinline float ZeroRawPos(float *raw)
{
    raw[0] = 0.0f;
    raw[1] = 0.0f;
    raw[2] = 0.0f;
    return 0.0f;
}

static __forceinline Math::Vector4f &CopyPosition(Math::Vector4f &dest, const Math::Vector4f &source)
{
    dest.v = source.v;
    return dest;
}

static __forceinline CameraRigBehaviour *&BehaviourAt(ECBase::ECDynArray<CameraRigBehaviour *> &list,
                                                      unsigned int index)
{
    if (index < list.size())
    {
        return list.ElementAt(index);
    }
    return ECBase::ECDynArray<CameraRigBehaviour *>::s_default;
}

static __forceinline Quaternion &AssignQuaternion(Quaternion &dst, const Quaternion &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
    dst.w = src.w;
    return dst;
}

// FUNCTION: 0x00616C40 ECBase::ECDynArray<CameraRigBehaviour*>::operator[]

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
    if ((unsigned)b->easeOrObject <= 3)
    {
        b->progress = dt / b->duration + b->progress;
    }
    if (b->duration != 0.0f && !(b->progress >= 1.0f))
    {
        float f = b->progress;
        switch (b->easeOrObject)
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
        fieldOfViewDegrees = (b->toValue - b->fromValue) * f + b->fromValue;
        return false;
    }
    fieldOfViewDegrees = b->toValue;
    return true;
}

// From src/Camera/0x006C2320_CameraRig_GetCutsceneCameraView.cpp
// FUNCTION: 0x006C2320
bool CameraRig::GetCutsceneCameraView(void *outPosition, void *outOrientation, float *outFov)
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
    return orbitRecord->closeRadius * zoom + (1.0f - zoom) * orbitRecord->farRadius;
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
void *CameraRig::GetShakeOffset()
{
    return &shake->offset;
}

// From src/Camera/0x006C23F0_CameraRigBehaviour_CameraRigBehaviour.cpp
// FUNCTION: 0x006C23F0
inline CameraRigBehaviour::CameraRigBehaviour()
{
    targetOrOffset.x = 0.0f;
    targetOrOffset.y = 0.0f;
    targetOrOffset.z = 0.0f;
    startOrFocus.x = 0.0f;
    startOrFocus.y = 0.0f;
    startOrFocus.z = 0.0f;
    farRadius = 0.0f;
    yaw = 0.0f;
    pitch = 0.0f;
    closeRadius = 0.0f;
    unk44 = 0.0f;
    closePitch = 0.0f;
    focus.x = 0.0f;
    focus.y = 0.0f;
    focus.z = 0.0f;
    targetOrientation.x = 0.0f;
    targetOrientation.y = 0.0f;
    targetOrientation.z = 0.0f;
    targetOrientation.w = 1.0f;
    startOrientation.w = 1.0f;
    startOrientation.x = 0.0f;
    startOrientation.y = 0.0f;
    startOrientation.z = 0.0f;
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
            __declspec(align(16)) float z[4];
            z[0] = 0.0f;
            z[1] = 0.0f;
            z[2] = 0.0f;
            *(__m128 *)&offset = *(__m128 *)z;
        }
        else
        {
            double d = 1.0 - ratio;
            float ang = frequencyX * ratio;
            float s = (float)sin((double)ang);
            float ax = (float)(amplitudeX * d);
            offset.x = s * ax;
            float cang = frequencyY * ratio;
            float c = (float)cos((double)cang);
            float ay = (float)(amplitudeY * d);
            offset.y = c * ay;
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
    unsigned mode = b->easeOrObject;
    if (mode <= 3)
    {
        b->progress = dt / b->duration + b->progress;
    }
    if (b->progress >= 1.0f)
    {
        rawPosition.v = b->targetOrOffset.v;
        return true;
    }
    float local = b->progress;
    switch (mode)
    {
    case 1:
        local = Math::SineEaseLookup(local);
        break;
    case 2: {
        double s = Math::SineEaseLookup(local);
        local = (float)(local * 0.5 + s * 0.5);
        break;
    }
    case 3: {
        double s = Math::SineEaseLookup((float)(local * 0.5 + 0.5));
        local = (float)((s - 0.5) + (s - 0.5));
        break;
    }
    }
    int out[4];
    rawPosition.v = *(__m128 *)Vector3::Lerp((float *)out, &b->startOrFocus.x, &b->targetOrOffset.x, local);
    return false;
}

struct RawQuat
{
    float x, y, z, w;
    __forceinline Quaternion *AsQuat()
    {
        return reinterpret_cast<Quaternion *>(this);
    }
};

// FUNCTION: 0x006C2680
bool CameraRig::UpdateRotationBlend(float dt, CameraRigBehaviour *src)
{
    bool reverse = src->easeOrObject != 0;
    RawQuat from;
    from.x = src->targetOrientation.x;
    from.y = src->targetOrientation.y;
    from.z = src->targetOrientation.z;
    from.w = src->targetOrientation.w;
    RawQuat to;
    to.x = src->startOrientation.x;
    to.y = src->startOrientation.y;
    to.z = src->startOrientation.z;
    to.w = src->startOrientation.w;
    float t = src->progress;
    float prev = src->fromValue;
    if (t == 0.0f)
    {
        orientation.x = from.x;
        orientation.y = from.y;
        orientation.z = from.z;
        orientation.w = from.w;
        return true;
    }
    if (reverse == true)
    {
        prev += dt / t;
    }
    else
    {
        prev += t * dt / src->duration;
    }
    src->fromValue = prev;
    if (prev >= 1.0f)
    {
        orientation.x = from.x;
        orientation.y = from.y;
        orientation.z = from.z;
        orientation.w = from.w;
        return true;
    }
    prev = Math::SineEaseLookup(prev);
    RawQuat out;
    Quaternion *r = Quaternion::Slerp(out.AsQuat(), to.AsQuat(), from.AsQuat(), prev);
    orientation.x = r->x;
    orientation.y = r->y;
    orientation.z = r->z;
    orientation.w = r->w;
    return false;
}

// From src/Camera/0x006C27B0_CameraRig_UpdateCutsceneCamera.cpp
// FUNCTION: 0x006C27B0
bool CameraRig::UpdateCutsceneCamera(float dt, void *record)
{
    float fov;
    __declspec(align(16)) float orient[4];
    __declspec(align(16)) float position[4];
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    orient[0] = 0.0f;
    orient[1] = 0.0f;
    orient[2] = 0.0f;
    orient[3] = 1.0f;
    if (GetCutsceneCameraView(position, orient, &fov))
    {
        __m128 &p = *reinterpret_cast<__m128 *>(position);
        rawPosition.v = p;
        _mm_store_ps((float *)&finalPosition, p);
        orientation.x = orient[0];
        orientation.y = orient[1];
        orientation.z = orient[2];
        orientation.w = orient[3];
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
bool CameraRig::IsSphereClear(void *position, bool wide)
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
        World::HitResult hit;
        result = world->OverlapSphereNearest(&hit, position, radius, 0x1024);
    }
    return result == false;
}

// From src/Camera/0x006C2930_CameraRig_FlagControllerBlocked.cpp
// FUNCTION: 0x006C2930
void CameraRig::FlagControllerBlocked()
{
    CameraControllerExplore *pCVar1 = g_clientExoApp->gameModeController->cameraController;
    if (pCVar1 != 0)
    {
        pCVar1->blocked = 1;
    }
}

// From src/Camera/0x006C2950_CameraRig_GetBehaviourCentre.cpp
// FUNCTION: 0x006C2950
void *CameraRig::GetBehaviourCentre(float *out, void *record)
{
    CameraRigBehaviour *r = static_cast<CameraRigBehaviour *>(record);
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    CCObject *object = FindObject(r->easeOrObject);
    if (object != 0)
    {
        *(__m128 *)out = object->position.v;
    }
    else
    {
        *(__m128 *)out = r->focus.v;
    }
    *(__m128 *)out = _mm_add_ps(*(__m128 *)out, r->targetOrOffset.v);
    return out;
}

// From src/Camera/0x006C29B0_CameraRig_OrbitCloseOffset.cpp
// FUNCTION: 0x006C29B0
Vector3 CameraRig::OrbitCloseOffset(const CameraRigBehaviour *src)
{
    Vector3 r;
    r.x = src->closeRadius;
    r.y = measuredYaw;
    r.z = src->closePitch;
    return r;
}

// From src/Camera/0x006C29D0_CameraRig_OrbitFarOffset.cpp
// FUNCTION: 0x006C29D0
void *CameraRig::OrbitFarOffset(void *__restrict out)
{
    float *o = (float *)out;
    o[0] = this->orbitFarRadius;
    o[1] = this->measuredYaw;
    o[2] = this->pitchKept;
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
bool CameraRig::SetPositionTarget(const __m128 *position)
{
    CameraRigBehaviour *b = FindBehaviour(0, 0);
    if (b != 0)
    {
        b->targetOrOffset.v = *position;
        return true;
    }
    return false;
}

// From src/Camera/0x006C2B90_CameraRig_SetYaw.cpp
// FUNCTION: 0x006C2B90
void CameraRig::SetYaw(float value)
{
    CameraRigBehaviour *b = FindBehaviour(2, 0);
    if (b != 0)
    {
        b->yaw = value;
    }
    measuredYaw = value;
    yaw = value;
}

// From src/Camera/0x006C2BC0_CameraRig_SetPitch.cpp
// FUNCTION: 0x006C2BC0
void CameraRig::SetPitch(float pitch)
{
    CameraRigBehaviour *b = FindBehaviour(2, 0);
    if (b != 0)
    {
        b->pitch = pitch;
    }
    measuredPitch = pitch;
    pitchKept = pitch;
}

// From src/Camera/0x006C2BF0_CameraRig_SetZoom.cpp
// FUNCTION: 0x006C2BF0
void CameraRig::SetZoom(float value)
{
    CameraRigBehaviour *behaviour = FindBehaviour(2, 0);
    if (behaviour != 0)
    {
        behaviour->fromValue = value;
        return;
    }
    zoom = value;
}

// FUNCTION: 0x006C2C20
bool CameraRig::UpdateOrbit(float dt, CameraRigBehaviour *record)
{
    static float s_zoomEaseMaxSpeed = 2.0f;
    static volatile float s_zoomEaseAcceleration = 20.0f;
    Math::Vector4f targetSpherical;
    Math::Vector4f position;
    Math::Vector4f delta;
    Math::Vector4f farOffset;
    targetSpherical.x = record->farRadius;
    targetSpherical.z = record->pitch;
    position.x = rawPosition.x;
    position.y = rawPosition.y;
    position.z = rawPosition.z;
    Math::Vector4f centre;
    GetBehaviourCentre(&centre.x, record);
    delta.v = _mm_sub_ps(position.v, centre.v);
    float yawVelocity = record->progress;
    float pitchVelocity = record->duration;
    yawVelocity = (float)(yawRate * 60.0 - yawVelocity * 20.0) * dt + yawVelocity;
    pitchVelocity = (float)(pitchRate * 60.0 - pitchVelocity * 20.0) * dt + pitchVelocity;
    float newMeasuredYaw;
    float newMeasuredPitch;
    Vector3f spherical = Vector3::ToSpherical(&delta);
    spherical.y += yawVelocity * dt;
    targetSpherical.z += pitchVelocity * dt;
#define ORBIT_MAX(a, b) ((a) > (b) ? (a) : (b))
#define ORBIT_MIN(a, b) ((a) < (b) ? (a) : (b))
    targetSpherical.z = ORBIT_MIN(ORBIT_MAX(targetSpherical.z, pitchMin), pitchMax);
    record->progress = yawVelocity;
    record->duration = pitchVelocity;
    newMeasuredYaw = spherical.y;
    float newYaw = yaw + yawVelocity * dt;
    newMeasuredPitch = spherical.z;
    measuredRadius = spherical.x;
    const Math::Vector4f *offset =
        static_cast<const Math::Vector4f *>(Vector3::FromSpherical(&delta, spherical.x, spherical.y, spherical.z));
    __m128 origin = _mm_load_ps(&centre.x);
    __m128 oldPosition = _mm_add_ps(_mm_load_ps(&offset->x), origin);
    float target = record->fromValue;
    float difference = (float)fabs(zoom - target);
    if (!(difference < Math::EPSILON) && !snapZoom)
    {
        float accel = s_zoomEaseAcceleration * difference * dt;
        float speed = ORBIT_MIN(record->toValue + accel, s_zoomEaseMaxSpeed);
        record->toValue = speed;
        float step = ORBIT_MIN(speed * dt, difference);
        if (target < zoom)
            step = step * -1.0;
        zoom += step;
    }
    else
    {
        snapZoom = false;
        zoom = target;
        record->toValue = 0.0f;
    }
    switch (orbitBlendMode)
    {
    case 0:
        targetSpherical.x = GetOrbitRadius(record);
        break;
    case 1: {
        Vector3 close = OrbitCloseOffset(record);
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
    if (trailing == true)
    {
        delta.v = _mm_sub_ps(oldPosition, origin);
        targetSpherical.y = (float)atan2(delta.y, delta.x);
        newYaw = targetSpherical.y;
    }
    else
    {
        targetSpherical.y = newYaw;
    }
    const Math::Vector4f *finalOffset = static_cast<const Math::Vector4f *>(
        Vector3::FromSpherical(&delta, targetSpherical.x, targetSpherical.y, targetSpherical.z));
    _mm_store_ps(&rawPosition.x, _mm_add_ps(_mm_load_ps(&finalOffset->x), centre.v));
    measuredYaw = newMeasuredYaw;
    yaw = newYaw;
    measuredPitch = newMeasuredPitch;
    record->pitch = targetSpherical.z;
#undef ORBIT_MIN
#undef ORBIT_MAX
    return false;
}

// From src/Camera/0x006C3010_CameraRig_UpdateLookAt.cpp
// FUNCTION: 0x006C3010
bool CameraRig::UpdateLookAt(float dt, void *record)
{
    CameraRigBehaviour *rec = static_cast<CameraRigBehaviour *>(record);
    __m128 base;
    {
        unsigned int id = rec->easeOrObject;
        CCObject *obj = FindObject(id);
        if (obj != 0)
            base = obj->position.v;
        else
            base = rec->startOrFocus.v;
    }
    __declspec(align(16)) Vector3 diff;
    __declspec(align(16)) Vector3 dir;
    _mm_store_ps((float *)&diff, _mm_sub_ps(_mm_add_ps(rec->targetOrOffset.v, base), rawPosition.v));
    Vector3::Normalized(&dir, &diff);
    Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(dir), Vector3::Elevation(&dir), 0.0f);
    q.Normalize();
    orientation.x = q.x;
    orientation.y = q.y;
    orientation.z = q.z;
    orientation.w = q.w;
    return false;
}

// From src/Camera/0x006C30D0_CameraRig_SetOrbit.cpp
// FUNCTION: 0x006C30D0
bool CameraRig::SetOrbit(const Math::Vector4f *a, float b, float c, float d, const Math::Vector4f *e)
{
    bool ok = false;
    CameraRigBehaviour *beh = FindBehaviour(2, 0);
    if (beh != 0)
    {
        CopyPosition(beh->targetOrOffset, *a);
        beh->farRadius = c;
        beh->closeRadius = b;
        beh->closePitch = d;
        if (e)
        {
            CopyPosition(beh->focus, *e);
        }
        ok = true;
    }
    orbitFarRadius = c;
    return ok;
}

// FUNCTION: 0x006C3130
bool CameraRig::SetLookAt(const __m128 *position, const __m128 *target)
{
    bool ok = false;
    CameraRigBehaviour *b = FindBehaviour(3, 1);
    if (b != 0)
    {
        b->targetOrOffset.v = *position;
        if (target != 0)
        {
            b->startOrFocus.v = *target;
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
void *CameraRig::GetOrbitCentre(void *out)
{
    float *o = (float *)out;
    o[0] = 0.0f;
    o[1] = 0.0f;
    o[2] = 0.0f;
    void *record = FindBehaviour(2, 0);
    if (record != 0)
    {
        struct Buf
        {
            int a, b, c, d;
        } local;
        void *p = GetBehaviourCentre((float *)(&local), record);
        *(__m128 *)out = *(__m128 *)p;
    }
    return out;
}

// FUNCTION: 0x006C31F0
void *CameraRig::GetOrbitDirection(void *out)
{
    Math::Float4 v;
    void *p = GetOrbitCentre(&v);
    __m128 r = rawPosition.v;
    __m128 c = *(__m128 *)p;
    *(__m128 *)&v = _mm_sub_ps(c, r);
    Vector3::Normalized(static_cast<Vector3 *>(out), reinterpret_cast<const Vector3 *>(&v));
    return out;
}

// From src/Camera/0x006C3240_CameraRig_IsPositionBlending.cpp
// FUNCTION: 0x006C3240
bool CameraRig::IsPositionBlending()
{
    return HasBehaviour(0, 0);
}

// From src/Camera/0x006C3250_CameraRig_HasLookAt.cpp
// FUNCTION: 0x006C3250
bool CameraRig::HasLookAt()
{
    return HasBehaviour(3, 1);
}

// From src/Camera/0x006C3260_CameraRig_HasOrbit.cpp
// FUNCTION: 0x006C3260
bool CameraRig::HasOrbit()
{
    return HasBehaviour(2, 0);
}

// From src/Camera/0x006C3270_CameraRig_GetOrbitPlace.cpp
// FUNCTION: 0x006C3270
float *CameraRig::GetOrbitPlace(float *out)
{
    __declspec(align(16)) struct
    {
        float x, y, z, w;
    } local40, local30, local20;
    void *v = OrbitFarOffset(&local30);
    float *p = (float *)Vector3::FromSphericalVector(&local40, v);
    float *q = (float *)GetOrbitCentre(&local20);
    *(__m128 *)out = _mm_add_ps(*(__m128 *)p, *(__m128 *)q);
    return out;
}

static __forceinline float PullInLength(__m128 v, Math::Vector4f &t)
{
    *(__m128 *)&t = v;
    return sqrtf(t.x * t.x + t.y * t.y + t.z * t.z);
}

static __forceinline void ScaleYZ(float *dst, const float *src, float s)
{
    dst[0] = src[0] * s;
    dst[1] = s * src[1];
}

// From src/Camera/0x006C32C0_CameraRig_ApplyPullInHit.cpp
// FUNCTION: 0x006C32C0
void CameraRig::ApplyPullInHit(const Math::Vector4f *hitPosition, float dt)
{
    static float s_pullInRate = 15.0f;
    __declspec(align(16)) struct
    {
        Math::Vector4f delta, offset, direction, centre;
    } vectors;
    __m128 diff = _mm_sub_ps(*(const __m128 *)hitPosition, *(__m128 *)&rawPosition);
    float wantedDistance = PullInLength(diff, vectors.delta);

    GetOrbitCentre(&vectors.centre);
    *(__m128 *)&vectors.offset = _mm_sub_ps(*(__m128 *)&vectors.centre, *(__m128 *)&rawPosition);
    float maxDistance = (0.0 < PullInLength(*(__m128 *)&vectors.offset, vectors.delta) - 0.25)
                            ? PullInLength(*(__m128 *)&vectors.offset, vectors.delta) - 0.25
                            : 0.0;
    wantedDistance = wantedDistance < maxDistance ? wantedDistance : maxDistance;

    GetOrbitDirection(&vectors.direction);

    vectors.delta.x = vectors.direction.x * wantedDistance;
    ScaleYZ(&vectors.delta.y, &vectors.direction.y, wantedDistance);
    *(__m128 *)&vectors.delta =
        _mm_sub_ps(_mm_add_ps(*(__m128 *)&vectors.delta, *(__m128 *)&rawPosition), *(__m128 *)&finalPosition);
    float distanceSquared =
        vectors.delta.x * vectors.delta.x + vectors.delta.y * vectors.delta.y + vectors.delta.z * vectors.delta.z;
    if (distanceSquared > Math::EPSILON)
    {
        Vector3::Normalized((Vector3 *)&vectors.offset, (Vector3 *)&vectors.delta);
        orientation.GetYAxis((Vector3 *)&vectors.delta);
        volatile float dot = (volatile float &)vectors.delta.y * vectors.offset.y + vectors.offset.x * vectors.delta.x +
                             (volatile float &)vectors.delta.z * vectors.offset.z;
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
        vectors.offset.x = factor * vectors.direction.x;
        ScaleYZ(&vectors.offset.y, &vectors.direction.y, factor);
        *(__m128 *)&vectors.offset = _mm_add_ps(*(__m128 *)&vectors.offset, *(__m128 *)&rawPosition);
        World *world = g_clientExoApp->world;
        if (world == 0 || world->IsRayClear(&vectors.offset, &vectors.centre, 0x1024, 0.0f))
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
        float local78 = pullInReleaseSpeed < s_releaseSpeedMax ? pullInReleaseSpeed : s_releaseSpeedMax;
        local78 = pullIn - local78 * dt;
        if (!(local78 > 0.0f))
        {
            local78 = 0.0f;
        }
        if (collisionMode == 1 && (fabsf(local78 - pullIn) > 1e-6f))
        {
            World *w = g_clientExoApp->world;
            if (w != 0)
            {
                Math::Vector4f local70;
                GetOrbitDirection(&local70);
                Math::Vector4f local60;
                Math::Vector4f local50;
                float *pfVar3 = (float *)Vector3::Scale3(&local50, &local70.x, local78);
                _mm_store_ps(&local60.x, _mm_add_ps(rawPosition.v, *(__m128 *)pfVar3));
                World::HitResult hit;
                if (w->SweepCapsuleNearest(&hit, &finalPosition, &local60, 0.25f, 0x1024, 0))
                {
                    pullInReleaseSpeed = 0.0f;
                    return;
                }
            }
        }
        pullIn = local78;
        local78 = s_releaseSpeedRate;
        if (collisionMode == 2)
        {
            local78 = s_releaseRateMode2Scale * local78;
        }
        pullInReleaseSpeed = local78 * dt + pullInReleaseSpeed;
        return;
    }
    ClearPullIn();
}

// From src/Camera/0x006C3710_CameraRig_UpdatePullIn.cpp
// FUNCTION: 0x006C3710
void CameraRig::UpdatePullIn(float dt)
{
    CameraRigBehaviour *behaviour = FindBehaviour(2, 0);
    if (behaviour != 0)
    {
        struct Vec4u
        {
            float x, y, z, w;
        } centre;
        GetBehaviourCentre((float *)(&centre), behaviour);
        World *w = g_clientExoApp->world;
        if (w != 0)
        {
            World::HitResult hit;
            bool hitSomething = w->SweepCapsuleNearest(&hit, &centre, &rawPosition, 0.25f, 0x1024, 0);
            if (hitSomething)
            {
                ApplyPullInHit((const Math::Vector4f *)(&hit), dt);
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

namespace
{
template <class T> __forceinline T *ChunkPoolRecordAt(ECBase::ECDynArray<T> &records, unsigned int i)
{
    if (i < records.InlineSize())
        return &records.CheckedAt(i);
    return &ECBase::ECDynArray<T>::s_default;
}

__forceinline void ChunkPoolRecordAtOffset(ECBase::ECDynArray<CameraRigBehaviour *> &records, unsigned int idx,
                                           const volatile unsigned int &off, CameraRigBehaviour **&result)
{
    if (idx < records.InlineSize())
    {
        result = records.RawFirst();
        _ReadWriteBarrier();
        result = (CameraRigBehaviour **)((char *)result + off);
    }
    else
    {
        result = &ECBase::ECDynArray<CameraRigBehaviour *>::s_default;
    }
}
} // namespace

// FUNCTION: 0x006C37F0
template <class T> void ChunkPool<T>::Release(T **value)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*value);
    if (idx == (unsigned int)-1)
        return;
    if (idx >= usedCount)
        return;
    --usedCount;
    *ChunkPoolRecordAt(records, idx) = *ChunkPoolRecordAt(records, usedCount);
    *ChunkPoolRecordAt(records, usedCount) = *value;
    *value = 0;
}

// FUNCTION: 0x006C3910
template <class T> void ChunkPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            Release(ChunkPoolRecordAt(records, i));
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

// From src/Camera/0x006C3960_CameraRig_RemoveBehaviour.cpp
// FUNCTION: 0x006C3960
void CameraRig::RemoveBehaviour(int kind, int key)
{
    int iVar1 = key;
    for (unsigned int index = 0; index < behaviours.size(); index++)
    {
        if (behaviours[index]->key == iVar1)
        {
            if (behaviours[index]->kind == kind)
            {
                key = (int)behaviours[index];
                behaviours.RemoveAt(index);
                behaviourPool.Release((CameraRigBehaviour **)&key);
            }
        }
    }
}

// FUNCTION: 0x006C3A30
template <class T> ChunkPool<T>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (chunks.size() > 0)
    {
        do
        {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < chunks.size());
    }
}

// FUNCTION: 0x006C3AE0
template <> bool ChunkPool<CameraRigBehaviour>::Grow(unsigned int n)
{
    unsigned int cnt = n;
    if (cnt <= 1)
    {
        cnt = 1;
    }
    void *p = ::operator new(cnt * 160);
    if (p == 0)
    {
        return false;
    }
    n = (unsigned int)p;
    chunks.push_back(reinterpret_cast<void *const &>(n));
    ECBase::ECDynArray<CameraRigBehaviour *> *list = &records;
    unsigned int idx = list->size();
    list->resize(idx + cnt);
    if (cnt > 0)
    {
        n = idx * 4;
        do
        {
            CameraRigBehaviour **slot;
            ChunkPoolRecordAtOffset(*list, idx, n, slot);
            _ReadWriteBarrier();
            n = n + 4;
            *slot = (CameraRigBehaviour *)p;
            idx = idx + 1;
            p = (char *)p + 160;
            cnt = cnt - 1;
        } while (cnt != 0);
    }
    return true;
}

// FUNCTION: 0x006C3B90
template <> CameraRigBehaviour *ChunkPool<CameraRigBehaviour>::Acquire()
{
    CameraRigBehaviour *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = *ChunkPoolRecordAt(records, idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = *static_cast<CameraRigBehaviour **>(records.At(idx));
            }
        }
        lock.Unlock();
    }
    return result;
}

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

// FUNCTION: 0x006C3DD0
template <>
ChunkPool<CameraRigBehaviour>::ChunkPool(unsigned int count) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

// FUNCTION: 0x006C3E60
template <> CameraRigBehaviour *ChunkPool<CameraRigBehaviour>::AcquireAndInit()
{
    CameraRigBehaviour *obj = Acquire();
    if (obj != 0)
    {
        new (obj) CameraRigBehaviour();
    }
    return obj;
}

// FUNCTION: 0x006C3E80
CameraRig::CameraRig()
    : unk60(0.0f, 0.0f, 0.0f), finalPosition(0.0f, 0.0f, 0.0f),
      orientation(ZeroRawPos(&rawPosition.x), 0.0f, 0.0f, 1.0f), nearFadeTargets(0.0f), behaviourPool(0x20),
      behaviours(0)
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
    {
        Math::Vector4f t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        CopyPosition(finalPosition, t);
    }
    {
        Math::Vector4f t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        CopyPosition(rawPosition, t);
    }
    {
        Math::Vector4f t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        CopyPosition(unk60, t);
    }
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    orientation.w = 1.0f;
    float fov = 60.0f;
    (unsigned char volatile &)trailing = 0;
    fieldOfViewDegrees = fov;
    (CutscenePlayer *volatile &)cutscenePlayer = 0;
    double countdown = DAT_00AE2E00;
    (int volatile &)collisionMode = 0;
    (float volatile &)trailCountdown = (float)countdown;
    (unsigned char volatile &)pullInReleaseAllowed = 1;
    measuredYaw = 0.0f;
    measuredPitch = g_defaultFieldOfView;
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

static __forceinline float ApproachFadeTarget(float current, float target, float step)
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
    CameraRigBehaviour *acquired = (CameraRigBehaviour *)pool->AcquireAndInit();
    acquired->kind = kind;

    unsigned int index = 0;
    CameraRigBehaviour *const rec = acquired;
    rec->key = key;
    for (; index < behaviours.size(); ++index)
    {
        if (BehaviourAt(behaviours, index)->key == key)
        {
            if (s_behaviourChannelMasks[BehaviourAt(behaviours, index)->kind] & s_behaviourChannelMasks[kind])
            {
                CameraRigBehaviour *removed = BehaviourAt(behaviours, index);
                behaviours.RemoveAt(index);
                pool->Release(&removed);
            }
            behaviours.InsertAt(rec, index);
            return index;
        }

        if (BehaviourAt(behaviours, index)->key > key)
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
    *(__m128 *)&diff = _mm_sub_ps(*(const __m128 *)p, *(__m128 *)&finalPosition);
    Math::Vector4f pos;
    *(__m128 *)&pos = *(const __m128 *)p;
    if (seconds == 0.0f || sqrtf((diff.x * diff.x + diff.y * diff.y) + diff.z * diff.z) < Math::EPSILON)
    {
        *(__m128 *)&finalPosition = *(__m128 *)&pos;
        return;
    }
    unsigned i = AddBehaviour(0, 0);
    behaviours[i]->progress = 0.0f;
    behaviours[i]->duration = seconds;
    *(__m128 *)&behaviours[i]->targetOrOffset = *(const __m128 *)p;
    *(__m128 *)&behaviours[i]->startOrFocus = *(__m128 *)&finalPosition;
    behaviours[i]->easeOrObject = easeKind;
}

// FUNCTION: 0x006C4790
void CameraRig::StartOrbit(unsigned id, Math::Vector4f *p, float closeRadius, float farRadius, float closePitch,
                           Math::Vector4f *focus)
{
    orbitObjectId = id;
    if (id == 0xffffffff && focus == 0)
    {
        RemoveBehaviour(2, 0);
        return;
    }
    unsigned idx = AddBehaviour(2, 0);
    behaviours[idx]->easeOrObject = id;
    Math::Vector4f a;
    a.x = farRadius;
    a.y = measuredYaw;
    a.z = measuredPitch;
    *(__m128 *)&behaviours[idx]->targetOrOffset = *(__m128 *)p;
    Math::Vector4f z;
    z.x = 0.0f;
    z.y = 0.0f;
    z.z = 0.0f;
    *(__m128 *)&behaviours[idx]->startOrFocus = *(__m128 *)&z;
    *(__m128 *)&behaviours[idx]->farRadius = *(__m128 *)&a;
    behaviours[idx]->progress = 0.0f;
    behaviours[idx]->duration = 0.0f;
    behaviours[idx]->fromValue = zoom;
    behaviours[idx]->toValue = 0.0f;
    Math::Vector4f c;
    c.x = closeRadius;
    c.y = 0.0f;
    c.z = closePitch;
    *(__m128 *)&behaviours[idx]->closeRadius = *(__m128 *)&c;
    if (focus != 0)
    {
        *(__m128 *)&behaviours[idx]->focus = *(__m128 *)focus;
    }
    orbitFarRadius = farRadius;
    pitchKept = measuredPitch;
    yaw = measuredYaw;
}

// FUNCTION: 0x006C4A00
void CameraRig::StartLookAt(unsigned int objectId, __m128 *offset, __m128 *focus)
{
    if (objectId == 0xffffffff && focus == 0)
    {
        RemoveBehaviour(3, 1);
        return;
    }
    unsigned int idx = AddBehaviour(3, 1);
    behaviours[idx]->easeOrObject = objectId;
    behaviours[idx]->targetOrOffset.v = *offset;
    if (focus != 0)
    {
        behaviours[idx]->startOrFocus.v = *focus;
    }
}

// From src/Camera/0x006C4AF0_CameraRig_SetCutscenePlayer.cpp
// FUNCTION: 0x006C4AF0
void CameraRig::SetCutscenePlayer(CutscenePlayer *player)
{
    cutscenePlayer = player;
    AddBehaviour(4, 0);
    SetCollisionMode(0, true);
}

// FUNCTION: 0x006C4B20
void CameraRig::SetFOV(float fov, float seconds, int easeKind)
{
    if (seconds == 0.0f)
    {
        fieldOfViewDegrees = fov;
        RemoveBehaviour(5, 3);
        return;
    }
    unsigned i = AddBehaviour(5, 3);
    behaviours[i]->easeOrObject = easeKind;
    behaviours[i]->progress = 0.0f;
    behaviours[i]->duration = seconds;
    behaviours[i]->fromValue = fieldOfViewDegrees;
    behaviours[i]->toValue = fov;
}

static __forceinline void UpdateBehaviour(CameraRig *rig, float stepSeconds, unsigned &index, volatile bool &completed)
{
    CameraRigBehaviour *record = rig->behaviours[index];
    unsigned kind = record->kind;
    CameraRigBehaviour *behaviour = record;
    switch (kind)
    {
    case 0:
        completed = rig->UpdatePositionBlend(stepSeconds, behaviour);
        break;
    case 1:
        completed = rig->UpdateRotationBlend(stepSeconds, behaviour);
        break;
    case 2:
        completed = rig->UpdateOrbit(stepSeconds, behaviour);
        break;
    case 3:
        completed = rig->UpdateLookAt(stepSeconds, behaviour);
        break;
    case 4:
        completed = rig->UpdateCutsceneCamera(stepSeconds, behaviour);
        break;
    case 5:
        completed = rig->UpdateScalarBlend(stepSeconds, behaviour);
    }
    if (const_cast<const bool &>(completed))
    {
        rig->behaviourPool.Release(&behaviour);
        rig->behaviours.RemoveAt(index);
        --index;
    }
}

// FUNCTION: 0x006C4C60
void CameraRig::Update(float dtSeconds)
{
    static float s_maxStep = 0.14999999f;
    if (!(dtSeconds < s_maxStep))
    {
        dtSeconds = s_maxStep;
    }
    float dt = dtSeconds;
    double negatedStepCount = -0.014999999664723873;
    negatedStepCount = dt / negatedStepCount;
    rawPosition.v = finalPosition.v;
    volatile bool completed = false;
    int stepQuotient = static_cast<int>(negatedStepCount);
    float remainingSeconds = dtSeconds;
    if (0 < 1 - stepQuotient)
    {
        ECBase::ECDynArray<CameraRigBehaviour *> *list = &behaviours;
        int stepsLeft = 1 - stepQuotient;
        do
        {
            float stepSeconds;
            if (remainingSeconds < 0.014999999664723873)
                stepSeconds = remainingSeconds;
            else
                stepSeconds = 0.014999999664723873f;
            for (unsigned index = 0; index < list->InlineSize(); ++index)
            {
                UpdateBehaviour(this, stepSeconds, index, completed);
            }
            --stepsLeft;
            remainingSeconds = remainingSeconds - 0.014999999664723873;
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
    const Math::Vector4f *direction = static_cast<const Math::Vector4f *>(GetOrbitDirection(&orbitDirection));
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
void CameraRig::SetOrientation(Quaternion *q, float seconds, bool easeKind)
{
    unsigned int i = AddBehaviour(1, 0);
    AssignQuaternion(behaviours[i]->targetOrientation, *q);
    behaviours[i]->progress = seconds;
    behaviours[i]->easeOrObject = easeKind;
    AssignQuaternion(behaviours[i]->startOrientation, orientation);
    if (seconds == 0.0f)
    {
        Update(0.0f);
        return;
    }
    behaviours[i]->fromValue = 0.0f;
    float duration = 0.0f;
    if (!easeKind)
    {
        float c =
            Math::VectorUA4f::Dot4(&orientation.x, &q->x) < 1.0f ? Math::VectorUA4f::Dot4(&orientation.x, &q->x) : 1.0f;
        duration = (float)((float)acos((double)c) * 57.29582595825195);
    }
    behaviours[i]->duration = duration;
}
