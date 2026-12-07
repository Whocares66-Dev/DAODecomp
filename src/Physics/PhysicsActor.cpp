// The original translation unit of the object 0x0081CCE0..0x00820E20.

#ifndef WIN32
#define WIN32
#endif
#include "Math/MathEpsilon.h"
#ifndef WIN32
#define WIN32
#endif
#include "Physics/MaterialPrototype.h"
#include <stddef.h>

namespace
{
typedef Physics::MaterialPrototype StdLayoutClass0;

typedef char StdOffset0_dynamicFriction[offsetof(StdLayoutClass0, dynamicFriction) == 0x0 ? 1 : -1];

typedef char StdOffset0_staticFriction[offsetof(StdLayoutClass0, staticFriction) == 0x4 ? 1 : -1];

typedef char StdOffset0_restitution[offsetof(StdLayoutClass0, restitution) == 0x8 ? 1 : -1];

typedef char StdOffset0_dynamicFrictionV[offsetof(StdLayoutClass0, dynamicFrictionV) == 0xC ? 1 : -1];

typedef char StdOffset0_staticFrictionV[offsetof(StdLayoutClass0, staticFrictionV) == 0x10 ? 1 : -1];

typedef char StdOffset0_pad_0014[offsetof(StdLayoutClass0, pad_0014) == 0x14 ? 1 : -1];

typedef char StdOffset0_anisotropyDirection[offsetof(StdLayoutClass0, anisotropyDirection) == 0x20 ? 1 : -1];

typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];

typedef char StdOffset0_materialFlags[offsetof(StdLayoutClass0, materialFlags) == 0x30 ? 1 : -1];

typedef char StdOffset0_frictionCombineMode[offsetof(StdLayoutClass0, frictionCombineMode) == 0x34 ? 1 : -1];

typedef char StdOffset0_restitutionCombineMode[offsetof(StdLayoutClass0, restitutionCombineMode) == 0x38 ? 1 : -1];

typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x3C ? 1 : -1];

} // namespace

#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatableNode.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "Physics/ShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/JointPrototype.h"
#include "Physics/BoxShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/Joint.h"
#include "Physics/PhysicsCloth.h"
#include <string.h>
#include <math.h>
#include "Physics/PhysicsManager.h"
#include "dao_vc8_intrin.h"
#include <xmmintrin.h>
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "GeodesicSphere.h"
#include "ECBase/ECDynArrayOps.h"

namespace Physics
{
void *__cdecl FromNxMat34(void *outMatrix, void *nxMat34);

NxVec3 ToNxVec3(const float *v);

int ToNxEnum(int *mode);

NxMat34 __cdecl ToNxMat34(const float *);

} // namespace Physics

template __declspec(noinline) void std::vector<Physics::ShapeRef>::resize(size_type count);

namespace Physics
{
NxShapeDesc *__fastcall MakeTriggerBoxShapeDesc(NxShape *const &shape, float margin);

float __cdecl GetShapeVolume(NxShape *shape);

unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);

void *__cdecl GetShapeOwner(NxShape *shape);

void __cdecl SetShapeVolume(NxShape *shape, float volume);

void __cdecl SetShapeAllowEmitterSpawn(NxShape *shape, unsigned char allow);

void __cdecl SetShapeOwner(NxShape *shape, void *owner);

void __cdecl SetActorRoomId(NxActor *actor, int roomId);

void __cdecl DestroyActorUserRecord(NxActor *actor);

void __cdecl DestroyShapeUserRecord(NxShape *shape);

void *__cdecl ToNxQuat(void *out, void *in); // 0x00837A00

unsigned int s_randomSeed; // 0x00C398A0

} // namespace Physics

#include "Math/Matrix4x4f.h"
#include "Multithreading/Mutex.h"
#include "Physics/ISimulatable.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsAllocator.h"
#include "D3DDriver/D3DTexture2D.h"

namespace Physics
{
unsigned int __cdecl GetActorObjectId(NxActor *actor); // 0x0081C970
void __cdecl SetActorObjectId(NxActor *actor, int id);
void __cdecl SetActorOwner(NxActor *actor, void *owner);

__forceinline const float *PositionOf(RigidBodyPrototype *p)
{
    return &p->position.x;
}

__forceinline int TypeOf(RigidBodyPrototype *p)
{
    return p->bodyType;
}

__forceinline bool RespondsTo(RigidBodyPrototype *p)
{
    return p->collisionResponseEnabled;
}

__forceinline void AddDescShape(NxActorDesc_Template<PhysicsAllocator> &d, NxShapeDesc *s)
{
    d.shapes.pushBack(s);
}
} // namespace Physics

// From src/Physics/0x0081CCE0_Physics_MaterialPrototype_IsAnisotropic.cpp
// FUNCTION: 0x0081CCE0
int Physics::MaterialPrototype::IsAnisotropic()
{
    return materialFlags & 1;
}

// From src/Physics/0x0081CCF0_Physics_MaterialPrototype_MaterialPrototype.cpp
// FUNCTION: 0x0081CCF0
Physics::MaterialPrototype::MaterialPrototype()
    : dynamicFriction(0.0f), staticFriction(0.0f), restitution(0.0f), dynamicFrictionV(0.0f), staticFrictionV(0.0f),
      anisotropyDirection(1.0f, 0.0f, 0.0f), restitutionCombineMode(InitInts())
{
    name.Assign(L"BADNAME");
}

// FUNCTION: 0x0081CD70
void Physics::PhysicsActor::ReleaseOwner()
{
    if (node != 0)
    {
        node->ClearPhysicsActor();
        node = 0;
    }
}

// FUNCTION: 0x0081CD90
void Physics::PhysicsActor::RemoveFromScene()
{
    if (object != 0)
    {
        object->RemoveActor(this);
        object = 0;
    }
}

// FUNCTION: 0x0081CDB0
Physics::ISimulatable *Physics::PhysicsActor::GetOwnerSimulatable()
{
    if (!unk20 && node != 0)
    {
        return node->GetOwnerSimulatable();
    }
    return 0;
}

// FUNCTION: 0x0081CE50
bool Physics::PhysicsActor::IsDynamic()
{
    return unk40 == 0;
}

float RandomUnitFloat();

template <class V> __forceinline Math::Vector4f Scale(const V &v, float k)
{
    Math::Vector4f r;
    r.x = v.x * k;
    r.y = v.y * k;
    r.z = v.z * k;
    return r;
}

template <class V> __forceinline void ScaleInto(Math::Vector4f &r, const V &v, float k)
{
    r.x = v.x * k;
    r.y = v.y * k;
    r.z = v.z * k;
}

namespace Physics
{
GeodesicSphere *GetGeodesicSphere();

}

struct __declspec(align(16)) AlignedNxVec3
{
    NxVec3 v;
};

static __forceinline NxVec3 FromNxV(const NxVec3 &v)
{
    return Physics::ToNxVec3(&v.x);
}

// The scale taken by value (Vector3f::operator* takes a reference; the two order their loads differently).
static __forceinline Vector3f Scaled(const Vector3f &v, float s)
{
    return Vector3f(v.x * s, v.y * s, v.z * s);
}

static __forceinline float Length(const Vector3f &v)
{
    return sqrt(v.y * v.y + v.x * v.x + v.z * v.z);
}

static __forceinline int Random15()
{
    Physics::s_randomSeed = Physics::s_randomSeed * 0x343fd + 0x269ec3;
    return (Physics::s_randomSeed >> 16) & 0x7fff;
}

static __forceinline float RandomUnit()
{
    return (float)Random15() * 3.0518509447574615e-05;
}

// A box face's outward normal along one of its axes.
static __forceinline Vector3f Normal(const Vector3f &axis)
{
    return Vector3f(Vector3::Normalized(axis).simd);
}

static __forceinline Vector3f NegatedNormal(const Vector3f &axis)
{
    return -Vector3::Normalized(axis);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool Physics::PhysicsActor::ReturnsFalse()
{
    return false;
}

void *Physics::PhysicsActor::GetUnk1C()
{
    return node;
}

void Physics::PhysicsActor::SetUnk1C(void *value)
{
    node = static_cast<ISimulatableNode *>(value);
}

int Physics::PhysicsActor::Slot32()
{
    return unk44;
}

ECBase::ECString *Physics::PhysicsActor::GetName()
{
    return &name;
}

// FUNCTION: 0x0081CE60
float *Physics::PhysicsActor::GetRandomPointInShape(float *out, NxShape *shape)
{
    if (!shape)
    {
        const Vector3f &z = Vector3f::Zero();
        out[0] = z.x;
        out[1] = z.y;
        out[2] = z.z;
        return out;
    }
    if (shape->isBox())
    {
        NxBoxShape *p = shape->isBox();
        AlignedNxVec3 lo = {FromNxV(p->getGlobalPosition())};
        AlignedNxVec3 hi = {FromNxV(p->getDimensions())};
        unsigned int s1 = s_randomSeed * 0x343fd + 0x269ec3, s2 = s1 * 0x343fd + 0x269ec3, s3 = s2 * 0x343fd + 0x269ec3;
        s_randomSeed = s3;
        int x = (s3 >> 16) & 0x7fff, y = (s2 >> 16) & 0x7fff, z = (s1 >> 16) & 0x7fff;
        out[0] = (float)(x * 6.103701889514923e-05 - 1.0) * hi.v.x + lo.v.x;
        out[1] = (float)(y * 6.103701889514923e-05 - 1.0) * hi.v.y + lo.v.y;
        out[2] = (float)((float)z * 6.103701889514923e-05 - 1.0) * hi.v.z + lo.v.z;
        return out;
    }
    if (shape->isCapsule())
    {
        NxCapsule cap;
        shape->isCapsule()->getWorldCapsule(cap);
        AlignedNxVec3 lo = {FromNxV(cap.p0)};
        AlignedNxVec3 hi = {FromNxV(cap.p1)};
        float a = RandomUnitFloat();
        float b = RandomUnitFloat() * cap.radius;
        float c = 1.0f - a;
        Math::Vector4f v40;
        ScaleInto(v40, hi.v, c);
        Math::Vector4f v50 = Scale(lo.v, a);
        const Vector3 *v = (const Vector3 *)GetGeodesicSphere()->GetRandomVertex();
        Math::Vector4f v30 = Scale(*v, b);
        *(__m128 *)out = _mm_add_ps(_mm_add_ps(*(__m128 *)&v50, *(__m128 *)&v40), *(__m128 *)&v30);
        return out;
    }
    if (shape->isSphere())
    {
        NxSphere sphere;
        shape->isSphere()->getWorldSphere(sphere);
        NxVec3 center = FromNxV(sphere.center);
        float radius = sphere.radius;
        float a = RandomUnitFloat();
        const Vector3 *v = (const Vector3 *)GetGeodesicSphere()->GetRandomVertex();
        float t = a * radius;
        Math::Vector4f vec;
        ScaleInto(vec, *v, t);
        *(__m128 *)out = _mm_add_ps(*(__m128 *)&center, *(__m128 *)&vec);
        return out;
    }
    const Vector3f &z = Vector3f::Zero();
    out[0] = z.x;
    out[1] = z.y;
    out[2] = z.z;
    return out;
}

// FUNCTION: 0x0081D190
void Physics::PhysicsActor::GetRandomPointAndNormalInShape(NxShape *shape, Vector3f *outPoint, Vector3f *outNormal)
{
    if (!shape)
    {
        outPoint->simd = Vector3f::Zero().simd;
        outNormal->simd = Vector3f::UnitZ().simd;
    }
    if (shape->isBox())
    {
        NxBoxShape *box = shape->isBox();
        AlignedNxVec3 center = {ToNxVec3(box->getGlobalPosition().get())};
        AlignedNxVec3 extent = {ToNxVec3(box->getDimensions().get())};
        AlignedNxVec3 axisX = {FromNxV(box->getGlobalOrientation().getColumn(0))};
        AlignedNxVec3 axisY = {FromNxV(box->getGlobalOrientation().getColumn(1))};
        AlignedNxVec3 axisZ = {FromNxV(box->getGlobalOrientation().getColumn(2))};
        unsigned int side = Random15();
        float u = (float)(Random15() * 6.103701889514923e-05 - 1.0);
        float v = (float)((float)Random15() * 6.103701889514923e-05 - 1.0);
        switch (side % 6)
        {
        case 0:
            outPoint->x = center.v.x - extent.v.x;
            outPoint->y = extent.v.y * u + center.v.y;
            outPoint->z = extent.v.z * v + center.v.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisX);
            return;
        case 1:
            outPoint->x = extent.v.x + center.v.x;
            outPoint->y = extent.v.y * u + center.v.y;
            outPoint->z = extent.v.z * v + center.v.z;
            *outNormal = Normal(*(const Vector3f *)&axisX);
            return;
        case 2:
            outPoint->x = extent.v.x * u + center.v.x;
            outPoint->y = center.v.y - extent.v.y;
            outPoint->z = extent.v.z * v + center.v.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisY);
            return;
        case 3:
            outPoint->x = extent.v.x * u + center.v.x;
            outPoint->y = extent.v.y + center.v.y;
            outPoint->z = extent.v.z * v + center.v.z;
            *outNormal = Normal(*(const Vector3f *)&axisY);
            return;
        case 4:
            outPoint->x = extent.v.x * u + center.v.x;
            outPoint->y = extent.v.y * v + center.v.y;
            outPoint->z = center.v.z - extent.v.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisZ);
            return;
        case 5:
            outPoint->x = extent.v.x * u + center.v.x;
            outPoint->y = extent.v.y * v + center.v.y;
            outPoint->z = extent.v.z + center.v.z;
            *outNormal = Normal(*(const Vector3f *)&axisZ);
            return;
        }
    }
    else if (shape->isCapsule())
    {
        NxCapsule capsule;
        shape->isCapsule()->getWorldCapsule(capsule);
        AlignedNxVec3 p0 = {FromNxV(capsule.p0)};
        AlignedNxVec3 p1 = {FromNxV(capsule.p1)};
        float capsuleRadius = capsule.radius;
        float segmentLength = Length(*(const Vector3f *)&p1 - *(const Vector3f *)&p0);
        float t = RandomUnit();
        float radius = RandomUnit() * capsule.radius;
        Vector3f point = Scaled(*static_cast<const Vector3f *>(GetGeodesicSphere()->GetRandomVertex()), radius) +
                         (*(const Vector3f *)&p0 * t + Scaled(*(const Vector3f *)&p1, 1.0f - t));
        Vector3f normal;
        if (segmentLength > 0.0f)
        {
            float projection = ((point.x - p0.v.x) * (p1.v.x - p0.v.x) + (point.y - p0.v.y) * (p1.v.y - p0.v.y) +
                                (point.z - p0.v.z) * (p1.v.z - p0.v.z)) /
                               (segmentLength * segmentLength);
            // min(1.0f, max(projection, 0.0f)) as the macros expand: the max is evaluated twice
            projection =
                1.0f < (projection > 0.0f ? projection : 0.0f) ? 1.0f : (projection > 0.0f ? projection : 0.0f);
            Vector3f nearest(p0.v.x + (p1.v.x - p0.v.x) * projection, p0.v.y + (p1.v.y - p0.v.y) * projection,
                             p0.v.z + (p1.v.z - p0.v.z) * projection);
            Vector3f offset = point - nearest;
            normal = Vector3::Normalized(point - nearest);
            if (Length(offset) < capsuleRadius)
                point = normal * capsuleRadius + nearest;
        }
        else
        {
            normal = Vector3::Normalized(point - *(const Vector3f *)&p0);
        }
        *outPoint = point;
        *outNormal = normal;
    }
    else if (shape->isSphere())
    {
        NxSphere sphere;
        shape->isSphere()->getWorldSphere(sphere);
        AlignedNxVec3 center = {FromNxV(sphere.center)};
        float radius = sphere.radius;
        Vector3f point = *(const Vector3f *)&center +
                         (*static_cast<const Vector3f *>(GetGeodesicSphere()->GetRandomVertex()) * radius);
        *outPoint = point;
        *outNormal = Vector3::Normalized(point - *(const Vector3f *)&center);
    }
    else
    {
        outPoint->simd = Vector3f::Zero().simd;
        outNormal->simd = Vector3f::UnitZ().simd;
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// FUNCTION: 0x0081DD10
void *Physics::PhysicsActor::GetGlobalPose(void *out)
{
    NxMat34 m = nxActors[0]->getGlobalPose();
    FromNxMat34(out, &m);
    return out;
}

// FUNCTION: 0x0081DD70
void Physics::PhysicsActor::AddForceAtPos(const float *force, const float *pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = (NxForceMode)ToNxEnum(&mode);
    nxActors[0]->addForceAtPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081DE30
void Physics::PhysicsActor::AddForceAtLocalPos(const float *force, const float *pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = (NxForceMode)ToNxEnum(&mode);
    nxActors[0]->addForceAtLocalPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081DEF0
void Physics::PhysicsActor::AddLocalForceAtPos(const float *force, const float *pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = (NxForceMode)ToNxEnum(&mode);
    nxActors[0]->addLocalForceAtPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081DFB0
void Physics::PhysicsActor::AddLocalForceAtLocalPos(const float *force, const float *pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = (NxForceMode)ToNxEnum(&mode);
    nxActors[0]->addLocalForceAtLocalPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081E070
void Physics::PhysicsActor::AddForce(const float *force, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxForceMode m = (NxForceMode)ToNxEnum(&mode);
    nxActors[0]->addForce(f, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081E120
void Physics::PhysicsActor::AddLocalForce(const float *force, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxForceMode m = (NxForceMode)ToNxEnum(&mode);
    nxActors[0]->addLocalForce(f, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081E1D0
void Physics::PhysicsActor::AddTorque(const float *torque, int mode)
{
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 t = ToNxVec3(torque);
    NxForceMode m = (NxForceMode)ToNxEnum(&mode);
    nxActors[0]->addTorque(t, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081E280
void Physics::PhysicsActor::AddLocalTorque(const float *torque, int mode)
{
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 t = ToNxVec3(torque);
    NxForceMode m = (NxForceMode)ToNxEnum(&mode);
    nxActors[0]->addLocalTorque(t, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081E330
void Physics::PhysicsActor::SetKinematic(bool on)
{
    if (unk40 != 2)
    {
        bool dynamic = IsDynamic();
        if (on)
        {
            if (dynamic)
                scene->RemoveDynamicActor(this);
            nxActors[0]->raiseBodyFlag(NX_BF_KINEMATIC);
            unk40 = 1;
            return;
        }
        if (!dynamic)
            scene->AddDynamicActor(this);
        nxActors[0]->clearBodyFlag(NX_BF_KINEMATIC);
        unk40 = 0;
    }
}

// FUNCTION: 0x0081E3F0
void Physics::PhysicsActor::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size = *size + 0xcc;
    *size = *size + name.size() * 2;
}

// FUNCTION: 0x0081E420
void Physics::PhysicsActor::SetGroupsMaskBits(unsigned int mask, bool on)
{
    for (unsigned int i = 0; i < nxActors.size(); ++i)
    {
        NxU32 n = nxActors[i]->getNbShapes();
        NxShape *const *list = nxActors[i]->getShapes();
        for (NxU32 j = 0; j < n; ++j)
        {
            NxGroupsMask m;
            if (on)
                m.bits0 = list[j]->getGroupsMask().bits0 | mask;
            else
                m.bits0 = list[j]->getGroupsMask().bits0 & ~mask;
            m.bits1 = 0;
            m.bits2 = 0;
            m.bits3 = 0;
            list[j]->setGroupsMask(m);
        }
    }
}

// FUNCTION: 0x0081E520
bool Physics::PhysicsActor::HasGroupsMaskBits(unsigned int mask)
{
    for (unsigned int i = 0; i < nxActors.size(); ++i)
    {
        NxU32 n = nxActors[i]->getNbShapes();
        NxShape *const *list = nxActors[i]->getShapes();
        for (NxU32 j = 0; j < n; ++j)
        {
            if (list[j]->getGroupsMask().bits0 & mask)
                return true;
        }
    }
    return false;
}

// FUNCTION: 0x0081E5F0
void Physics::PhysicsActor::SetGroupsMask(unsigned int mask)
{
    for (unsigned int i = 0; i < nxActors.size(); ++i)
    {
        NxU32 n = nxActors[i]->getNbShapes();
        NxShape *const *list = nxActors[i]->getShapes();
        for (NxU32 j = 0; j < n; ++j)
        {
            NxGroupsMask m;
            m.bits0 = mask;
            m.bits1 = 0;
            m.bits2 = 0;
            m.bits3 = 0;
            list[j]->setGroupsMask(m);
        }
    }
}

// FUNCTION: 0x0081E6C0
unsigned int Physics::PhysicsActor::GetGroupsMask()
{
    unsigned int mask = 0;
    for (unsigned int i = 0; i < nxActors.size(); ++i)
    {
        NxU32 n = nxActors[i]->getNbShapes();
        NxShape *const *list = nxActors[i]->getShapes();
        for (NxU32 j = 0; j < n; ++j)
            mask |= list[j]->getGroupsMask().bits0;
    }
    return mask;
}

// FUNCTION: 0x0081E780
void Physics::PhysicsActor::SetGlobalPosition(float *pos)
{
    NxVec3 v = ToNxVec3(pos);
    for (unsigned i = 0; i < nxActors.size(); ++i)
        scene->SetActorGlobalPosition(nxActors[i], v);
}

// FUNCTION: 0x0081E7F0
void Physics::PhysicsActor::SetGlobalOrientation(Quaternion *q)
{
    for (unsigned i = 0; i < nxActors.size(); ++i)
    {
        NxActor *&actor = nxActors[i];
        NxQuat out;
        const NxQuat *nq = (const NxQuat *)ToNxQuat(&out, q);
        scene->SetActorGlobalOrientation(actor, *nq);
    }
}

// FUNCTION: 0x0081E860
void Physics::PhysicsActor::SetGlobalPose(const float *pose)
{
    for (unsigned i = 0; i < nxActors.size(); ++i)
    {
        if (scene->simulationEnabled)
        {
            scene->MoveActorGlobalPose(nxActors[i], ToNxMat34(pose));
        }
        else
        {
            scene->SetActorGlobalPose(nxActors[i], ToNxMat34(pose));
        }
    }
}

// From src/Physics/0x0081E920_Physics_PhysicsActor_GetNxActor.cpp
// FUNCTION: 0x0081E920
NxActor *Physics::PhysicsActor::GetNxActor(unsigned int index)
{
    if (nxActors.InlineSize() > index)
        return nxActors[index];
    return 0;
}

// FUNCTION: 0x0081E970
float *Physics::PhysicsActor::GetRandomPointInside(float *out)
{
    unsigned int count = nxActors.size();
    s_randomSeed = s_randomSeed * 0x343fd + 0x269ec3;
    unsigned int r = ((s_randomSeed >> 16) & 0x7fff) % count;
    NxActor *__restrict actor = nxActors[r];
    unsigned int n = actor->getNbShapes();
    unsigned int seed = s_randomSeed * 0x343fd + 0x269ec3;
    s_randomSeed = seed;
    unsigned int shapeIndex = ((seed >> 16) & 0x7fff) % n;
    GetRandomPointInShape(out, actor->getShapes()[shapeIndex]);
    return out;
}

// FUNCTION: 0x0081EA30
void Physics::PhysicsActor::SetRoomId(int roomId)
{
    for (unsigned int i = 0; i < nxActors.size(); ++i)
    {
        SetActorRoomId(nxActors[i], roomId);
    }
}

// FUNCTION: 0x0081EAA0
void Physics::PhysicsActor::ReleaseNxActorAt(unsigned int index)
{
    NxActor *actor = nxActors[index];
    if (actor != 0)
    {
        if (actor->userData != 0)
        {
            DestroyActorUserRecord(actor);
            actor->userData = 0;
        }
        unsigned int count = actor->getNbShapes();
        NxShape *const *shapes = actor->getShapes();
        for (unsigned int i = 0; i < count; i++)
        {
            DestroyShapeUserRecord(shapes[i]);
        }
        for (unsigned int j = 0; j < count; j++)
        {
            const char *shapeName = shapes[j]->getName();
            shapes[j]->setName(0);
            ::operator delete((void *)shapeName);
        }
        const char *actorName = actor->getName();
        actor->setName(0);
        ::operator delete((void *)actorName);
        PhysicsScene *s = scene;
        if (s != 0)
        {
            s->nxScene->releaseActor(*actor);
        }
        nxActors.RemoveAt(index);
    }
}

// FUNCTION: 0x0081EBB0
Physics::ShapeRef Physics::PhysicsActor::FindShapeByName(void *name)
{
    const ECBase::ECString &wanted = *(const ECBase::ECString *)name;
    ECBase::ECString s;
    if (wanted.size() > 0)
    {
        for (ShapeRef *it = shapes.Begin(); it != shapes.End(); ++it)
        {
            if (it->GetShapeName(&s) == wanted)
            {
                return *it;
            }
        }
    }
    return ShapeRef();
}

// FUNCTION: 0x0081ED00 ECBase::ECDynArray<NxShapeDesc*>::Back

// FUNCTION: 0x0081ED60
void Physics::PhysicsActor::ReleaseNxActor(NxActor *actor)
{
    int index = nxActors.IndexOf(actor);
    if (index >= 0)
    {
        ReleaseNxActorAt(index);
    }
}

// FUNCTION: 0x0081EFC0
Physics::PhysicsActor::PhysicsActor(int a, int b)
    : object((PhysicsObject *)a), scene((PhysicsScene *)b), nxActors(0), node(0), unk20(false), name(), unk40(-1),
      unk44(-1), shapes(0), triggerShapes(0), convexMeshes(0), triangleMeshes(0), jointPrototypes(0),
      linkedObjectPrototypes(0), joints(0), linkedObjects(0)
{
}

// FUNCTION: 0x0081F0D0
inline bool Physics::PhysicsActor::IsKinematic()
{
    return unk40 == 1;
}

// FUNCTION: 0x0081F0E0
inline bool Physics::PhysicsActor::IsStatic()
{
    return unk40 == 2;
}

// FUNCTION: 0x0081F0F0
inline int Physics::PhysicsActor::GetUnk48()
{
    return unk48;
}

// Folded with Physics::PhysicsActor::GetUnk48 (0x0081F0F0).
int D3DDriver::D3DTexture2D::GetHeight()
{
    return height;
}

// FUNCTION: 0x0081F100
Physics::PhysicsActor::~PhysicsActor()
{
    ReleaseOwner();
    RemoveFromScene();
    NxScene *nxScene = scene->nxScene;
    if (nxScene && !nxActors.empty())
    {
        while (!nxActors.empty())
            ReleaseNxActorAt(nxActors.size() - 1);
        unsigned int count = convexMeshes.size();
        for (unsigned int i = 0; i < count; ++i)
        {
            NxPhysicsSDK &sdk = scene->nxScene->getPhysicsSDK();
            sdk.releaseConvexMesh(*convexMeshes[i]);
        }
        convexMeshes.Clear(false);
        count = triangleMeshes.size();
        for (unsigned int j = 0; j < count; ++j)
        {
            NxPhysicsSDK &sdk = scene->nxScene->getPhysicsSDK();
            sdk.releaseTriangleMesh(*triangleMeshes[j]);
        }
        triangleMeshes.Clear(false);
    }
    if (unk40 == 0)
        scene->RemoveDynamicActor(this);
}

// FUNCTION: 0x0081F320
bool Physics::PhysicsActor::MakeBoxShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out, ShapePrototype *proto)
{
    BoxShapePrototype *box = static_cast<BoxShapePrototype *>(proto);
    const Vector3 &dims = *(const Vector3 *)&box->vec0E0;
    if (!(dims.x <= 0.0f) && !(dims.y <= 0.0f) && !(dims.z <= 0.0f))
    {
        NxBoxShapeDesc *p = new NxBoxShapeDesc;
        if (static_cast<int>(proto->name8.size()) > 0)
        {
            p->name = (char *)operator new(static_cast<int>(proto->name8.size()) + 1);
            if (p->name)
            {
                strcpy((char *)p->name, proto->name8.ToNarrow().c_str());
            }
        }
        p->shapeFlags |= unk20 ? 7u : 0u;
        p->dimensions = ToNxVec3(&dims.x);
        Math::Matrix4x4f pose;
        p->localPose = ToNxMat34(proto->GetLocalPose(&pose)->m);
        out->push_back(p);
        return true;
    }
    return false;
}

// FUNCTION: 0x0081F540
bool Physics::PhysicsActor::MakeCapsuleShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out, ShapePrototype *proto)
{
    CapsuleShapePrototype *capsule = static_cast<CapsuleShapePrototype *>(proto);
    if (!(capsule->radius <= 0.0f))
    {
        if (!(capsule->height <= 0.0f))
        {
            NxCapsuleShapeDesc *desc = new NxCapsuleShapeDesc;
            Math::Matrix4x4f pose;
            int len = static_cast<int>(proto->name8.size());
            if (len > 0)
            {
                desc->name = (char *)::operator new(len + 1);
                if (desc->name)
                {
                    strcpy((char *)desc->name, proto->name8.ToNarrow().c_str());
                }
            }
            desc->radius = capsule->radius;
            desc->height = capsule->height;
            desc->localPose = ToNxMat34(proto->GetLocalPose(&pose)->m);
            desc->shapeFlags |= unk20 ? 7 : 0;
            out->push_back((NxShapeDesc *const &)desc);
            return true;
        }
    }
    return false;
}

// FUNCTION: 0x0081F730
bool Physics::PhysicsActor::MakeSphereShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out, ShapePrototype *proto)
{
    if (static_cast<SphereShapePrototype *>(proto)->radius <= 0.0f)
        return false;
    NxSphereShapeDesc *p = new NxSphereShapeDesc;
    if (static_cast<int>(proto->name8.size()) > 0)
    {
        p->name = (char *)operator new(static_cast<int>(proto->name8.size()) + 1);
        if (p->name)
        {
            strcpy((char *)p->name, proto->name8.ToNarrow().c_str());
        }
    }
    p->radius = static_cast<SphereShapePrototype *>(proto)->radius;
    Math::Matrix4x4f pose;
    p->localPose = ToNxMat34(proto->GetLocalPose(&pose)->m);
    p->shapeFlags |= unk20 ? 7 : 0;
    out->push_back((NxShapeDesc *)p);
    return true;
}

// FUNCTION: 0x0081F910
void Physics::PhysicsActor::MakeTriangleMeshShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out, ShapePrototype *proto)
{
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    __assume(owner != 0);
    Multithreading::Mutex *mutex = &owner->mutex;
    mutex->Lock(-1);
    PhysicsManager::Get()->Lock(1);
    NxTriangleMeshShapeDesc *desc = new NxTriangleMeshShapeDesc;
    if (static_cast<int>(proto->name8.size()) > 0)
    {
        desc->name = (char *)operator new(static_cast<int>(proto->name8.size()) + 1);
        if (desc->name)
        {
            strcpy((char *)desc->name, proto->name8.ToNarrow().c_str());
        }
    }
    desc->shapeFlags |= unk20 ? 7 : 0;
    desc->meshFlags = ((MeshShapePrototype *)proto)->smoothSphereCollisions == 1;
    MemoryStream *data = ((MeshShapePrototype *)proto)->GetMesh();
    NxTriangleMesh *mesh = PhysicsManager::Get()->CreateTriangleMesh(data);
    Math::Matrix4x4f pose;
    desc->localPose = ToNxMat34(proto->GetLocalPose(&pose)->m);
    desc->meshData = mesh;
    triangleMeshes.push_back(mesh);
    out->push_back((NxShapeDesc *const &)desc);
    PhysicsManager::Get()->Unlock();
    mutex->Unlock();
}

// FUNCTION: 0x0081FB50
void Physics::PhysicsActor::MakeConvexShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out, ShapePrototype *proto)
{
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    __assume(owner != 0);
    Multithreading::Mutex *mutex = &owner->mutex;
    mutex->Lock(-1);
    PhysicsManager::Get()->Lock(1);
    NxConvexShapeDesc *desc = new NxConvexShapeDesc;
    if (static_cast<int>(proto->name8.size()) > 0)
    {
        desc->name = (char *)operator new(static_cast<int>(proto->name8.size()) + 1);
        if (desc->name)
        {
            strcpy((char *)desc->name, proto->name8.ToNarrow().c_str());
        }
    }
    desc->shapeFlags |= unk20 ? 7 : 0;
    desc->meshFlags = ((MeshShapePrototype *)proto)->smoothSphereCollisions == 1;
    MemoryStream *data = ((MeshShapePrototype *)proto)->GetMesh();
    NxConvexMesh *mesh = PhysicsManager::Get()->CreateConvexMesh(data);
    Math::Matrix4x4f pose;
    desc->localPose = ToNxMat34(proto->GetLocalPose(&pose)->m);
    desc->meshData = mesh;
    convexMeshes.push_back(mesh);
    out->push_back((NxShapeDesc *const &)desc);
    PhysicsManager::Get()->Unlock();
    mutex->Unlock();
}

// FUNCTION: 0x0081FD90
void Physics::PhysicsActor::AddShapesOf(NxActor *actor)
{
    unsigned int count = actor->getNbShapes();
    NxShape *const *list = actor->getShapes();
    for (unsigned int i = 0; i < count; ++i)
    {
        ShapeRef shape;
        shape.ptr = list[i];
        shapes.push_back(shape);
    }
}

// FUNCTION: 0x0081FDF0
void Physics::PhysicsActor::CreateJoints()
{
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);

    unsigned int count = jointPrototypes.size();
    for (unsigned int i = 0; i < count; i++)
    {
        void *other = object->FindActorBySimulatableNodeName(&jointPrototypes[i]->name);
        Joint *joint = (Joint *)jointPrototypes[i]->CreateJoint((ActorRef *)this, (ActorRef *)other);
        if (joint != 0)
            joints.push_back(joint);
    }
    jointPrototypes.Clear(false);
    PhysicsManager::Get()->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x0081FF00
void Physics::PhysicsActor::CreateLinkedObjects()
{
    PhysicsScene *owner = (PhysicsScene *)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);

    unsigned int count = linkedObjectPrototypes.size();
    for (unsigned int i = 0; i < count; i++)
    {
        void *other = object->FindActorBySimulatableNodeName((char *)linkedObjectPrototypes[i] + 8);
        void *linked = linkedObjectPrototypes[i]->Create(this, other);
        if (linked != 0)
            linkedObjects.push_back(linked);
    }
    linkedObjectPrototypes.Clear(false);
    PhysicsManager::Get()->Unlock();
    owner->mutex.Unlock();
}

// FUNCTION: 0x00820010
void Physics::PhysicsActor::GetJointsWithActor(PhysicsActor *actor, void *out)
{
    // the caller's list of joints (std::vector<Joint*>::push_back is out of line
    // in this file, this one inline)
    std::vector<IPhysicsJoint *> &found = *(std::vector<IPhysicsJoint *> *)out;
    for (unsigned i = 0; i < joints.size(); ++i)
    {
        void *a;
        void *b;
        joints[i]->GetActors(&a, &b);
        if (a == actor || b == actor)
        {
            Joint *joint = joints[i];
            found.push_back(joint);
        }
    }
}

// FUNCTION: 0x00820120
void Physics::PhysicsActor::CreateTriggerShapes(float margin)
{
    ECBase::ECDynArray<ShapeRef> *sh = &triggerShapes;
    unsigned count = sh->InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        ShapeRef *slot = &(*sh)[i];
        slot->ptr->getActor().releaseShape(*slot->ptr);
    }
    sh->resize(0);
    unsigned count2 = shapes.size();
    unsigned i = 0;
    if (count2 > 0)
        do
        {
            ShapeRef *slot = &shapes[i];
            NxShapeDesc *desc = MakeTriggerBoxShapeDesc(slot->ptr, margin);
            if (desc)
            {
                char *name = (char *)::operator new(8);
                desc->name = name;
                if (name)
                    memcpy(name, "Trigger", 8);
                desc->group = 3;
                desc->mass = -1.0f;
                desc->groupsMask = slot->ptr->getGroupsMask();
                desc->shapeFlags |= 7;
                NxShape *shape = slot->ptr->getActor().createShape(*desc);
                ShapeRef storedShape;
                storedShape.ptr = shape;
                SetShapeVolume(shape, GetShapeVolume(slot->ptr));
                SetShapeOwner(shape, GetShapeOwner(slot->ptr));
                SetShapeAllowEmitterSpawn(shape, GetShapeAllowEmitterSpawn(slot->ptr));
                triggerShapes.push_back(storedShape);
                delete desc;
            }
            ++i;
        } while (i < count2);
}

// FUNCTION: 0x008202E0
Physics::PhysicsActor *Physics::PhysicsActor::DeletingDestructor(unsigned char flags)
{
    this->PhysicsActor::~PhysicsActor();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// FUNCTION: 0x00820300
bool Physics::PhysicsActor::CreateShapeDesc(ECBase::ECDynArray<NxShapeDesc *> *out, ShapePrototype *proto)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene *scene = (PhysicsScene *)this->scene->nxScene->userData;
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    bool ok = true;
    switch (proto->kind)
    {
    case 2:
        ok = MakeBoxShapeDesc(out, proto);
        break;
    case 3:
        ok = MakeCapsuleShapeDesc(out, proto);
        break;
    case 1:
        ok = MakeSphereShapeDesc(out, proto);
        break;
    case 5:
        MakeTriangleMeshShapeDesc(out, proto);
        break;
    case 4:
        MakeConvexShapeDesc(out, proto);
        break;
    }
    if (!ok)
    {
        PhysicsManager::Get()->Unlock();
        scene->mutex.Unlock();
        return false;
    }
    if (proto->b71 == 1)
    {
        PhysicsScene *owner = this->scene;
        unsigned int materialIndex = owner->materialNames.map[proto->name74];
        NxShapeDesc *sd = out->Back();
        sd->materialIndex = (unsigned short)materialIndex;
    }
    if (proto->collisionMask != 0)
    {
        NxShapeDesc *sd = out->Back();
        const NxGroupsMask &oldMask = sd->groupsMask;
        NxGroupsMask mask;
        memcpy((void *)&mask, &oldMask, sizeof(mask));
        mask.bits0 |= proto->collisionMask;
        mask.bits1 = 0;
        mask.bits2 = 0;
        mask.bits3 = 0;
        sd = out->Back();
        sd->groupsMask = mask;
    }
    unsigned int group = proto->collisionGroup;
    NxShapeDesc *sd = out->Back();
    sd->group = (unsigned short)group;
    PhysicsManager::Get()->Unlock();
    scene->mutex.Unlock();
    return true;
}

// FUNCTION: 0x00820470
bool Physics::PhysicsActor::Create(RigidBodyPrototype *proto, void *owner, int group, bool forceStatic)
{
    ISimulatableNode *ownerNode = static_cast<ISimulatableNode *>(owner);
    unk20 = forceStatic;
    unk40 = TypeOf(proto);
    name = proto->GetName();
    jointPrototypes = proto->joints;
    node = ownerNode;

    ECBase::ECDynArray<RigidBodyPrototype *> bodies;
    if (proto->bodyType == 2 && proto->shapes.size() > 1)
    {
        proto->SplitByShape(bodies);
    }
    else
    {
        bodies.push_back(proto);
    }

    bool failed = false;
    for (unsigned int i = 0; i < bodies.size(); ++i)
    {
        RigidBodyPrototype *body = bodies[i];
        ECBase::ECDynArray<ShapePrototype *> &prototypes = body->shapes;
        ECBase::ECDynArray<NxShapeDesc *> shapeDescs;
        NxActorDesc_Template<PhysicsAllocator> desc;
        desc.globalPose.t = ToNxVec3(PositionOf(proto));
        bool shapesOK = true;
        for (ShapePrototype **it = prototypes.Begin(); it != prototypes.End(); ++it)
        {
            if (!CreateShapeDesc(&shapeDescs, *it))
            {
                shapesOK = false;
                continue;
            }
            NxShapeDesc *shape = shapeDescs.Back();
            if (group == 5)
            {
                shape->group = 5;
            }
            else if (group == 3)
            {
                shape->group = 3;
            }
            else if (group == 8)
            {
                shape->group = 8;
            }
            AddDescShape(desc, shape);
        }
        if (!shapesOK)
        {
            ownerNode->GetOwnerSimulatable()->GetAnimatable();
        }
        if (desc.shapes.size() == 0)
        {
            continue;
        }

        NxBodyDesc bodyDesc;
        if (!unk20 && body->bodyType != 2)
        {
            desc.body = &bodyDesc;
            desc.density = body->density;
            if (desc.density == 0.0f)
            {
                desc.density = 9.999999974752427e-07f;
            }
        }
        else
        {
            desc.body = 0;
        }
        desc.flags |= RespondsTo(body) ? 0 : NX_AF_DISABLE_RESPONSE;
        if (node)
        {
            Math::Matrix4x4f pose;
            node->GetWorldMatrix(&pose);
            desc.globalPose = ToNxMat34((float *)&pose);
        }
        desc.flags |= NX_AF_USER_ACTOR_PAIR_FILTERING;
        desc.group = (NxActorGroup)group;
        unk48 = group;

        int len = (int)body->GetName().size();
        if (len > 0)
        {
            desc.name = new char[len + 1];
            if (desc.name)
            {
                strcpy(const_cast<char *>(desc.name), body->GetName().ToNarrow().c_str());
            }
        }

        PhysicsScene *lockScene = scene;
        lockScene->mutex.Lock(-1);
        PhysicsManager::Get()->Lock(true);
        NxActor *actor = scene->nxScene->createActor(desc);
        if (!actor)
        {
            failed = true;
            continue;
        }
        actor->resetUserActorPairFiltering();
        unsigned int id = 0;
        if (node)
        {
            ISimulatable *sim = node->GetOwnerSimulatable();
            if (sim)
            {
                id = sim->vf20();
            }
        }
        SetActorObjectId(actor, id);
        SetActorOwner(actor, this);
        AddShapesOf(actor);

        unsigned int count = prototypes.size();
        NxShape *const *actorShapes = actor->getShapes();
        if (count == actor->getNbShapes())
        {
            for (unsigned int j = 0; j < count; ++j)
            {
                SetShapeOwner(actorShapes[j], this);
                float volume = prototypes[j]->volume;
                SetShapeVolume(actorShapes[j], volume);
                unsigned char allow = prototypes[j]->allowEmitterSpawn;
                SetShapeAllowEmitterSpawn(actorShapes[j], allow);
            }
        }
        if (IsKinematic())
        {
            actor->raiseBodyFlag(NX_BF_KINEMATIC);
        }
        shapeDescs.DeleteAll(true);
        PhysicsScene *currentScene = scene;
        PhysicsManager::Get()->Unlock();
        currentScene->mutex.Unlock();
        nxActors.push_back(actor);
    }
    if (bodies[0] != proto)
    {
        bodies.DeleteAll(false);
    }
    if (IsDynamic())
    {
        scene->AddDynamicActor(this);
    }
    return failed;
}
