#include "CameraRig.h"
#include "Quaternion.h"
#include "CameraRigShake.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include <xmmintrin.h>
#include "CameraControllerExplore.h"
#include "GameModeController.h"
#include "CameraRigBehaviour.h"
#include "Math/Vector4f.h"
#include "Math/Vector3.h"
#include "ChunkPool.h"
#include <map>
#include "Map.h"
#include <xtree>
#include "ECBase/ECDynArray.h"

#pragma comment(linker, "/alternatename:?RemoveAt@?$ECDynArray@QAVCameraRigBehaviour@@@ECBase@@QAEXI@Z=?RemoveAt@?$ECDynArray@I@ECBase@@QAEXI@Z")

namespace Angle {
float Wrap(float angle, float lo, float hi);
}


extern float DAT_00AF14D0;

extern float DAT_00B10810;

extern double DAT_00AF0E50;

extern double g_cameraYawOffsetDegrees;

namespace Math {
float __cdecl SineEaseLookup(float t);
}


class ScalarBlend {
public:
    char pad0[0x80];
    float t;
    float duration;
    float start;
    float end;
    int mode;
};

class OrbitRecord {
public:
    char pad0[0x30];
    float radiusA;
    float pad1[3];
    float radiusB;
};

class PositionBlend {
public:
    char pad0[0x10];
    int from[4];
    int to[4];
    int pad1[(0x80 - 0x30) / 4];
    float t;
    float duration;
    int pad2[(0x90 - 0x88) / 4];
    int mode;
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

__declspec(align(16)) struct Quat4 {
    float x, y, z, w;
};

class GameObject {
public:
    virtual void* Slot0();
    virtual void* Slot1();
    virtual void* Slot2();
    virtual void* Slot3();
    virtual void* Slot4();
    virtual void* Slot5();
    virtual void* Slot6();
};

struct Record {
    char pad0[0x10];
    __m128 offset;
    char pad20[0x30];
    __m128 fallback;
    char pad60[0x30];
    unsigned int objectId;
};

struct Object {
    char pad0[0x120];
    __m128 centre;
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct OrbitSource {
    char pad0[0x40];
    float blend;
    char pad1[4];
    float pitchRate;
};

class CameraBehaviour {
public:
    char pad0[0x10];
    __m128 rawPosition;
};

class Behaviour {
public:
    int pad0[13];
    float pullIn;
};

void operator delete(void* p);

class CameraRigShake;

class NearFadeTree {
public:
    char pad0[4];
    void* head;
    int size;
    char pad1[8];
    void* erase(void* retIter, void* firstCont, void* firstNode, void* lastCont, void* lastNode);
    ~NearFadeTree() {
        void* self[2];
        void* last = head;
        void* first = *(void* volatile*)last;
        erase(self, this, first, this, last);
        operator delete(head);
        head = 0;
        size = 0;
    }
};

class CutscenePlayer;

extern float g_defaultFieldOfView;

extern const float DAT_00AE2E00;

const float CameraRig::s_defaultLimits[4] = {
    3.1241369247436523f,
    0.017453279346227646f,
    10.0f,
    5.0f
};

struct __declspec(align(16)) RawVec4 {
    float x, y, z, w;
    __forceinline RawVec4& operator=(const RawVec4& o) {
        *(__m128*)this = *(const __m128*)&o;
        return *this;
    }
};

static __forceinline float ZeroRawPos(float* raw)
{
    raw[0] = 0.0f;
    raw[1] = 0.0f;
    raw[2] = 0.0f;
    return 0.0f;
}

// From src/Camera/0x006C21C0_CameraRig_GetYawDegrees.cpp
// FUNCTION: 0x006C21C0
float CameraRig::GetYawDegrees()
{
    if (trailing) return Quaternion::Yaw(&orientation);
    return Angle::Wrap(yaw * 57.29582595825195f - 270.0f, -180.0f, 180.0f);
}

// From src/Camera/0x006C2220_CameraRig_UpdateScalarBlend.cpp
// FUNCTION: 0x006C2220
bool CameraRig::UpdateScalarBlend(float dt, ScalarBlend* b)
{
    if ((unsigned)b->mode <= 3) {
        b->t = dt / b->duration + b->t;
    }
    if (b->duration != 0.0f && !(b->t >= 1.0f)) {
        float f = b->t;
        switch (b->mode) {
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
        fieldOfViewDegrees = (b->end - b->start) * f + b->start;
        return false;
    }
    fieldOfViewDegrees = b->end;
    return true;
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
float CameraRig::GetOrbitRadius(OrbitRecord* orbitRecord)
{
    return orbitRecord->radiusB * zoom + (1.0f - zoom) * orbitRecord->radiusA;
}

// From src/Camera/0x006C2390_CameraRig_StartShake.cpp
// FUNCTION: 0x006C2390
bool CameraRig::StartShake(float frequencyX, float frequencyY, float amplitudeX, float amplitudeY, float seconds)
{
    CameraRigShake* s = shake;
    if (s->elapsed < s->length) {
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
void* CameraRig::GetShakeOffset()
{
    return &shake->offset;
}

// From src/Camera/0x006C2520_CameraRig_SetObjectFade.cpp
// FUNCTION: 0x006C2520
void CameraRig::SetObjectFade(float alpha, unsigned int objectId)
{
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        obj->SetFade(alpha, false);
    }
}

// From src/Camera/0x006C2550_CameraRig_GetObjectFade.cpp
// FUNCTION: 0x006C2550
float CameraRig::GetObjectFade(unsigned int objectId)
{
    float fade = 1.0f;
    CCObject* obj = g_clientExoApp->GetObjectById(objectId);
    if (obj != 0) {
        fade = obj->GetAppliedFade();
    }
    return fade;
}

// From src/Camera/0x006C2580_CameraRig_UpdatePositionBlend.cpp
// FUNCTION: 0x006C2580
bool CameraRig::UpdatePositionBlend(float dt, PositionBlend* b)
{
    unsigned mode = b->mode;
    if (mode <= 3) {
        b->t = dt / b->duration + b->t;
    }
    if (b->t >= 1.0f) {
        rawPosition = *(__m128*)b->from;
        return true;
    }
    float local = b->t;
    switch (mode) {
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
    rawPosition = *(__m128*)Vector3::Lerp((float*)out, (float*)b->to, (float*)b->from, local);
    return false;
}

// From src/Camera/0x006C27B0_CameraRig_UpdateCutsceneCamera.cpp
// FUNCTION: 0x006C27B0
bool CameraRig::UpdateCutsceneCamera(float dt, void* record)
{
    float fov;
    Quat4 orient;
    Vec4 position;
    position.x = 0.0f;
    position.y = 0.0f;
    position.z = 0.0f;
    orient.x = 0.0f;
    orient.y = 0.0f;
    orient.z = 0.0f;
    orient.w = 1.0f;
    if (GetCutsceneCameraView(&position, &orient, &fov)) {
        __m128& p = *(__m128*)&position;
        _mm_store_ps((float*)&rawPosition, p);
        _mm_store_ps((float*)&finalPosition, p);
        orientation.x = orient.x;
        orientation.y = orient.y;
orientation.z = orient.z;
        orientation.w = orient.w;
        fieldOfViewDegrees = fov;
    }
    return false;
}

// From src/Camera/0x006C2850_CameraRig_FindObject.cpp
// FUNCTION: 0x006C2850
void* CameraRig::FindObject(unsigned int objectId)
{
    GameObject* obj = (GameObject*)g_clientExoApp->GetGameObjectById(objectId);
    if (obj != 0) {
        if (obj->Slot6() != 0) {
            return obj->Slot6();
        }
    }
    return 0;
}

// From src/Camera/0x006C2890_CameraRig_SetCollisionMode.cpp
// FUNCTION: 0x006C2890
void CameraRig::SetCollisionMode(int mode, bool clearPullIn)
{
    collisionMode = mode;
    if (clearPullIn) {
        ClearPullIn();
    }
}

// From src/Camera/0x006C2930_CameraRig_FlagControllerBlocked.cpp
// FUNCTION: 0x006C2930
void CameraRig::FlagControllerBlocked()
{
    CameraControllerExplore* pCVar1 = g_clientExoApp->gameModeController->cameraController;
    if (pCVar1 != 0) {
        pCVar1->blocked = 1;
    }
}

// From src/Camera/0x006C2950_CameraRig_GetBehaviourCentre.cpp
// FUNCTION: 0x006C2950
void* CameraRig::GetBehaviourCentre(float* out, void* record)
{
    Record* r = (Record*)record;
    out[0] = 0.0f;
    out[1] = 0.0f;
    out[2] = 0.0f;
    Object* object = (Object*)FindObject(r->objectId);
    if (object != 0) {
        *(__m128*)out = object->centre;
    } else {
        *(__m128*)out = r->fallback;
    }
    *(__m128*)out = _mm_add_ps(*(__m128*)out, r->offset);
    return out;
}

// From src/Camera/0x006C29B0_CameraRig_OrbitCloseOffset.cpp
// FUNCTION: 0x006C29B0
Vec3 CameraRig::OrbitCloseOffset(const OrbitSource* src)
{
    Vec3 r;
    r.x = src->blend;
    r.y = measuredYaw;
    r.z = src->pitchRate;
    return r;
}

// From src/Camera/0x006C29D0_CameraRig_OrbitFarOffset.cpp
// FUNCTION: 0x006C29D0
void* CameraRig::OrbitFarOffset(void* __restrict out)
{
    float* o = (float*)out;
    o[0] = this->orbitFarRadius;
    o[1] = this->measuredYaw;
    o[2] = this->pitchKept;
    return out;
}

// From src/Camera/0x006C29F0_CameraRig_HasBehaviour.cpp
// FUNCTION: 0x006C29F0
bool CameraRig::HasBehaviour(int kind, int key)
{
    for (unsigned int i = 0; i < behaviours.InlineSize(); ++i) {
        if (behaviours[i]->key == key && behaviours[i]->kind == kind)
            return true;
    }
    return false;
}

// From src/Camera/0x006C2A90_CameraRig_FindBehaviour.cpp
// FUNCTION: 0x006C2A90
CameraRigBehaviour* CameraRig::FindBehaviour(int kind, int key)
{
    for (unsigned int i = 0; i < behaviours.InlineSize(); ++i) {
        if (behaviours[i]->key == key && behaviours[i]->kind == kind)
            return behaviours[i];
    }
    return 0;
}

// From src/Camera/0x006C2B60_CameraRig_SetPositionTarget.cpp
// FUNCTION: 0x006C2B60
bool CameraRig::SetPositionTarget(const __m128* position)
{
    CameraBehaviour* b = (CameraBehaviour *)(FindBehaviour(0, 0));
    if (b != 0) {
        b->rawPosition = *position;
        return true;
    }
    return false;
}

// From src/Camera/0x006C2B90_CameraRig_SetYaw.cpp
// FUNCTION: 0x006C2B90
void CameraRig::SetYaw(float value)
{
    Behaviour* b = (Behaviour *)(FindBehaviour(2, 0));
    if (b != 0) {
        b->pullIn = value;
    }
    measuredYaw = value;
    yaw = value;
}

// From src/Camera/0x006C3010_CameraRig_UpdateLookAt.cpp
// FUNCTION: 0x006C3010
bool CameraRig::UpdateLookAt(float dt, void* record)
{
    char* rec = (char*)record;
    __m128 base;
    {
        unsigned int id = *(unsigned int*)(rec + 0x90);
        void* obj = FindObject(id);
        if (obj != 0)
            base = *(__m128*)((char*)obj + 0x120);
        else
            base = *(__m128*)(rec + 0x20);
    }
    __declspec(align(16)) Vector3 diff;
    __declspec(align(16)) Vector3 dir;
    _mm_store_ps((float*)&diff, _mm_sub_ps(_mm_add_ps(*(__m128*)(rec + 0x10), base), rawPosition));
    Vector3::Normalized(&dir, &diff);
    Quaternion q = Quaternion::FromYawPitchRoll(Vector3::ToAngle(dir), Vector3::Elevation(&dir), 0.0f);
    q.Normalize();
    orientation.x = q.x;
    orientation.y = q.y;
    orientation.z = q.z;
    orientation.w = q.w;
    return false;
}

// From src/Camera/0x006C3180_CameraRig_UpdateTacticalCollision.cpp
// FUNCTION: 0x006C3180
void CameraRig::UpdateTacticalCollision()
{
    if (!IsSphereClear(&rawPosition, false)) {
        FlagControllerBlocked();
    }
}

// From src/Camera/0x006C31A0_CameraRig_GetOrbitCentre.cpp
// FUNCTION: 0x006C31A0
void* CameraRig::GetOrbitCentre(void* out)
{
    float* o = (float*)out;
    o[0] = 0.0f;
    o[1] = 0.0f;
    o[2] = 0.0f;
    void* record = FindBehaviour(2, 0);
    if (record != 0) {
        struct Buf { int a, b, c, d; } local;
        void* p = GetBehaviourCentre((float *)(&local), record);
        *(__m128*)out = *(__m128*)p;
    }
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
void CameraRig::HasLookAt()
{
    HasBehaviour(3, 1);
}

// From src/Camera/0x006C3260_CameraRig_HasOrbit.cpp
// FUNCTION: 0x006C3260
bool CameraRig::HasOrbit()
{
    return HasBehaviour(2, 0);
}

// From src/Camera/0x006C3270_CameraRig_GetOrbitPlace.cpp
// FUNCTION: 0x006C3270
float* CameraRig::GetOrbitPlace(float* out)
{
    __declspec(align(16)) struct { float x, y, z, w; } local40, local30, local20;
    void* v = OrbitFarOffset(&local30);
    float* p = (float*)Vector3::FromSphericalVector(&local40, v);
    float* q = (float*)GetOrbitCentre(&local20);
    *(__m128*)out = _mm_add_ps(*(__m128*)p, *(__m128*)q);
    return out;
}

// From src/Camera/0x006C3960_CameraRig_RemoveBehaviour.cpp
// FUNCTION: 0x006C3960
void CameraRig::RemoveBehaviour(int kind, int key)
{
    int iVar1 = key;
    for (unsigned int index = 0; index < behaviours.size(); index++) {
        if (behaviours[index]->key == iVar1) {
            if (behaviours[index]->kind == kind) {
                key = (int)behaviours[index];
                behaviours.RemoveAt(index);
                behaviourPool.Release((unsigned int*)&key);
            }
        }
    }
}

// From src/Camera/0x006C3C80_CameraRig_SetNearFadeTarget.cpp
// FUNCTION: 0x006C3C80
void CameraRig::SetNearFadeTarget(float target, unsigned int objectId)
{
    if (objectId != ~0u) {
        nearFadeTargets.entries[objectId] = target;
        return;
    }
    Map<unsigned int, float>::Iterator i;
    for (nearFadeTargets.Begin(i); i.valid; nearFadeTargets.Next(i)) {
        objectId = nearFadeTargets.Key(i);
        nearFadeTargets.entries[objectId] = target;
    }
}

// From src/Camera/0x006C3D60_CameraRig_ReleaseAllBehaviours.cpp
// FUNCTION: 0x006C3D60
void CameraRig::ReleaseAllBehaviours()
{
    ECBase::ECDynArray<CameraRigBehaviour*>* arr = &behaviours;
    unsigned count = arr->size();
    for (unsigned i=0; i<count; ++i) {
        behaviourPool.Release((unsigned int*)&(*arr)[i]);
    }
    ((ECBase::ECDynArray<unsigned int>*)arr)->Clear(false);
}

// FUNCTION: 0x006C3E80
CameraRig::CameraRig()
    : unk60(0.0f, 0.0f, 0.0f), finalPosition(0.0f, 0.0f, 0.0f),
      orientation(ZeroRawPos((float*)&rawPosition), 0.0f, 0.0f, 1.0f), nearFadeTargets(0.0f),
      behaviourPool(0x20), behaviours(0)
{
    CameraRigShake* s = new CameraRigShake;
    if (s != 0) {
        s->frequencyX = 0.0f;
        s->frequencyY = 0.0f;
        s->amplitudeX = 0.0f;
        s->amplitudeY = 0.0f;
        s->elapsed = 0.0f;
        s->length = 0.0f;
        s->offset.x = 0.0f;
        s->offset.y = 0.0f;
        s->offset.z = 0.0f;
    } else {
        s = 0;
    }
    pitchMax = s_defaultLimits[0];
    shake = s;
    orbitObjectId = (ObjectId)-1;
    pitchMin = s_defaultLimits[1];
    unk10 = s_defaultLimits[2];
    unk14 = s_defaultLimits[3];
    {
        RawVec4 t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        *(RawVec4*)&finalPosition = t;
    }
    {
        RawVec4 t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        *(RawVec4*)&rawPosition = t;
    }
    {
        RawVec4 t;
        t.x = 0.0f;
        t.y = 0.0f;
        t.z = 0.0f;
        *(RawVec4*)&unk60 = t;
    }
    orientation.x = 0.0f;
    orientation.y = 0.0f;
    orientation.z = 0.0f;
    orientation.w = 1.0f;
    float fov = 60.0f;
    (unsigned char volatile&)trailing = 0;
    fieldOfViewDegrees = fov;
    (CutscenePlayer* volatile&)cutscenePlayer = 0;
    double countdown = DAT_00AE2E00;
    (int volatile&)collisionMode = 0;
    (float volatile&)trailCountdown = (float)countdown;
    (unsigned char volatile&)pullInReleaseAllowed = 1;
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
    if (shake != 0) {
        operator delete(shake);
    }
    shake = 0;
    ReleaseAllBehaviours();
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

// From src/Camera/0x006C4AF0_CameraRig_SetCutscenePlayer.cpp
// FUNCTION: 0x006C4AF0
void CameraRig::SetCutscenePlayer(CutscenePlayer* player)
{
    cutscenePlayer = player;
    AddBehaviour(4, 0);
    SetCollisionMode(0, true);
}
