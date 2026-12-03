#include "Physics/PhysicsParticleActor.h"
#ifndef WIN32
#define WIN32
#endif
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
#include "Graphics/IMemoryFootprint.h"
#include "Physics/PhysicsScene.h"
#include "Multithreading/Mutex.h"
#include "Physics/PhysicsManager.h"
#include "Physics/PhysicsAllocator.h"
#include "Physics/RigidBodyPrototype.h"
#include "Math/Matrix4x4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/BoxShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "GeodesicSphere.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include <string.h>
#include <vector>

float RandomUnitFloat();

namespace Physics
{
void __cdecl DestroyActorUserRecord(void *actor);
NxMat34 ToNxMat34(const float *m);
void *__cdecl FromNxMat34(void *outMatrix, void *nxMat34);
float *__cdecl ToNxVec3(float *dst, const float *src);
Vector3f ToNxVec3(const NxVec3 &v);
NxVec3 ToNxVec3(const Vector3 &v);
int __cdecl ToNxEnum(int *mode);
void __cdecl SetActorRoomId(void *actor, int roomId);
void __cdecl SetActorOwner(NxActor *actor, void *owner);
GeodesicSphere *GetGeodesicSphere();
} // namespace Physics

template __declspec(noinline) void std::vector<unsigned int>::resize(size_type _Newsize);

// FUNCTION: 0x00819770
void Physics::PhysicsParticleActor::SetKinematic(bool on)
{
    if (mode != 2)
    {
        if (on)
        {
            nxActor->raiseBodyFlag(NX_BF_KINEMATIC);
            mode = 1;
            return;
        }
        nxActor->clearBodyFlag(NX_BF_KINEMATIC);
        mode = 0;
    }
}

// FUNCTION: 0x008197B0
NxActor *Physics::PhysicsParticleActor::GetNxActor(unsigned int index)
{
    if (index > 0)
    {
        return 0;
    }
    return nxActor;
}

// FUNCTION: 0x008197D0
void Physics::PhysicsParticleActor::ClearEmitter()
{
    owner = 0;
}

// FUNCTION: 0x008197E0
void Physics::PhysicsParticleActor::SetRoomId(int roomId)
{
    SetActorRoomId(nxActor, roomId);
}

// FUNCTION: 0x00819800
void Physics::PhysicsParticleActor::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size = *size + 0x18;
}

// FUNCTION: 0x00819950
Physics::PhysicsParticleActor::PhysicsParticleActor(PhysicsScene *scene)
{
    this->scene = scene;
    nxActor = 0;
    mode = -1;
    owner = 0;
}

// FUNCTION: 0x00819980
bool Physics::PhysicsParticleActor::IsDynamic()
{
    return mode == 0;
}

// FUNCTION: 0x00819990
bool Physics::PhysicsParticleActor::IsKinematic()
{
    return mode == 1;
}

// FUNCTION: 0x008199A0
bool Physics::PhysicsParticleActor::IsStatic()
{
    return mode == 2;
}

// FUNCTION: 0x008199B0
Physics::PhysicsParticleActor::~PhysicsParticleActor()
{
    if (scene != 0)
    {
        void *actor = nxActor;
        if (actor != 0)
        {
            if (*((int *)actor + 1) != 0)
            {
                DestroyActorUserRecord(actor);
            }
            void *inner = scene->sceneObject;
            typedef void(__thiscall * Fn)(void *, void *);
            int *vt = *(int **)inner;
            ((Fn)vt[8])(inner, nxActor);
        }
    }
    scene = 0;
    nxActor = 0;
    owner = 0;
}

// FUNCTION: 0x00819A40
void Physics::PhysicsParticleActor::SetGroupsMaskBits(unsigned int mask, bool on)
{
    NxShape *const *pp = nxActor->getShapes();
    NxGroupsMask m;
    if (on)
    {
        m.bits0 = (*pp)->getGroupsMask().bits0 | mask;
    }
    else
    {
        m.bits0 = (*pp)->getGroupsMask().bits0 & ~mask;
    }
    m.bits1 = 0;
    m.bits2 = 0;
    m.bits3 = 0;
    (*pp)->setGroupsMask(m);
}

// FUNCTION: 0x00819AC0
bool Physics::PhysicsParticleActor::HasGroupsMaskBits(unsigned int mask)
{
    NxShape *const *p = nxActor->getShapes();
    return ((*p)->getGroupsMask().bits0 & mask) ? true : false;
}

// FUNCTION: 0x00819AF0
void Physics::PhysicsParticleActor::SetGroupsMask(unsigned int mask)
{
    NxGroupsMask args;
    NxShape *const *holder = nxActor->getShapes();
    args.bits0 = mask;
    args.bits1 = 0;
    args.bits2 = 0;
    args.bits3 = 0;
    (*holder)->setGroupsMask(args);
}

// FUNCTION: 0x00819B30
unsigned int Physics::PhysicsParticleActor::GetGroupsMask()
{
    return (*nxActor->getShapes())->getGroupsMask().bits0;
}

// FUNCTION: 0x00819B60
void *Physics::PhysicsParticleActor::GetGlobalPose(void *out)
{
    NxMat34 m = nxActor->getGlobalPose();
    FromNxMat34(out, &m);
    return out;
}

// FUNCTION: 0x00819B90
void Physics::PhysicsParticleActor::SetGlobalPose(const float *pose)
{
    if (scene->simulationEnabled)
    {
        scene->MoveActorGlobalPose(nxActor, ToNxMat34(pose));
        return;
    }
    scene->SetActorGlobalPose(nxActor, ToNxMat34(pose));
}

// FUNCTION: 0x00819BF0
void Physics::PhysicsParticleActor::AddForceAtPos(const float *force, const float *pos, int mode)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 vecA;
    NxVec3 vecB;
    ToNxVec3(&vecA.x, force);
    ToNxVec3(&vecB.x, pos);
    int m = ToNxEnum(&mode);
    nxActor->addForceAtPos(vecA, vecB, (NxForceMode)m, true);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819C80
void Physics::PhysicsParticleActor::AddForceAtLocalPos(const float *pos, const float *force, int mode)
{
    float a[3];
    float b[3];
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    ToNxVec3(a, pos);
    ToNxVec3(b, force);
    int m = ToNxEnum(&mode);
    typedef void(__thiscall * Fn)(void *, float *, float *, int, int);
    void *obj = nxActor;
    ((Fn)(*(void ***)obj)[69])(obj, a, b, m, 1);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819D10
void Physics::PhysicsParticleActor::AddLocalForceAtPos(const float *a, const float *b, int mode)
{
    float vb[3];
    float va[3];
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    ToNxVec3(va, a);
    ToNxVec3(vb, b);
    int m = ToNxEnum(&mode);
    typedef void(__thiscall * Fn)(void *, float *, float *, int, int);
    void *obj = nxActor;
    ((Fn)(*(void ***)obj)[70])(obj, va, vb, m, 1);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819DA0
void Physics::PhysicsParticleActor::AddLocalForceAtLocalPos(const float *a, const float *b, int mode)
{
    float vecA[3];
    float vecB[3];
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    ToNxVec3(vecA, a);
    ToNxVec3(vecB, b);
    int m = ToNxEnum(&mode);
    typedef void(__thiscall * Fn)(void *, float *, float *, int, int);
    void *obj = nxActor;
    ((Fn)(*(void ***)obj)[71])(obj, vecA, vecB, m, 1);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819E30
void Physics::PhysicsParticleActor::AddForce(const float *force, int mode)
{
    NxVec3 v;
    scene->mutex.Lock(-1);
    PhysicsManager *pm = PhysicsManager::Get();
    pm->Lock(1);
    ToNxVec3(&v.x, force);
    int e = ToNxEnum(&mode);
    nxActor->addForce(v, (NxForceMode)e, true);
    PhysicsScene *s = scene;
    PhysicsManager *pm2 = PhysicsManager::Get();
    pm2->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819EB0
void Physics::PhysicsParticleActor::AddLocalForce(const float *v, int mode)
{
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    float vec[3];
    ToNxVec3(vec, v);
    int m = ToNxEnum(&mode);
    typedef void(__thiscall * Fn)(void *, float *, int, int);
    void *obj = nxActor;
    ((Fn)(*(void ***)obj)[73])(obj, vec, m, 1);
    PhysicsScene *s = scene;
    PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819F30
void Physics::PhysicsParticleActor::AddTorque(const float *v, int mode)
{
    scene->mutex.Lock(-1);
    PhysicsManager *m = PhysicsManager::Get();
    m->Lock(1);
    NxVec3 vec;
    ToNxVec3(&vec.x, v);
    int e = ToNxEnum(&mode);
    nxActor->addTorque(vec, (NxForceMode)e, true);
    PhysicsScene *s = scene;
    PhysicsManager *m2 = PhysicsManager::Get();
    m2->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819FB0
void Physics::PhysicsParticleActor::AddLocalTorque(const float *v, int mode)
{
    float vec[3];
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    ToNxVec3(vec, v);
    int m = ToNxEnum(&mode);
    typedef void(__thiscall * Fn)(void *, float *, int, int);
    void *obj = nxActor;
    ((Fn)(*(void ***)obj)[75])(obj, vec, m, 1);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x0081A030
Vector3f *Physics::PhysicsParticleActor::GetRandomPointInShape(Vector3f *out, NxShape *shape)
{
    if (!shape)
    {
        const Vector3 &z = reinterpret_cast<const Vector3 &>(Vector3f::Zero());
        out->x = z.x;
        out->y = z.y;
        out->z = z.z;
        return out;
    }
    if (shape->isBox())
    {
        NxBoxShape *box = shape->isBox();
        Vector3f a = ToNxVec3(box->getGlobalPosition());
        Vector3f b = ToNxVec3(box->getDimensions());
        static unsigned int s_randomSeed;
        unsigned int c1 = s_randomSeed * 0x343fd + 0x269ec3;
        unsigned int c2 = c1 * 0x343fd + 0x269ec3;
        unsigned int c3 = c2 * 0x343fd + 0x269ec3;
        s_randomSeed = c3;
        int r3 = (c3 >> 16) & 0x7fff;
        int r2 = (c2 >> 16) & 0x7fff;
        int r1 = (c1 >> 16) & 0x7fff;
        out->x = (float)(r3 * 6.103701889514923e-05 - 1.0) * b.x + a.x;
        out->y = (float)(r2 * 6.103701889514923e-05 - 1.0) * b.y + a.y;
        out->z = (float)((float)r1 * 6.103701889514923e-05 - 1.0) * b.z + a.z;
        return out;
    }
    if (shape->isSphere())
    {
        __declspec(align(16)) float tmp[4];
        NxSphere sphere;
        shape->isSphere()->getWorldSphere(sphere);
        Vector3f center = ToNxVec3(sphere.center);
        float radius = sphere.radius;
        float rnd = RandomUnitFloat();
        Vector3f *v = (Vector3f *)(GetGeodesicSphere()->GetRandomVertex());
        float k = rnd * radius;
        tmp[0] = v->x * k;
        tmp[1] = v->y * k;
        tmp[2] = v->z * k;
        *(__m128 *)out = _mm_add_ps(*(__m128 *)&center, *(__m128 *)tmp);
        return out;
    }
    const Vector3 &z = reinterpret_cast<const Vector3 &>(Vector3f::Zero());
    out->x = z.x;
    out->y = z.y;
    out->z = z.z;
    return out;
}

// FUNCTION: 0x0081A270
void Physics::PhysicsParticleActor::SetSphereRadius(float value)
{
    typedef void *(__thiscall * GetFn)(void *);
    typedef void *(__thiscall * Fn27)(void *, int);
    typedef void(__thiscall * Fn39)(void *, float);
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    void **pp = (void **)((GetFn)(*(void ***)nxActor)[20])(nxActor);
    void *o = *pp;
    void *r = ((Fn27)(*(void ***)o)[27])(o, 1);
    if (r)
    {
        ((Fn39)(*(void ***)r)[39])(r, value);
    }
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// The descriptor Create builds on its stack has no user-declared destructor:
// the compiler-generated one (its shape array's NxArray destructor) is emitted
// here, called on both the normal and the EH paths.
// FUNCTION: 0x0081A7E0 NxActorDesc_Template<Physics::PhysicsAllocator>::~NxActorDesc_Template

// FUNCTION: 0x0081A850
float *Physics::PhysicsParticleActor::GetRandomPoint(float *out)
{
    NxShape *const *shape = nxActor->getShapes();
    GetRandomPointInShape((Vector3f *)out, *shape);
    return out;
}

// FUNCTION: 0x0081A880
bool Physics::PhysicsParticleActor::MakeBoxShapeDesc(NxShapeDesc **out, ShapePrototype *proto)
{
    BoxShapePrototype *boxProto = (BoxShapePrototype *)proto;
    Vector3 &dims = *(Vector3 *)&boxProto->unkE0;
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
        p->dimensions = ToNxVec3(dims);
        Math::Matrix4x4f pose;
        p->localPose =
            ToNxMat34((float *)((proto->*reinterpret_cast<Math::Matrix4x4f *(ShapePrototype::*)(Math::Matrix4x4f *)>(
                                             &ShapePrototype::GetLocalPose))(&pose)));
        *out = p;
        return true;
    }
    return false;
}

// FUNCTION: 0x0081AA80
bool Physics::PhysicsParticleActor::MakeSphereShapeDesc(NxShapeDesc **out, ShapePrototype *proto)
{
    SphereShapePrototype *sphereProto = (SphereShapePrototype *)proto;
    if (sphereProto->radius <= 0.0f)
    {
        return false;
    }
    NxSphereShapeDesc *p = new NxSphereShapeDesc;
    if (static_cast<int>(proto->name8.size()) > 0)
    {
        p->name = (char *)operator new(static_cast<int>(proto->name8.size()) + 1);
        if (p->name)
        {
            strcpy((char *)p->name, proto->name8.ToNarrow().c_str());
        }
    }
    p->radius = sphereProto->radius;
    Math::Matrix4x4f pose;
    p->localPose =
        ToNxMat34((float *)((proto->*reinterpret_cast<Math::Matrix4x4f *(ShapePrototype::*)(Math::Matrix4x4f *)>(
                                         &ShapePrototype::GetLocalPose))(&pose)));
    *out = p;
    return true;
}

// FUNCTION: 0x0081AC40
void Physics::PhysicsParticleActor::GetJointsWithActor(void *otherActor, std::vector<unsigned int> &outVector)
{
    outVector.resize(0);
}

// FUNCTION: 0x0081AC50
bool Physics::PhysicsParticleActor::CreateShapeDesc(void **outDesc, ShapePrototype *prototype)
{
    scene->mutex.Lock(-1);
    PhysicsManager *pm = PhysicsManager::Get();
    pm->Lock(1);
    void **out = outDesc;
    ShapePrototype *proto = prototype;
    bool r = true;
    switch (proto->kind)
    {
    case 2:
        r = MakeBoxShapeDesc((NxShapeDesc **)out, proto);
        break;
    case 1:
        r = MakeSphereShapeDesc((NxShapeDesc **)out, proto);
        break;
    }
    if (!r)
    {
        PhysicsScene *s = scene;
        pm = PhysicsManager::Get();
        pm->Unlock();
        s->mutex.Unlock();
        return false;
    }
    if (proto->b71 == 1)
    {
        PhysicsScene *s = scene;
        int v = s->materialNames.map[proto->name74];
        NxShapeDesc *d = (NxShapeDesc *)*out;
        d->materialIndex = (NxMaterialIndex)v;
    }
    if (proto->collisionMask != 0)
    {
        NxShapeDesc *d = (NxShapeDesc *)*out;
        NxGroupsMask m = d->groupsMask;
        m.bits0 |= proto->collisionMask;
        m.bits1 = 0;
        m.bits2 = 0;
        m.bits3 = 0;
        d->groupsMask = m;
    }
    ((NxShapeDesc *)*out)->group = (NxCollisionGroup)proto->collisionGroup;
    PhysicsScene *s = scene;
    pm = PhysicsManager::Get();
    pm->Unlock();
    s->mutex.Unlock();
    return true;
}

namespace Physics
{
// Confining the out parameter to this helper lets its stack slot be reused.
__forceinline NxShapeDesc *CreateParticleShape(PhysicsParticleActor *actor, RigidBodyPrototype *prototype)
{
    NxShapeDesc *shape = 0;
    ECBase::ECDynArray<ShapePrototype *> &shapes = prototype->shapes;
    ShapePrototype **first;
    int n;
    if (shapes.RawFirst() != 0 && (n = shapes.RawLast() - shapes.RawFirst()) != 0)
    {
        if (!(0u < (unsigned)n))
            _invalid_parameter_noinfo();
        first = shapes.RawFirst();
    }
    else
    {
        first = &ECBase::ECDynArray<ShapePrototype *>::s_default;
    }
    actor->CreateShapeDesc((void **)&shape, *first);
    return shape;
}
} // namespace Physics

// FUNCTION: 0x0081AD50
bool Physics::PhysicsParticleActor::Create(const float *position, const float *velocity, float gravity,
                                           RigidBodyPrototype *prototype, void *owner, int group)
{
    this->owner = owner;
    int m = prototype->bodyType;
    mode = m;
    NxActorDesc_Template<PhysicsAllocator> desc;
    NxShapeDesc *shape = CreateParticleShape(this, prototype);
    desc.shapes.pushBack(shape);
    NxBodyDesc body;
    desc.body = &body;
    desc.density = prototype->density;
    if (desc.density == 0.0f)
        desc.density = 0.000001f;
    Math::Matrix4x4f matrix;
    Math::Matrix4x4f::FromTranslation((float *)&matrix, (float *)position);
    desc.globalPose = ToNxMat34((float *)&matrix);
    desc.group = (NxActorGroup)group;
    unk10 = group;
    int nameSize = static_cast<int>(prototype->GetName().size());
    if (nameSize > 0)
    {
        desc.name = new char[nameSize + 1];
        if (desc.name)
        {
            strcpy((char *)desc.name, prototype->GetName().ToNarrow().c_str());
        }
    }
    PhysicsScene *s0 = scene;
    s0->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    nxActor = scene->nxScene->createActor(desc);
    if (shape)
        delete shape;
    SetActorOwner(nxActor, this);
    NxVec3 v(velocity[0], velocity[1], velocity[2]);
    nxActor->setLinearVelocity(v);
    if (gravity <= 0.0f)
        nxActor->raiseBodyFlag(NX_BF_DISABLE_GRAVITY);
    PhysicsScene *s = scene;
    PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
    return true;
}

void *Physics::PhysicsParticleActor::GetOwner()
{
    return owner;
}

void Physics::PhysicsParticleActor::SetOwner(void *value)
{
    owner = value;
}

// Stub virtuals the exe shares with identical code (folded by the linker): 0x0053CC40 the dword at +0xC, 0x004137C0
// `return true`, 0x004137B0 `return 0`, 0x00455850 and 0x005BDCF0 the empty bodies, 0x0041F050 the dword at +0x10.
int Physics::PhysicsParticleActor::GetMode()
{
    return mode;
}

bool Physics::PhysicsParticleActor::ReturnsTrue()
{
    return true;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Physics::PhysicsParticleActor::Slot18()
{
    return 0;
}

void Physics::PhysicsParticleActor::Slot19(void *)
{
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Physics::PhysicsParticleActor::Slot20()
{
    return 0;
}

int Physics::PhysicsParticleActor::GetUnk10()
{
    return unk10;
}

void Physics::PhysicsParticleActor::Slot29()
{
}

void Physics::PhysicsParticleActor::Slot30()
{
}

void Physics::PhysicsParticleActor::Slot32(void *)
{
}
