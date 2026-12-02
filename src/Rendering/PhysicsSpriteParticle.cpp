#include <string>
#include "Math/Matrix4x4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/PhysicsScene.h"
namespace std
{
template <> basic_string<wchar_t> &basic_string<wchar_t>::operator=(const basic_string<wchar_t> &);
}
#include "Physics/PhysicsParticleActor.h"
#include "Physics/RigidBodyPrototype.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Math/Float4.h"
#include "Math/Vector3.h"
#include "Quaternion.h"

// FUNCTION: 0x00553F40
GraphicsStructures::PhysicsSpriteParticle::PhysicsSpriteParticle()
{
    actor = 0;
    physicsScene = 0;
}

// FUNCTION: 0x00553F60
void GraphicsStructures::PhysicsSpriteParticle::ReleasePhysicsActor()
{
    if (physicsScene != 0 && actor != 0)
    {
        if (actor->GetOwner() == this)
        {
            actor->ClearEmitter();
            physicsScene->QueueObjectRelease(actor);
            actor = 0;
        }
    }
}

// FUNCTION: 0x00553FB0
void GraphicsStructures::PhysicsSpriteParticle::SetActorRadius(float radius)
{
    if (actor != 0)
    {
        actor->SetSphereRadius(radius);
    }
}

// FUNCTION: 0x00553FD0
void GraphicsStructures::PhysicsSpriteParticle::RebindActorUserData()
{
    if (actor != 0)
    {
        actor->SetOwner(this);
    }
}

// FUNCTION: 0x00553FF0
GraphicsStructures::PhysicsSpriteParticle::~PhysicsSpriteParticle()
{
    ReleasePhysicsActor();
}

// FUNCTION: 0x00554050
GraphicsStructures::PhysicsSpriteParticle *GraphicsStructures::PhysicsSpriteParticle::CopyActorFrom(
    const PhysicsSpriteParticle *other)
{
    actor = other->actor;
    physicsScene = other->physicsScene;
    RebindActorUserData();
    return this;
}

// FUNCTION: 0x00554080
void GraphicsStructures::PhysicsSpriteParticle::CreatePhysicsActor(Physics::PhysicsScene *scene,
                                                                   ObjectNodeEmitter *emitter)
{
    physicsScene = scene;
    touchedWorld = 0;
    int actorType = 1;
    int shapeType = 1;
    Physics::RigidBodyPrototype body;
    Physics::SphereShapePrototype *sphere = new Physics::SphereShapePrototype(0.1f);
    sphere->collisionMask = 0x40;
    ObjectNodeEmitterBlueprint *bp = emitter->emitterBlueprint;
    if (bp->splat.spawnOnContact == 1)
    {
        actorType = 6;
        shapeType = 6;
    }
    sphere->collisionGroup = shapeType;
    sphere->name74 = reinterpret_cast<const ECBase::ECString &>(emitter->GetPhysicsMaterial());
    sphere->b71 = true;
    body.AddShape(sphere);
    body.bodyType = 0;
    Physics::PhysicsParticleActor *particleActor = new Physics::PhysicsParticleActor(physicsScene);
    float gravity = emitter->params.gravityMultiplier;
    particleActor->Create(position.m128_f32, velocity.m128_f32, gravity, &body, this,
                          static_cast<const volatile int &>(actorType));
    actor = particleActor;
}

// FUNCTION: 0x00554220
void GraphicsStructures::PhysicsSpriteParticle::UpdateFromPhysics(void *updateContext, EmitterParameters *params,
                                                                  float dt)
{
    Math::Matrix4x4f mtx;
    if (actor != 0)
    {
        actor->AddForce(&params->unkA0, 5);
        actor->GetGlobalPose(&mtx);
        mtx.GetTranslationDivW(position.m128_f32);
    }
}

// FUNCTION: 0x00554280
void GraphicsStructures::PhysicsSpriteParticle::OnContact(void *contactPoint, void *contactNormal)
{
    touchedWorld = 1;
    Math::Float4 *puVar2 = (Math::Float4 *)&axisB;
    Math::Float4 *puVar1 = (Math::Float4 *)&axisA;
    struct __declspec(align(16))
    {
        Vector3 c;
        float pad;
        Math::Float4 m;
    } temps;

    temps.c.x = puVar1->y * puVar2->z - puVar1->z * puVar2->y;
    temps.c.y = ((volatile Math::Float4 *)puVar1)->z * puVar2->x - puVar1->x * puVar2->z;
    temps.c.z = ((volatile Math::Float4 *)puVar2)->y * puVar1->x - ((volatile Math::Float4 *)puVar1)->y * puVar2->x;
    float *pn = (float *)((Vector3 *)&temps.m)->CopyXYZ(contactNormal);
    __declspec(align(16)) Math::Float4 nrm;
    nrm.x = -pn[0];
    nrm.y = -pn[1];
    nrm.z = -pn[2];

    temps.m.x = temps.c.y * nrm.z - temps.c.z * nrm.y;
    temps.m.y = nrm.x * temps.c.z - temps.c.x * nrm.z;
    temps.m.z = nrm.y * temps.c.x - temps.c.y * nrm.x;
    __declspec(align(16)) Math::Float4 axis;
    Vector3::Normalized((Vector3 *)&axis, (Vector3 *)&temps.m);
    float d = nrm.y * temps.c.y + nrm.x * temps.c.x + nrm.z * temps.c.z;
    float angle = (float)acos((double)d);
    Quaternion q;
    q.FromAxisAngle(&axis.x, angle);
    normal = *(__m128 *)&nrm;
    Vector3 *r = Quaternion::RotateVector((Vector3 *)&temps.m, &q, (Vector3 *)puVar1);
    *(__m128 *)puVar1 = *(__m128 *)r;
    r = Quaternion::RotateVector((Vector3 *)&temps.m, &q, (Vector3 *)puVar2);
    *(__m128 *)puVar2 = *(__m128 *)r;
    temps.c.CopyXYZ(contactPoint);
    temps.m.x = nrm.x * 0.009999999776482582;
    temps.m.y = nrm.y * 0.009999999776482582;
    temps.m.z = nrm.z * 0.009999999776482582;
    position = _mm_add_ps(*(__m128 *)&temps.c, *(__m128 *)&temps.m);
    if (actor != 0)
    {
        ReleasePhysicsActor();
    }
}

const float GraphicsStructures::SpriteParticle::s_twoPi = 6.2831855f;
