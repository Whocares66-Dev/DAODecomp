#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatableNode.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h",                                                                                     \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/ShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/JointPrototype.h"
#include <string.h>
#include "Physics/PhysicsManager.h"
#include <intrin.h>

namespace Physics
{
void* __cdecl FromNxMat34(void* outMatrix, void* nxMat34);
}

namespace Physics
{
NxVec3 ToNxVec3(const float* v);
}

namespace Physics
{
NxForceMode ToNxEnum(int* mode);
}

struct ShapeNameBuffer {
    int unk0;
    union {
        char* ptr;
        int buf[4];
    } u;
    int size;
    unsigned cap;
    ShapeNameBuffer* FUN_004C3AE0(ShapeNameBuffer*);
};

template <> void std::vector<NxShapeDesc*>::push_back(NxShapeDesc* const& value);

namespace Physics
{
NxMat34 __cdecl ToNxMat34(const float*);
}

template <> void std::vector<NxTriangleMesh*>::push_back(NxTriangleMesh* const& value);

namespace Physics
{
NxMat34* __cdecl ToNxMat34(void*, const float*);
}

template <> void std::vector<NxConvexMesh*>::push_back(NxConvexMesh* const& value);

template <> void std::vector<NxShape*>::push_back(NxShape* const& value);

template <> void std::vector<Physics::Joint*>::push_back(Physics::Joint* const& value);

template <> void std::vector<NxShape*>::resize(size_type count);

namespace Physics
{
NxShapeDesc* __fastcall MakeTriggerBoxShapeDesc(NxShape* const& shape, float margin);
}

namespace Physics
{
float __cdecl GetShapeVolume(NxShape* shape);
}

namespace Physics
{
unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape* shape);
}

namespace Physics
{
void* __cdecl GetShapeOwner(NxShape* shape);
}

namespace Physics
{
void __cdecl SetShapeVolume(NxShape* shape, float volume);
}

namespace Physics
{
void __cdecl SetShapeAllowEmitterSpawn(NxShape* shape, unsigned char allow);
}

namespace Physics
{
void __cdecl SetShapeOwner(NxShape* shape, void* owner);
}

namespace Physics
{
NxMat34* __cdecl ToNxMat34(NxMat34* out, const float* matrix);
}

namespace Physics
{
void __cdecl SetActorRoomId(NxActor* actor, int roomId);
}

namespace Physics
{
void __cdecl DestroyActorUserRecord(NxActor* actor);
}

namespace Physics
{
void __cdecl DestroyShapeUserRecord(NxShape* shape);
}

// From src/Physics/PhysicsActor.cpp
// FUNCTION: 0x0081CD70
void Physics::PhysicsActor::ReleaseOwner()
{
    if (node != 0) {
        node->ClearPhysicsActor();
        node = 0;
    }
}

// From src/Physics/0x0081CD90_Physics_PhysicsActor_RemoveFromScene.cpp
// FUNCTION: 0x0081CD90
void Physics::PhysicsActor::RemoveFromScene()
{
    if (object != 0) {
        object->RemoveActor(this);
        object = 0;
    }
}

// From src/Physics/0x0081CDB0_Physics_PhysicsActor_GetOwnerSimulatable.cpp
// FUNCTION: 0x0081CDB0
int Physics::PhysicsActor::GetOwnerSimulatable()
{
    if (!unk20 && node != 0) {
        return (int)node->GetOwnerSimulatable();
    }
    return 0;
}

// From src/Physics/0x0081CE50_Physics_PhysicsActor_IsDynamic.cpp
// FUNCTION: 0x0081CE50
bool Physics::PhysicsActor::IsDynamic()
{
    return unk40 == 0;
}

// From src/Physics/0x0081DD10_Physics_PhysicsActor_GetGlobalPose.cpp
// FUNCTION: 0x0081DD10
void* Physics::PhysicsActor::GetGlobalPose(void* out)
{
    NxMat34 m = nxActors[0]->getGlobalPose();
    FromNxMat34(out, &m);
    return out;
}

// From src/Physics/0x0081DD70_Physics_PhysicsActor_AddForceAtPos.cpp
// FUNCTION: 0x0081DD70
void Physics::PhysicsActor::AddForceAtPos(const float* force, const float* pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = ToNxEnum(&mode);
    nxActors[0]->addForceAtPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// From src/Physics/0x0081DE30_Physics_PhysicsActor_AddForceAtLocalPos.cpp
// FUNCTION: 0x0081DE30
void Physics::PhysicsActor::AddForceAtLocalPos(const float* force, const float* pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = ToNxEnum(&mode);
    nxActors[0]->addForceAtLocalPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// From src/Physics/0x0081DEF0_Physics_PhysicsActor_AddLocalForceAtPos.cpp
// FUNCTION: 0x0081DEF0
void Physics::PhysicsActor::AddLocalForceAtPos(const float* force, const float* pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = ToNxEnum(&mode);
    nxActors[0]->addLocalForceAtPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// From src/Physics/0x0081DFB0_Physics_PhysicsActor_AddLocalForceAtLocalPos.cpp
// FUNCTION: 0x0081DFB0
void Physics::PhysicsActor::AddLocalForceAtLocalPos(const float* force, const float* pos, int mode)
{
    // the scene that owns this actor's NxScene (its user data)
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 f = ToNxVec3(force);
    NxVec3 p = ToNxVec3(pos);
    NxForceMode m = ToNxEnum(&mode);
    nxActors[0]->addLocalForceAtLocalPos(f, p, m, true);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    owner->mutex.Unlock();
}

// From src/Physics/0x0081E3F0_Physics_PhysicsActor_GetMemoryFootprint.cpp
// FUNCTION: 0x0081E3F0
void Physics::PhysicsActor::GetMemoryFootprint(int* size, int* extra)
{
    *size = 0;
    *extra = 0;
    *size = *size + 0xcc;
    *size = *size + name.size() * 2;
}

// From src/Physics/0x0081EFC0_Physics_PhysicsActor_PhysicsActor.cpp
// FUNCTION: 0x0081EFC0
Physics::PhysicsActor::PhysicsActor(int a, int b)
    : object((PhysicsObject*)a)
    , scene((PhysicsScene*)b)
    , nxActors(0)
    , node(0)
    , unk20(false)
    , name()
    , unk40(-1)
    , unk44(-1)
    , shapes(0)
    , triggerShapes(0)
    , convexMeshes(0)
    , triangleMeshes(0)
    , jointPrototypes(0)
    , linkedObjectPrototypes(0)
    , joints(0)
    , linkedObjects(0)
{
}

// From src/Physics/0x0081F0D0_Physics_PhysicsActor_IsKinematic.cpp
// FUNCTION: 0x0081F0D0
bool Physics::PhysicsActor::IsKinematic()
{
    return unk40 == 1;
}

// From src/Physics/0x0081F0E0_Physics_PhysicsActor_IsStatic.cpp
// FUNCTION: 0x0081F0E0
bool Physics::PhysicsActor::IsStatic()
{
    return unk40 == 2;
}

// From src/Physics/0x0081F730_Physics_PhysicsActor_MakeSphereShapeDesc.cpp
// FUNCTION: 0x0081F730
bool Physics::PhysicsActor::MakeSphereShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto)
{
    if ((*(float*)((char*)proto + 0xe0)) <= 0.0f)
        return false;
    NxSphereShapeDesc* p = new NxSphereShapeDesc;
    if (((ShapeNameBuffer*)&proto->name8)->size > 0) {
        p->name = (char*)operator new(((ShapeNameBuffer*)&proto->name8)->size + 1);
        if (p->name) {
            ShapeNameBuffer tmp;
            ShapeNameBuffer* s = ((ShapeNameBuffer*)&proto->name8)->FUN_004C3AE0(&tmp);
            const char* src;
            if (s->cap >= 16)
                src = s->u.ptr;
            else
                src = (char*)s->u.buf;
            char* dst = (char*)p->name;
            char c;
            do {
                c = *src++;
                *dst++ = c;
            } while (c);
            if (tmp.cap >= 16)
                operator delete(tmp.u.ptr);
        }
    }
    p->radius = (*(float*)((char*)proto + 0xe0));
    Math::Matrix4x4f pose;
    p->localPose
        = ToNxMat34((float*)((proto
                                  ->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(
                                      &ShapePrototype::GetLocalPose))(&pose)));
    p->shapeFlags |= unk20 ? 7 : 0;
    out->push_back((NxShapeDesc*)p);
    return true;
}

// From src/Physics/0x0081F910_Physics_PhysicsActor_MakeTriangleMeshShapeDesc.cpp
// FUNCTION: 0x0081F910
void Physics::PhysicsActor::MakeTriangleMeshShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto)
{
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    __assume(owner != 0);
    Multithreading::Mutex* mutex = &owner->mutex;
    mutex->Lock(-1);
    PhysicsManager::Get()->Lock(1);
    NxTriangleMeshShapeDesc* desc = new NxTriangleMeshShapeDesc;
    int raw[12];
    if (static_cast<int>(proto->name8.size()) > 0) {
        desc->name = (char*)operator new(static_cast<int>(proto->name8.size()) + 1);
        if (desc->name) {
            ShapeNameBuffer& tmp = *(ShapeNameBuffer*)raw;
            ShapeNameBuffer* s = ((ShapeNameBuffer*)&proto->name8)->FUN_004C3AE0(&tmp);
            const char* src = s->cap >= 16 ? s->u.ptr : (char*)s->u.buf;
            char* dst = (char*)desc->name;
            char c;
            do {
                c = *src++;
                *dst++ = c;
            } while (c);
            if (tmp.cap >= 16)
                operator delete(tmp.u.ptr);
        }
    }
    desc->shapeFlags |= unk20 ? 7 : 0;
    desc->meshFlags = ((MeshShapePrototype*)proto)->unk100 == 1;
    MeshShapeData* data = ((MeshShapePrototype*)proto)->GetMesh();
    NxTriangleMesh* mesh = PhysicsManager::Get()->CreateTriangleMesh(data);
    Math::Matrix4x4f pose;
    desc->localPose = *ToNxMat34(raw,
        (float*)((proto
                      ->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(
                          &ShapePrototype::GetLocalPose))(&pose)));
    desc->meshData = mesh;
    triangleMeshes.push_back(mesh);
    out->push_back((NxShapeDesc* const&)desc);
    PhysicsManager::Get()->Unlock();
    mutex->Unlock();
}

// From src/Physics/0x0081FB50_Physics_PhysicsActor_MakeConvexShapeDesc.cpp
// FUNCTION: 0x0081FB50
void Physics::PhysicsActor::MakeConvexShapeDesc(std::vector<NxShapeDesc*>* out, ShapePrototype* proto)
{
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    __assume(owner != 0);
    Multithreading::Mutex* mutex = &owner->mutex;
    mutex->Lock(-1);
    PhysicsManager::Get()->Lock(1);
    NxConvexShapeDesc* desc = new NxConvexShapeDesc;
    int raw[12];
    if (((ShapeNameBuffer*)&proto->name8)->size > 0) {
        desc->name = (char*)operator new(((ShapeNameBuffer*)&proto->name8)->size + 1);
        if (desc->name) {
            ShapeNameBuffer& tmp = *(ShapeNameBuffer*)raw;
            ShapeNameBuffer* s = ((ShapeNameBuffer*)&proto->name8)->FUN_004C3AE0(&tmp);
            const char* src = s->cap >= 16 ? s->u.ptr : (char*)s->u.buf;
            char* dst = (char*)desc->name;
            char c;
            do {
                c = *src++;
                *dst++ = c;
            } while (c);
            if (tmp.cap >= 16)
                operator delete(tmp.u.ptr);
        }
    }
    desc->shapeFlags |= unk20 ? 7 : 0;
    desc->meshFlags = ((MeshShapePrototype*)proto)->unk100 == 1;
    MeshShapeData* data = ((MeshShapePrototype*)proto)->GetMesh();
    NxConvexMesh* mesh = PhysicsManager::Get()->CreateConvexMesh(data);
    Math::Matrix4x4f pose;
    desc->localPose = *ToNxMat34(raw,
        (float*)((proto
                      ->*reinterpret_cast<Math::Matrix4x4f* (ShapePrototype::*)(Math::Matrix4x4f*)>(
                          &ShapePrototype::GetLocalPose))(&pose)));
    desc->meshData = mesh;
    convexMeshes.push_back(mesh);
    out->push_back((NxShapeDesc* const&)desc);
    PhysicsManager::Get()->Unlock();
    mutex->Unlock();
}

// From src/Physics/0x0081FD90_Physics_PhysicsActor_AddShapesOf.cpp
// FUNCTION: 0x0081FD90
void Physics::PhysicsActor::AddShapesOf(NxActor* actor)
{
    unsigned int count = actor->getNbShapes();
    NxShape* const* list = actor->getShapes();
    for (unsigned int i = 0; i < count; ++i) {
        NxShape* shape = list[i];
        shapes.push_back(shape);
    }
}

// From src/Physics/0x0081FDF0_Physics_PhysicsActor_CreateJoints.cpp
// FUNCTION: 0x0081FDF0
void Physics::PhysicsActor::CreateJoints()
{
    PhysicsScene* owner = (PhysicsScene*)scene->nxScene->userData;
    owner->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);

    unsigned int count = jointPrototypes.size();
    for (unsigned int i = 0; i < count; i++) {
        void* other = object->FindActorBySimulatableNodeName(&jointPrototypes[i]->name);
        Joint* joint = (Joint*)jointPrototypes[i]->CreateJoint((ActorRef*)this, (ActorRef*)other);
        if (joint != 0)
            joints.push_back(joint);
    }
    jointPrototypes.Clear(false);
    PhysicsManager::Get()->Unlock();
    owner->mutex.Unlock();
}

// From src/Physics/0x00820120_Physics_PhysicsActor_CreateTriggerShapes.cpp
// FUNCTION: 0x00820120
void Physics::PhysicsActor::CreateTriggerShapes(float margin)
{
    ECBase::ECDynArray<NxShape*>* sh = &triggerShapes;
    unsigned count = sh->InlineSize();
    for (unsigned i = 0; i < count; ++i) {
        NxShape** slot = &(*sh)[i];
        (*slot)->getActor().releaseShape(**slot);
    }
    sh->resize(0);
    unsigned count2 = shapes.size();
    unsigned i = 0;
    if (count2 > 0)
        do {
            NxShape** slot = &shapes[i];
            NxShapeDesc* desc = MakeTriggerBoxShapeDesc(*slot, margin);
            if (desc) {
                char* name = (char*)::operator new(8);
                desc->name = name;
                if (name)
                    memcpy(name, "Trigger", 8);
                desc->group = 3;
                desc->mass = -1.0f;
                desc->groupsMask = (*slot)->getGroupsMask();
                desc->shapeFlags |= 7;
                NxShape* shape = (*slot)->getActor().createShape(*desc);
                NxShape* storedShape = shape;
                SetShapeVolume(shape, GetShapeVolume(*slot));
                SetShapeOwner(shape, GetShapeOwner(*slot));
                SetShapeAllowEmitterSpawn(shape, GetShapeAllowEmitterSpawn(*slot));
                triggerShapes.push_back(storedShape);
                delete desc;
            }
            ++i;
        } while (i < count2);
}

// From src/Physics/0x008202E0_Physics_PhysicsActor_scalardeletingdestructor.cpp
// FUNCTION: 0x008202E0
Physics::PhysicsActor* Physics::PhysicsActor::DeletingDestructor(unsigned char flags)
{
    this->PhysicsActor::~PhysicsActor();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}

// From src/Physics/0x0081E860_Physics_PhysicsActor_SetGlobalPose.cpp
// FUNCTION: 0x0081E860
void Physics::PhysicsActor::SetGlobalPose(const float* pose)
{
    NxMat34 buffer(false);
    unsigned i = 0;
    while (i < nxActors.size()) {
        if (scene->simulationEnabled) {
            NxActor** p = &nxActors[i];
            NxMat34* m = ToNxMat34(&buffer, pose);
            PhysicsScene* s = ((PhysicsScene* volatile&)scene);
            _ReadWriteBarrier();
            s->MoveActorGlobalPose(*p, *m);
            ++i;
        } else {
            NxActor** p = &nxActors[i];
            NxMat34* m = ToNxMat34(&buffer, pose);
            PhysicsScene* s = ((PhysicsScene* volatile&)scene);
            _ReadWriteBarrier();
            s->SetActorGlobalPose(*p, *m);
            ++i;
        }
    }
}

// From src/Physics/0x0081EA30_Physics_PhysicsActor_SetRoomId.cpp
// FUNCTION: 0x0081EA30
void Physics::PhysicsActor::SetRoomId(int roomId)
{
    for (unsigned int i = 0; i < nxActors.size(); ++i) {
        SetActorRoomId(nxActors[i], roomId);
    }
}

// From src/Physics/0x0081EAA0_Physics_PhysicsActor_ReleaseNxActorAt.cpp
// FUNCTION: 0x0081EAA0
void Physics::PhysicsActor::ReleaseNxActorAt(unsigned int index)
{
    NxActor* actor = nxActors[index];
    if (actor != 0) {
        if (actor->userData != 0) {
            DestroyActorUserRecord(actor);
            actor->userData = 0;
        }
        unsigned int count = actor->getNbShapes();
        NxShape* const* shapes = actor->getShapes();
        for (unsigned int i = 0; i < count; i++) {
            DestroyShapeUserRecord(shapes[i]);
        }
        for (unsigned int j = 0; j < count; j++) {
            const char* shapeName = shapes[j]->getName();
            shapes[j]->setName(0);
            ::operator delete((void*)shapeName);
        }
        const char* actorName = actor->getName();
        actor->setName(0);
        ::operator delete((void*)actorName);
        PhysicsScene* s = scene;
        if (s != 0) {
            s->nxScene->releaseActor(*actor);
        }
        nxActors.RemoveAt(index);
    }
}

// From src/Physics/0x0081ED60_Physics_PhysicsActor_ReleaseNxActor.cpp
// FUNCTION: 0x0081ED60
void Physics::PhysicsActor::ReleaseNxActor(NxActor* actor)
{
    int index = nxActors.IndexOf(actor);
    if (index >= 0) {
        ReleaseNxActorAt(index);
    }
}
