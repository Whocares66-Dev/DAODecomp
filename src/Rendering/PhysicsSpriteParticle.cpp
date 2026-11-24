#include <string>
#include "Physics/ShapePrototype.h"  // verified class header (tools/adopt.py)
#include "Physics/SphereShapePrototype.h"  // verified class header (tools/adopt.py)
#include "Physics/PhysicsScene.h"
namespace std {
template<> basic_string<wchar_t>& basic_string<wchar_t>::operator=(const basic_string<wchar_t>&);
}
#include "../../include/GraphicsStructures/PhysicsSpriteParticle.h"

#include "Graphics/IMemoryFootprint.h"
#include "Math/Float4.h"
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
namespace Physics {
class __declspec(align(16)) RigidBodyPrototype : public Graphics::IMemoryFootprint {
public: RigidBodyPrototype(); virtual ~RigidBodyPrototype(); virtual void GetMemoryFootprint(int*, int*); void AddShape(ShapePrototype*); char pad4[0x50-4]; int unk50; char pad54[0x80-0x54];
};
}

namespace Stub { class Stub { public: void SetDword_0x14(void*); }; }
class Vector3 { public: float x,y,z; void* CopyXYZ(void*); static void Normalized(Vector3* __restrict, const Vector3*); };
class __declspec(align(16)) Quaternion { public: float x,y,z,w; Quaternion* FromAxisAngle(const float*, float); static Math::Float4* RotateVector(Math::Float4*, const Quaternion*, const Math::Float4*); };

// From src/Rendering/0x00553F40_GraphicsStructures_PhysicsSpriteParticle_PhysicsSpriteParticle.cpp
// FUNCTION: 0x00553F40
GraphicsStructures::PhysicsSpriteParticle::PhysicsSpriteParticle()
{
    actor = 0;
    physicsScene = 0;
}

// From src/Rendering/0x00553F60_GraphicsStructures_PhysicsSpriteParticle_ReleasePhysicsActor.cpp
// FUNCTION: 0x00553F60
void GraphicsStructures::PhysicsSpriteParticle::ReleasePhysicsActor()
{
    if (physicsScene != 0 && actor != 0) {
        if (actor->GetDword_0x14() == this) {
            actor->ClearEmitter();
            physicsScene->QueueObjectRelease(actor);
            actor = 0;
        }
    }
}

// From src/Rendering/0x00553FB0_GraphicsStructures_PhysicsSpriteParticle_SetActorRadius.cpp
// FUNCTION: 0x00553FB0
void GraphicsStructures::PhysicsSpriteParticle::SetActorRadius(float radius)
{
    if (actor != 0) {
        actor->SetSphereRadius(radius);
    }
}

// From src/Rendering/0x00553FD0_GraphicsStructures_PhysicsSpriteParticle_RebindActorUserData.cpp
// FUNCTION: 0x00553FD0
void GraphicsStructures::PhysicsSpriteParticle::RebindActorUserData()
{
    if (actor != 0) {
        ((Stub::Stub*)actor)->SetDword_0x14(this);
    }
}

// From src/Rendering/0x00553FF0_GraphicsStructures_PhysicsSpriteParticle_PhysicsSpriteParticle.cpp
// FUNCTION: 0x00553FF0
GraphicsStructures::PhysicsSpriteParticle::~PhysicsSpriteParticle()
{
    ReleasePhysicsActor();
}

// From src/Rendering/0x00554050_GraphicsStructures_PhysicsSpriteParticle_CopyActorFrom.cpp
// FUNCTION: 0x00554050
void* GraphicsStructures::PhysicsSpriteParticle::CopyActorFrom(void* other)
{
    actor = ((PhysicsSpriteParticle*)other)->actor;
    physicsScene = ((PhysicsSpriteParticle*)other)->physicsScene;
    RebindActorUserData();
    return this;
}

// From src/Rendering/0x00554080_GraphicsStructures_PhysicsSpriteParticle_CreatePhysicsActor.cpp
// FUNCTION: 0x00554080
void GraphicsStructures::PhysicsSpriteParticle::CreatePhysicsActor(Physics::PhysicsScene* scene, ObjectNodeEmitter* emitter)
{
    physicsScene = scene;
    flag75 = 0;
    int actorType = 1;
    int shapeType = 1;
    Physics::RigidBodyPrototype body;
    Physics::SphereShapePrototype* sphere = new Physics::SphereShapePrototype(0.1f);
    sphere->collisionMask = 0x40;
    if (emitter->GetBlueprint().splats == 1) {
        actorType = 6;
        shapeType = 6;
    }
    sphere->collisionGroup = shapeType;
    sphere->name74 = emitter->GetPhysicsMaterial();
    sphere->b71 = true;
    body.AddShape(sphere);
    body.unk50 = 0;
    Physics::PhysicsParticleActor* particleActor = new Physics::PhysicsParticleActor(physicsScene);
    float gravity = emitter->gravity;
    particleActor->Create(pos, velocity, gravity, body, this, static_cast<const volatile int&>(actorType));
    actor = particleActor;
}

// From src/Rendering/0x00554220_GraphicsStructures_PhysicsSpriteParticle_UpdateFromPhysics.cpp
// FUNCTION: 0x00554220
void GraphicsStructures::PhysicsSpriteParticle::UpdateFromPhysics(void* updateContext, void* emitterParams, float dt)
{
    Math::Matrix4x4f mtx;
    if (actor != 0) {
        actor->Slot8((char*)emitterParams + 0xa0, 5);
        actor->Slot2(&mtx);
        mtx.GetTranslationDivW((float*)this);
    }
}

// From src/Rendering/0x00554280_GraphicsStructures_PhysicsSpriteParticle_OnContact.cpp
// FUNCTION: 0x00554280
void GraphicsStructures::PhysicsSpriteParticle::OnContact(void* contactPoint, void* contactNormal)
{
    flag75 = 1;
    Math::Float4* puVar2 = (Math::Float4*)&B;
    Math::Float4* puVar1 = (Math::Float4*)&A;
    struct __declspec(align(16)) { Vector3 c; float pad; Math::Float4 m; } temps;

    temps.c.x = puVar1->y * puVar2->z - puVar1->z * puVar2->y;
    temps.c.y = ((volatile Math::Float4*)puVar1)->z * puVar2->x - puVar1->x * puVar2->z;
    temps.c.z = ((volatile Math::Float4*)puVar2)->y * puVar1->x - ((volatile Math::Float4*)puVar1)->y * puVar2->x;
    float* pn = (float*)((Vector3*)&temps.m)->CopyXYZ(contactNormal);
    __declspec(align(16)) Math::Float4 nrm;
    nrm.x = -pn[0];
    nrm.y = -pn[1];
    nrm.z = -pn[2];

    temps.m.x = temps.c.y * nrm.z - temps.c.z * nrm.y;
    temps.m.y = nrm.x * temps.c.z - temps.c.x * nrm.z;
    temps.m.z = nrm.y * temps.c.x - temps.c.y * nrm.x;
    __declspec(align(16)) Math::Float4 axis;
    Vector3::Normalized((Vector3*)&axis, (Vector3*)&temps.m);
    float d = nrm.y * temps.c.y + nrm.x * temps.c.x + nrm.z * temps.c.z;
    float angle = (float)acos((double)d);
    Quaternion q;
    q.FromAxisAngle(&axis.x, angle);
    rot = *(__m128*)&nrm;
    Math::Float4* r = Quaternion::RotateVector(&temps.m, &q, puVar1);
    *(__m128*)puVar1 = *(__m128*)r;
    r = Quaternion::RotateVector(&temps.m, &q, puVar2);
    *(__m128*)puVar2 = *(__m128*)r;
    temps.c.CopyXYZ(contactPoint);
    temps.m.x = nrm.x * 0.009999999776482582;
    temps.m.y = nrm.y * 0.009999999776482582;
    temps.m.z = nrm.z * 0.009999999776482582;
    pos = _mm_add_ps(*(__m128*)&temps.c, *(__m128*)&temps.m);
    if (actor != 0) {
        ReleasePhysicsActor();
    }
}
