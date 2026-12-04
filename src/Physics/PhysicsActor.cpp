#include "Physics/PhysicsActor.h"

// This specialization is called out of line for the box and capsule names.
template __declspec(noinline) ECBase::PoolCharString::~basic_string();
#include "Physics/ISimulatableNode.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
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
#include <intrin.h>
#include <xmmintrin.h>
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "GeodesicSphere.h"
#include "ECBase/ECDynArrayOps.h"

namespace Physics
{
void *__cdecl FromNxMat34(void *outMatrix, void *nxMat34);
}

namespace Physics
{
NxVec3 ToNxVec3(const float *v);
}

namespace Physics
{
int ToNxEnum(int *mode);
}

// VC8 returns ToNarrow's string through a caller-provided result slot.
typedef ECBase::PoolCharString *(ECBase::ECString::*NarrowInto)(ECBase::PoolCharString *) const;

namespace Physics
{
NxMat34 __cdecl ToNxMat34(const float *);
}

template __declspec(noinline) void std::vector<NxShape *>::push_back(NxShape *const &value);

template __declspec(noinline) void std::vector<NxShape *>::resize(size_type count);

namespace Physics
{
NxShapeDesc *__fastcall MakeTriggerBoxShapeDesc(NxShape *const &shape, float margin);
}

namespace Physics
{
float __cdecl GetShapeVolume(NxShape *shape);
}

namespace Physics
{
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);
}

namespace Physics
{
void *__cdecl GetShapeOwner(NxShape *shape);
}

namespace Physics
{
void __cdecl SetShapeVolume(NxShape *shape, float volume);
}

namespace Physics
{
void __cdecl SetShapeAllowEmitterSpawn(NxShape *shape, unsigned char allow);
}

namespace Physics
{
void __cdecl SetShapeOwner(NxShape *shape, void *owner);
}

namespace Physics
{
void __cdecl SetActorRoomId(NxActor *actor, int roomId);
}

namespace Physics
{
void __cdecl DestroyActorUserRecord(NxActor *actor);
}

namespace Physics
{
void __cdecl DestroyShapeUserRecord(NxShape *shape);
}

namespace Physics
{
void *__cdecl ToNxQuat(void *out, void *in); // 0x00837A00
unsigned int s_randomSeed;                   // 0x00C398A0
// 0x0081CE60: the callers pass this in ecx, which the body does not read
float *__stdcall GetRandomPointInShape(float *out, NxShape *shape);
typedef float *(__thiscall *ShapeSampler)(PhysicsActor *, float *, NxShape *);
// 0x0081CC30: the shape slot in ecx, the result string on the stack
ECBase::ECString &GetShapeName(ECBase::ECString *out);
typedef ECBase::ECString &(__thiscall *ShapeNameGetter)(NxShape **, ECBase::ECString *);
} // namespace Physics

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
} // namespace Physics

// FUNCTION: 0x0081CE60
float *__stdcall Physics::GetRandomPointInShape(float *out, NxShape *shape)
{
    if (!shape)
    {
        const Vector3 &z = reinterpret_cast<const Vector3 &>(Vector3f::Zero());
        out[0] = z.x;
        out[1] = z.y;
        out[2] = z.z;
        return out;
    }
    if (shape->isBox())
    {
        NxBoxShape *p = shape->isBox();
        Math::Vector4f lo, hi;
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(
            &lo, p->getGlobalPosition());
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(&hi,
                                                                                                   p->getDimensions());
        unsigned int s1 = s_randomSeed * 0x343fd + 0x269ec3, s2 = s1 * 0x343fd + 0x269ec3, s3 = s2 * 0x343fd + 0x269ec3;
        s_randomSeed = s3;
        int x = (s3 >> 16) & 0x7fff, y = (s2 >> 16) & 0x7fff, z = (s1 >> 16) & 0x7fff;
        out[0] = (float)(x * 6.103701889514923e-05 - 1.0) * hi.x + lo.x;
        out[1] = (float)(y * 6.103701889514923e-05 - 1.0) * hi.y + lo.y;
        out[2] = (float)((float)z * 6.103701889514923e-05 - 1.0) * hi.z + lo.z;
        return out;
    }
    if (shape->isCapsule())
    {
        NxCapsule cap;
        shape->isCapsule()->getWorldCapsule(cap);
        Math::Vector4f lo, hi;
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(&lo, cap.p0);
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(&hi, cap.p1);
        float a = RandomUnitFloat();
        float b = RandomUnitFloat() * cap.radius;
        float c = 1.0f - a;
        Math::Vector4f v40;
        ScaleInto(v40, *(const Vector3f *)&hi, c);
        Math::Vector4f v50 = Scale(*(const Vector3f *)&lo, a);
        const Vector3 *v = (const Vector3 *)GetGeodesicSphere()->GetRandomVertex();
        Math::Vector4f v30 = Scale(*v, b);
        *(__m128 *)out = _mm_add_ps(_mm_add_ps(*(__m128 *)&v50, *(__m128 *)&v40), *(__m128 *)&v30);
        return out;
    }
    if (shape->isSphere())
    {
        NxSphere sphere;
        shape->isSphere()->getWorldSphere(sphere);
        Math::Vector4f center;
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(&center,
                                                                                                   sphere.center);
        float radius = sphere.radius;
        float a = RandomUnitFloat();
        const Vector3 *v = (const Vector3 *)GetGeodesicSphere()->GetRandomVertex();
        float t = a * radius;
        Math::Vector4f vec;
        ScaleInto(vec, *v, t);
        *(__m128 *)out = _mm_add_ps(*(__m128 *)&center, *(__m128 *)&vec);
        return out;
    }
    const Vector3 &z = reinterpret_cast<const Vector3 &>(Vector3f::Zero());
    out[0] = z.x;
    out[1] = z.y;
    out[2] = z.z;
    return out;
}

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
    NxMat34 buffer(false);
    unsigned i = 0;
    while (i < nxActors.size())
    {
        if (scene->simulationEnabled)
        {
            NxActor **p = &nxActors[i];
            NxMat34 *m = reinterpret_cast<NxMat34 *(__cdecl *)(NxMat34 *, const float *)>(&ToNxMat34)(&buffer, pose);
            PhysicsScene *s = ((PhysicsScene *volatile &)scene);
            _ReadWriteBarrier();
            s->MoveActorGlobalPose(*p, *m);
            ++i;
        }
        else
        {
            NxActor **p = &nxActors[i];
            NxMat34 *m = reinterpret_cast<NxMat34 *(__cdecl *)(NxMat34 *, const float *)>(&ToNxMat34)(&buffer, pose);
            PhysicsScene *s = ((PhysicsScene *volatile &)scene);
            _ReadWriteBarrier();
            s->SetActorGlobalPose(*p, *m);
            ++i;
        }
    }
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
    // 0x0081CE60 is called with ecx = this, which it does not read
    // HACK(0x0081E970): 0x0081CE60 is a free __stdcall function called with the actor in ecx (dev/hack-matches.tsv)
    reinterpret_cast<ShapePointSampler>(&GetRandomPointInShape)(this, out, actor->getShapes()[shapeIndex]);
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
        for (NxShape **it = shapes.Begin(); it != shapes.End(); ++it)
        {
            // the slot holds the shape pointer a ShapeRef wraps
            if (reinterpret_cast<ShapeRef *>(it)->GetShapeName(&s) == wanted)
            {
                ShapeRef found;
                found.ptr = *it;
                return found;
            }
        }
    }
    return ShapeRef();
}

// FUNCTION: 0x0081ED00 ECBase::ECDynArray<NxShapeDesc*>::Back
template NxShapeDesc *&ECBase::ECDynArray<NxShapeDesc *>::Back();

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
bool Physics::PhysicsActor::IsKinematic()
{
    return unk40 == 1;
}

// FUNCTION: 0x0081F0E0
bool Physics::PhysicsActor::IsStatic()
{
    return unk40 == 2;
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
                int storage[sizeof(ECBase::PoolCharString) / sizeof(int)];
                ECBase::PoolCharString *buffer = reinterpret_cast<ECBase::PoolCharString *>(storage);
                NarrowInto convert = reinterpret_cast<NarrowInto>(&ECBase::ECString::ToNarrow);
                const char *src = (proto->name8.*convert)(buffer)->c_str();
                char *dst = (char *)p->name;
                char c;
                do
                {
                    c = *src++;
                    *dst++ = c;
                } while (c);
                buffer->~basic_string();
            }
        }
        p->shapeFlags |= unk20 ? 7u : 0u;
        p->dimensions = ToNxVec3(&dims.x);
        Math::Matrix4x4f pose;
        p->localPose =
            ToNxMat34((float *)((proto->*reinterpret_cast<Math::Matrix4x4f *(ShapePrototype::*)(Math::Matrix4x4f *)>(
                                             &ShapePrototype::GetLocalPose))(&pose)));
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
            int raw[12];
            int len = static_cast<int>(proto->name8.size());
            if (len > 0)
            {
                desc->name = (char *)::operator new(len + 1);
                if (desc->name)
                {
                    ECBase::PoolCharString *buffer = reinterpret_cast<ECBase::PoolCharString *>(raw);
                    NarrowInto convert = reinterpret_cast<NarrowInto>(&ECBase::ECString::ToNarrow);
                    const char *src = (proto->name8.*convert)(buffer)->c_str();
                    char *dst = (char *)desc->name;
                    while (true)
                    {
                        char c = *src;
                        *dst = c;
                        ++src;
                        ++dst;
                        if (!c)
                            break;
                    }
                    buffer->~basic_string();
                }
            }
            desc->radius = capsule->radius;
            desc->height = capsule->height;
            desc->localPose = *reinterpret_cast<NxMat34 *(__cdecl *)(void *, const float *)>(&ToNxMat34)(
                raw, (float *)(proto->*reinterpret_cast<Math::Matrix4x4f *(ShapePrototype::*)(Math::Matrix4x4f *)>(
                                           &ShapePrototype::GetLocalPose))(&pose));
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
            int raw[sizeof(ECBase::PoolCharString) / sizeof(int)];
            ECBase::PoolCharString *buffer = reinterpret_cast<ECBase::PoolCharString *>(raw);
            NarrowInto convert = reinterpret_cast<NarrowInto>(&ECBase::ECString::ToNarrow);
            const char *src = (proto->name8.*convert)(buffer)->c_str();
            char *dst = (char *)p->name;
            char c;
            do
            {
                c = *src++;
                *dst++ = c;
            } while (c);
            if (buffer->capacity() >= 16)
                ::operator delete(const_cast<char *>(buffer->data()));
        }
    }
    p->radius = static_cast<SphereShapePrototype *>(proto)->radius;
    Math::Matrix4x4f pose;
    p->localPose =
        ToNxMat34((float *)((proto->*reinterpret_cast<Math::Matrix4x4f *(ShapePrototype::*)(Math::Matrix4x4f *)>(
                                         &ShapePrototype::GetLocalPose))(&pose)));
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
    int raw[12];
    if (static_cast<int>(proto->name8.size()) > 0)
    {
        desc->name = (char *)operator new(static_cast<int>(proto->name8.size()) + 1);
        if (desc->name)
        {
            ECBase::PoolCharString *buffer = reinterpret_cast<ECBase::PoolCharString *>(raw);
            NarrowInto convert = reinterpret_cast<NarrowInto>(&ECBase::ECString::ToNarrow);
            const char *src = (proto->name8.*convert)(buffer)->c_str();
            char *dst = (char *)desc->name;
            char c;
            do
            {
                c = *src++;
                *dst++ = c;
            } while (c);
            if (buffer->capacity() >= 16)
                ::operator delete(const_cast<char *>(buffer->data()));
        }
    }
    desc->shapeFlags |= unk20 ? 7 : 0;
    desc->meshFlags = ((MeshShapePrototype *)proto)->smoothSphereCollisions == 1;
    MemoryStream *data = ((MeshShapePrototype *)proto)->GetMesh();
    NxTriangleMesh *mesh = PhysicsManager::Get()->CreateTriangleMesh(data);
    Math::Matrix4x4f pose;
    desc->localPose = *reinterpret_cast<NxMat34 *(__cdecl *)(void *, const float *)>(&ToNxMat34)(
        raw, (float *)((proto->*reinterpret_cast<Math::Matrix4x4f *(ShapePrototype::*)(Math::Matrix4x4f *)>(
                                    &ShapePrototype::GetLocalPose))(&pose)));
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
    int raw[12];
    if (static_cast<int>(proto->name8.size()) > 0)
    {
        desc->name = (char *)operator new(static_cast<int>(proto->name8.size()) + 1);
        if (desc->name)
        {
            ECBase::PoolCharString *buffer = reinterpret_cast<ECBase::PoolCharString *>(raw);
            NarrowInto convert = reinterpret_cast<NarrowInto>(&ECBase::ECString::ToNarrow);
            const char *src = (proto->name8.*convert)(buffer)->c_str();
            char *dst = (char *)desc->name;
            char c;
            do
            {
                c = *src++;
                *dst++ = c;
            } while (c);
            if (buffer->capacity() >= 16)
                ::operator delete(const_cast<char *>(buffer->data()));
        }
    }
    desc->shapeFlags |= unk20 ? 7 : 0;
    desc->meshFlags = ((MeshShapePrototype *)proto)->smoothSphereCollisions == 1;
    MemoryStream *data = ((MeshShapePrototype *)proto)->GetMesh();
    NxConvexMesh *mesh = PhysicsManager::Get()->CreateConvexMesh(data);
    Math::Matrix4x4f pose;
    desc->localPose = *reinterpret_cast<NxMat34 *(__cdecl *)(void *, const float *)>(&ToNxMat34)(
        raw, (float *)((proto->*reinterpret_cast<Math::Matrix4x4f *(ShapePrototype::*)(Math::Matrix4x4f *)>(
                                    &ShapePrototype::GetLocalPose))(&pose)));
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
        NxShape *shape = list[i];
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
    ECBase::ECDynArray<NxShape *> *sh = &triggerShapes;
    unsigned count = sh->InlineSize();
    for (unsigned i = 0; i < count; ++i)
    {
        NxShape **slot = &(*sh)[i];
        (*slot)->getActor().releaseShape(**slot);
    }
    sh->resize(0);
    unsigned count2 = shapes.size();
    unsigned i = 0;
    if (count2 > 0)
        do
        {
            NxShape **slot = &shapes[i];
            NxShapeDesc *desc = MakeTriggerBoxShapeDesc(*slot, margin);
            if (desc)
            {
                char *name = (char *)::operator new(8);
                desc->name = name;
                if (name)
                    memcpy(name, "Trigger", 8);
                desc->group = 3;
                desc->mass = -1.0f;
                desc->groupsMask = (*slot)->getGroupsMask();
                desc->shapeFlags |= 7;
                NxShape *shape = (*slot)->getActor().createShape(*desc);
                NxShape *storedShape = shape;
                SetShapeVolume(shape, GetShapeVolume(*slot));
                SetShapeOwner(shape, GetShapeOwner(*slot));
                SetShapeAllowEmitterSpawn(shape, GetShapeAllowEmitterSpawn(*slot));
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
    if (reinterpret_cast<const unsigned char &>(proto->b71) == 1)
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

// FUNCTION: 0x0081D190
void __stdcall Physics::GetRandomPointAndNormalInShape(NxShape *shape, Vector3f *outPoint, Vector3f *outNormal)
{
    if (!shape)
    {
        outPoint->simd = *(const __m128 *)&reinterpret_cast<const Vector3 &>(Vector3f::Zero());
        outNormal->simd = Vector3f::UnitZ().simd;
    }
    if (shape->isBox())
    {
        NxBoxShape *box = shape->isBox();
        Math::Vector4f center, extent, axisX, axisY, axisZ;
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(
            &center, box->getGlobalPosition());
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(
            &extent, box->getDimensions());
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(
            &axisX, box->getGlobalOrientation().getColumn(0));
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(
            &axisY, box->getGlobalOrientation().getColumn(1));
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(
            &axisZ, box->getGlobalOrientation().getColumn(2));
        unsigned int side = Random15();
        float u = (float)(Random15() * 6.103701889514923e-05 - 1.0);
        float v = (float)((float)Random15() * 6.103701889514923e-05 - 1.0);
        switch (side % 6)
        {
        case 0:
            outPoint->x = center.x - extent.x;
            outPoint->y = extent.y * u + center.y;
            outPoint->z = extent.z * v + center.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisX);
            return;
        case 1:
            outPoint->x = extent.x + center.x;
            outPoint->y = extent.y * u + center.y;
            outPoint->z = extent.z * v + center.z;
            *outNormal = Normal(*(const Vector3f *)&axisX);
            return;
        case 2:
            outPoint->x = extent.x * u + center.x;
            outPoint->y = center.y - extent.y;
            outPoint->z = extent.z * v + center.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisY);
            return;
        case 3:
            outPoint->x = extent.x * u + center.x;
            outPoint->y = extent.y + center.y;
            outPoint->z = extent.z * v + center.z;
            *outNormal = Normal(*(const Vector3f *)&axisY);
            return;
        case 4:
            outPoint->x = extent.x * u + center.x;
            outPoint->y = extent.y * v + center.y;
            outPoint->z = center.z - extent.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisZ);
            return;
        case 5:
            outPoint->x = extent.x * u + center.x;
            outPoint->y = extent.y * v + center.y;
            outPoint->z = extent.z + center.z;
            *outNormal = Normal(*(const Vector3f *)&axisZ);
            return;
        }
    }
    else if (shape->isCapsule())
    {
        NxCapsule capsule;
        shape->isCapsule()->getWorldCapsule(capsule);
        Math::Vector4f p0, p1;
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(&p0, capsule.p0);
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(&p1, capsule.p1);
        float capsuleRadius = capsule.radius;
        float segmentLength = Length(*(const Vector3f *)&p1 - *(const Vector3f *)&p0);
        float t = RandomUnit();
        float radius = RandomUnit() * capsule.radius;
        Vector3f point = *static_cast<const Vector3f *>(GetGeodesicSphere()->GetRandomVertex()) * radius +
                         (*(const Vector3f *)&p0 * t + Scaled(*(const Vector3f *)&p1, 1.0f - t));
        Vector3f normal;
        if (segmentLength > 0.0f)
        {
            float projection = ((point.x - p0.x) * (p1.x - p0.x) + (point.y - p0.y) * (p1.y - p0.y) +
                                (point.z - p0.z) * (p1.z - p0.z)) /
                               (segmentLength * segmentLength);
            // min(1.0f, max(projection, 0.0f)) as the macros expand: the max is evaluated twice
            projection =
                1.0f < (projection > 0.0f ? projection : 0.0f) ? 1.0f : (projection > 0.0f ? projection : 0.0f);
            Vector3f nearest(p0.x + (p1.x - p0.x) * projection, p0.y + (p1.y - p0.y) * projection,
                             p0.z + (p1.z - p0.z) * projection);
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
        Math::Vector4f center;
        reinterpret_cast<Math::Vector4f *(__cdecl *)(Math::Vector4f *, const NxVec3 &)>(&ToNxVec3)(&center,
                                                                                                   sphere.center);
        Vector3f point = *(const Vector3f *)&center +
                         Scaled(*static_cast<const Vector3f *>(GetGeodesicSphere()->GetRandomVertex()), sphere.radius);
        *outPoint = point;
        *outNormal = Vector3::Normalized(point - *(const Vector3f *)&center);
    }
    else
    {
        outPoint->simd = *(const __m128 *)&reinterpret_cast<const Vector3 &>(Vector3f::Zero());
        outNormal->simd = Vector3f::UnitZ().simd;
    }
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

int Physics::PhysicsActor::GetUnk48()
{
    return unk48;
}

int Physics::PhysicsActor::Slot32()
{
    return unk44;
}

ECBase::ECString *Physics::PhysicsActor::GetName()
{
    return &name;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
