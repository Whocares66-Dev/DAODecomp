// The original translation unit of the object 0x0081DD10..0x00820E20 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif

#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatableNode.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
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

NxVec3 ToNxVec3(const float *v);

int ToNxEnum(int *mode);

NxMat34 __cdecl ToNxMat34(const float *);

} // namespace Physics

template __declspec(noinline) void std::vector<NxShape *>::push_back(NxShape *const &value);

template __declspec(noinline) void std::vector<NxShape *>::resize(size_type count);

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

extern unsigned int s_randomSeed; // 0x00C398A0

} // namespace Physics

#pragma include_alias("NxMat34.h", "../../foundation/include/NxMat34.h")

namespace Physics
{
unsigned int __cdecl GetActorObjectId(NxActor *actor); // 0x0081C970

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

#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DTextureCubeMap.h"

namespace D3DDriver
{
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}

void *GetScratchTexture(int width, int height, unsigned format, unsigned pool);

void *GetScratchTexture(int w, int h, unsigned format, IDirect3DDevice9 *device);

} // namespace D3DDriver

typedef int(__stdcall *CreateCubeTextureFn)(IDirect3DDevice9 *self, unsigned edgeLength, unsigned levels,
                                            unsigned usage, unsigned format, unsigned pool,
                                            IDirect3DCubeTexture9 **ppCubeTexture, void **pSharedHandle);

typedef void *(__thiscall *ManagerVfn)(void *self);

typedef void(__stdcall *LockFace5Fn)(void *self, unsigned, unsigned, unsigned, unsigned);

typedef void(__stdcall *LockFace6Fn)(void *self, unsigned, unsigned, unsigned, unsigned, unsigned);

namespace D3DDriver
{
void *GetScratchTexture(int w, int h, unsigned format, unsigned usage);

}

__forceinline unsigned CubeFaceFlags(unsigned a)
{
    return ((a & 1) ? 0x2000 : 0) | ((a & 2) ? 0x0010 : 0) | ((a & 4) ? 0x4000 : 0) | ((a & 8) ? 0x8000 : 0) |
           ((a & 0x10) ? 0x1000 : 0) | ((a & 0x20) ? 0x0800 : 0);
}

namespace D3DDriver
{
void *GetScratchTexture(int w, int h, unsigned format, void *device);

}

#pragma include_alias(                                                                                                 \
    "NxConvexForceFieldShapeDesc.h",                                                                                   \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Physics/include/NxConvexForceFieldShapeDesc.h")
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Math/Matrix4x4f.h"
#include "Multithreading/Mutex.h"
#include "Physics/ISimulatable.h"
#include "Physics/RigidBodyPrototype.h"
#include "Physics/PhysicsAllocator.h"

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);

NxMat34 __cdecl ToNxMat34(const float *m);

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

// FUNCTION: 0x0081F0F0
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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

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
