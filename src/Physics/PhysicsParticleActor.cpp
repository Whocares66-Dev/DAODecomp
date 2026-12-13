#include "PCH/PhysicsPCH.h"
#include "Math/MathEpsilon.h"
#include "Physics/PhysicsParticleActor.h"
#ifndef WIN32
#define WIN32
#endif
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
#include "Math/Vector4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/BoxShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "GeodesicSphere.h"
#include "Math/Vector3f.h"
#include <xmmintrin.h>
#include <string.h>
#include <vector>
#include "Physics/NxConversions.h"
#include "Physics/PhysicsUserRecord.h"

template __declspec(noinline) void std::vector<Physics::IPhysicsJoint *>::resize(size_type);

float RandomUnitFloat();

namespace Physics
{
GeodesicSphere *GetGeodesicSphere();
} // namespace Physics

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
    *size += sizeof(*this);
}

// FUNCTION: 0x00819820 NxBoxShapeDesc::setToDefault
// FUNCTION: 0x00819890 NxSphereShapeDesc::setToDefault

// Emitted in GOG inside PhysicsParticleActor.obj (0x00819900, between NxSphereShapeDesc::setToDefault and
// NxMat34::operator=).
// FUNCTION: 0x00819900
bool Physics::PhysicsScene::Lock(bool wait)
{
    mutex.Lock(-1);
    return PhysicsManager::Get()->Lock(wait);
}

// PhysX's inline NxMat34::operator=.
// FUNCTION: 0x00819920 NxMat34::operator=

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
        NxActor *actor = nxActor;
        if (actor != 0)
        {
            if (actor->userData != 0)
            {
                DestroyActorUserRecord(actor);
            }
            scene->nxScene->releaseActor(*nxActor);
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
Math::Matrix4x4f *Physics::PhysicsParticleActor::GetGlobalPose(Math::Matrix4x4f *out)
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
    NxVec3 vecA = ToNxVec3(force);
    NxVec3 vecB = ToNxVec3(pos);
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
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 a = ToNxVec3(pos);
    NxVec3 b = ToNxVec3(force);
    int m = ToNxEnum(&mode);
    nxActor->addForceAtLocalPos(a, b, (NxForceMode)m, true);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819D10
void Physics::PhysicsParticleActor::AddLocalForceAtPos(const float *a, const float *b, int mode)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 va = ToNxVec3(a);
    NxVec3 vb = ToNxVec3(b);
    int m = ToNxEnum(&mode);
    nxActor->addLocalForceAtPos(va, vb, (NxForceMode)m, true);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819DA0
void Physics::PhysicsParticleActor::AddLocalForceAtLocalPos(const float *a, const float *b, int mode)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 vecA = ToNxVec3(a);
    NxVec3 vecB = ToNxVec3(b);
    int m = ToNxEnum(&mode);
    nxActor->addLocalForceAtLocalPos(vecA, vecB, (NxForceMode)m, true);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x00819E30
void Physics::PhysicsParticleActor::AddForce(const float *force, int mode)
{
    scene->mutex.Lock(-1);
    PhysicsManager *pm = PhysicsManager::Get();
    pm->Lock(1);
    NxVec3 v = ToNxVec3(force);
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
    NxVec3 vec = ToNxVec3(v);
    int m = ToNxEnum(&mode);
    nxActor->addLocalForce(vec, (NxForceMode)m, true);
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
    NxVec3 vec = ToNxVec3(v);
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
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxVec3 vec = ToNxVec3(v);
    int m = ToNxEnum(&mode);
    nxActor->addLocalTorque(vec, (NxForceMode)m, true);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

static inline float BoxOffsetFromSeed(unsigned int seed)
{
    const int bits = (seed >> 16) & 0x7fff;
    const float sample = bits;
    const double unitScale = 2.0f / 32767.0f;
    return sample * unitScale - 1.0;
}

// FUNCTION: 0x0081A030
Vector3f *Physics::PhysicsParticleActor::GetRandomPointInShape(Vector3f *out, NxShape *shape)
{
    if (!shape)
    {
        const Vector3f &z = Vector3f::Zero();
        out->x = z.x;
        out->y = z.y;
        out->z = z.z;
        return out;
    }
    if (shape->isBox())
    {
        NxBoxShape *box = shape->isBox();
        const Vector3f center = ToNxVec3(box->getGlobalPosition());
        const Vector3f extent = ToNxVec3(box->getDimensions());
        static unsigned int s_randomSeed;
        unsigned int c1 = s_randomSeed * 0x343fd + 0x269ec3;
        unsigned int c2 = c1 * 0x343fd + 0x269ec3;
        unsigned int c3 = c2 * 0x343fd + 0x269ec3;
        s_randomSeed = c3;
        out->x = BoxOffsetFromSeed(c3) * extent.x + center.x;
        out->y = BoxOffsetFromSeed(c2) * extent.y + center.y;
        out->z = BoxOffsetFromSeed(c1) * extent.z + center.z;
        return out;
    }
    if (shape->isSphere())
    {
        Vector3f tmp(0.0f, 0.0f, 0.0f);
        NxSphere sphere;
        shape->isSphere()->getWorldSphere(sphere);
        Vector3f center = ToNxVec3(sphere.center);
        float radius = sphere.radius;
        float rnd = RandomUnitFloat();
        Vector3f *v = GetGeodesicSphere()->GetRandomVertex();
        float k = rnd * radius;
        tmp.x = v->x * k;
        tmp.y = v->y * k;
        tmp.z = v->z * k;
        out->simd = _mm_add_ps(center.simd, tmp.simd);
        return out;
    }
    const Vector3f &z = Vector3f::Zero();
    out->x = z.x;
    out->y = z.y;
    out->z = z.z;
    return out;
}

// FUNCTION: 0x0081A270
void Physics::PhysicsParticleActor::SetSphereRadius(float value)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    NxSphereShape *sphere = (*nxActor->getShapes())->isSphere();
    if (sphere)
    {
        sphere->setRadius(value);
    }
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// FUNCTION: 0x0081A2E0 NxBoxShapeDesc::isValid
// FUNCTION: 0x0081A570 NxSphereShapeDesc::isValid
// FUNCTION: 0x0081A7A0 NxShapeDesc::`scalar deleting destructor'
// FUNCTION: 0x0081A7C0 Physics::PhysicsParticleActor::`scalar deleting destructor'

// The descriptor Create builds on its stack has no user-declared destructor:
// the compiler-generated one (its shape array's NxArray destructor) is emitted
// here, called on both the normal and the EH paths.
// FUNCTION: 0x0081A7E0 NxActorDesc_Template<Physics::PhysicsAllocator>::~NxActorDesc_Template

// FUNCTION: 0x0081A850
Vector3f *Physics::PhysicsParticleActor::GetRandomPointInside(Vector3f *out)
{
    NxShape *const *shape = nxActor->getShapes();
    GetRandomPointInShape(out, *shape);
    return out;
}

// PhysX retains the name pointer. Allocate a writable array before converting the
// source string, and keep that allocation after the temporary string is destroyed.
static inline const char *AllocateDescriptorName(const char *&destination, const ECBase::ECString &source)
{
    const int length = source.size();
    if (length <= 0)
        return 0;
    destination = new char[length + 1u];
    return destination;
}

template <typename Descriptor>
static inline void CopyDescriptorName(Descriptor &desc, const ECBase::PoolCharString &source)
{
    strcpy(const_cast<char *>(desc.name), source.c_str());
}

// FUNCTION: 0x0081A880
bool Physics::PhysicsParticleActor::MakeBoxShapeDesc(NxShapeDesc **out, ShapePrototype *proto)
{
    const Vector3f &dims = static_cast<BoxShapePrototype *>(proto)->dimensions;
    if (!(dims.x <= 0.0f) && !(dims.y <= 0.0f) && !(dims.z <= 0.0f))
    {
        NxBoxShapeDesc *p = new NxBoxShapeDesc;
        if (AllocateDescriptorName(p->name, proto->name8))
            CopyDescriptorName(*p, proto->name8.ToNarrow());
        p->dimensions = ToNxVec3(&dims.x);
        Math::Matrix4x4f pose;
        p->localPose = ToNxMat34(proto->GetLocalPose(&pose)->m);
        *out = p;
        return true;
    }
    return false;
}

// FUNCTION: 0x0081AA80
bool Physics::PhysicsParticleActor::MakeSphereShapeDesc(NxShapeDesc **out, ShapePrototype *proto)
{
    SphereShapePrototype *sphereProto = static_cast<SphereShapePrototype *>(proto);
    if (sphereProto->radius <= 0.0f)
    {
        return false;
    }
    NxSphereShapeDesc *p = new NxSphereShapeDesc;
    if (AllocateDescriptorName(p->name, proto->name8))
        CopyDescriptorName(*p, proto->name8.ToNarrow());
    p->radius = sphereProto->radius;
    Math::Matrix4x4f pose;
    p->localPose = ToNxMat34(proto->GetLocalPose(&pose)->m);
    *out = p;
    return true;
}

// FUNCTION: 0x0081AC40
void Physics::PhysicsParticleActor::GetJointsWithActor(IPhysicsActor *otherActor,
                                                       std::vector<IPhysicsJoint *> &outVector)
{
    outVector.resize(0);
}

// FUNCTION: 0x0081AC50
bool Physics::PhysicsParticleActor::CreateShapeDesc(NxShapeDesc **outDesc, ShapePrototype *prototype)
{
    scene->mutex.Lock(-1);
    PhysicsManager *pm = PhysicsManager::Get();
    pm->Lock(1);
    bool r = true;
    switch (prototype->kind)
    {
    case 2:
        r = MakeBoxShapeDesc(outDesc, prototype);
        break;
    case 1:
        r = MakeSphereShapeDesc(outDesc, prototype);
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
    if (prototype->b71 == 1)
    {
        PhysicsScene *s = scene;
        unsigned int materialIndex = s->materialNames.map[prototype->name74];
        NxShapeDesc *d = *outDesc;
        d->materialIndex = static_cast<NxMaterialIndex>(materialIndex);
    }
    if (prototype->collisionMask != 0)
    {
        NxShapeDesc *d = *outDesc;
        NxGroupsMask m = d->groupsMask;
        m.bits0 |= prototype->collisionMask;
        m.bits1 = 0;
        m.bits2 = 0;
        m.bits3 = 0;
        d->groupsMask = m;
    }
    (*outDesc)->group = static_cast<NxCollisionGroup>(prototype->collisionGroup);
    PhysicsScene *s = scene;
    pm = PhysicsManager::Get();
    pm->Unlock();
    s->mutex.Unlock();
    return true;
}

// FUNCTION: 0x0081AD50
bool Physics::PhysicsParticleActor::Create(const float *position, const float *velocity, float gravity,
                                           RigidBodyPrototype *prototype,
                                           GraphicsStructures::PhysicsSpriteParticle *owner, int group)
{
    this->owner = owner;
    int m = prototype->bodyType;
    mode = m;
    NxActorDesc_Template<PhysicsAllocator> desc;
    NxShapeDesc *shape = 0;
    CreateShapeDesc(&shape, prototype->shapes[0]);
    desc.shapes.pushBack(shape);
    NxBodyDesc body;
    desc.body = &body;
    desc.density = prototype->density;
    if (desc.density == 0.0f)
        desc.density = Math::EPSILON;
    Math::Matrix4x4f matrix;
    Math::Matrix4x4f::FromTranslation(&matrix, position);
    desc.globalPose = ToNxMat34(&matrix.m00);
    desc.group = static_cast<NxActorGroup>(group);
    actorGroup = group;
    if (AllocateDescriptorName(desc.name, prototype->GetName()))
        CopyDescriptorName(desc, prototype->GetName().ToNarrow());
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

GraphicsStructures::PhysicsSpriteParticle *Physics::PhysicsParticleActor::GetOwner()
{
    return owner;
}

void Physics::PhysicsParticleActor::SetOwner(GraphicsStructures::PhysicsSpriteParticle *value)
{
    owner = value;
}

// Stub virtuals the exe shares with identical code (folded by the linker): 0x0053CC40 the dword at +0xC, 0x004137C0
// `return true`, 0x004137B0 `return 0`, 0x00455850 and 0x005BDCF0 the empty bodies, 0x0041F050 the dword at +0x10.
int Physics::PhysicsParticleActor::GetMode()
{
    return mode;
}

bool Physics::PhysicsParticleActor::Slot17()
{
    return true;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Physics::ISimulatable *Physics::PhysicsParticleActor::GetOwnerSimulatable()
{
    return 0;
}

void Physics::PhysicsParticleActor::SetSimulatableNode(ISimulatableNode *)
{
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
Physics::ISimulatableNode *Physics::PhysicsParticleActor::GetSimulatableNode()
{
    return 0;
}

int Physics::PhysicsParticleActor::GetUnk48()
{
    return actorGroup;
}

void Physics::PhysicsParticleActor::ReleaseOwner()
{
}

void Physics::PhysicsParticleActor::RemoveFromScene()
{
}

void Physics::PhysicsParticleActor::Slot32(void *)
{
}
