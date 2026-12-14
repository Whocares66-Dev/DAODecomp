#include "PCH/PhysicsPCH.h"
#include <NxVec3.h>
#include "Math/Matrix4x4f.h"
#include "Physics/ShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsParticleActor.h"
#include "Physics/RigidBodyPrototype.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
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
    const unsigned char spawnOnContact = bp->splat.spawnOnContact;
    if (spawnOnContact == 1)
    {
        actorType = 6;
        shapeType = 6;
    }
    sphere->collisionGroup = shapeType;
    const ECBase::ECString &physicsMaterial = emitter->GetPhysicsMaterial();
    sphere->materialName = physicsMaterial;
    sphere->hasMaterialName = true;
    body.AddShape(sphere);
    body.bodyType = 0;
    Physics::PhysicsParticleActor *particleActor = new Physics::PhysicsParticleActor(physicsScene);
    const float gravity = emitter->params.gravityMultiplier;
    particleActor->Create(&position.x, &velocity.x, gravity, &body, this, actorType);
    actor = particleActor;
}

// FUNCTION: 0x00554220
void GraphicsStructures::PhysicsSpriteParticle::UpdateFromPhysics(EmitterUpdateContext *updateContext,
                                                                  EmitterParameters *params, float dt)
{
    if (actor != 0)
    {
        actor->AddForce(&params->worldAcceleration.x, 5);
        Math::Matrix4x4f mtx = actor->GetGlobalPose();
        mtx.GetTranslationDivW(&position.x);
    }
}

// FUNCTION: 0x00554280
void GraphicsStructures::PhysicsSpriteParticle::OnContact(const NxVec3 &contactPoint, const NxVec3 &contactNormal)
{
    touchedWorld = 1;
    const double offset = 0.01f;
    Math::Vector4f particleNormal;
    Math::Vector4f scratch;
    const Vector3 &b = axisBVector.xyz;
    const Vector3 &a = axisAVector.xyz;

    particleNormal.x = a.y * b.z - a.z * b.y;
    particleNormal.y = a.z * b.x - a.x * b.z;
    particleNormal.z = a.x * b.y - a.y * b.x;
    const float *normalComponents = scratch.CopyXYZ(contactNormal.get());
    Math::Vector4f surfaceNormal(-normalComponents[0], -normalComponents[1], -normalComponents[2]);

    scratch.x = particleNormal.y * surfaceNormal.z - particleNormal.z * surfaceNormal.y;
    scratch.y = surfaceNormal.x * particleNormal.z - particleNormal.x * surfaceNormal.z;
    scratch.z = surfaceNormal.y * particleNormal.x - particleNormal.y * surfaceNormal.x;
    Math::Vector4f axis;
    Vector3::Normalized(&axis, &scratch);
    float dot =
        surfaceNormal.y * particleNormal.y + surfaceNormal.x * particleNormal.x + surfaceNormal.z * particleNormal.z;
    const double cosine = dot;
    float angle = static_cast<float>(acos(cosine));
    Quaternion q;
    q.FromAxisAngle(&axis.x, angle);
    normal = surfaceNormal.v;
    axisA = Quaternion::RotateVector(&scratch, &q, &a)->v;
    axisB = Quaternion::RotateVector(&scratch, &q, &b)->v;
    particleNormal.CopyXYZ(contactPoint.get());
    scratch.x = surfaceNormal.x * offset;
    scratch.y = surfaceNormal.y * offset;
    scratch.z = surfaceNormal.z * offset;
    position.simd = _mm_add_ps(particleNormal.v, scratch.v);
    if (actor != 0)
    {
        ReleasePhysicsActor();
    }
}

float GraphicsStructures::SpriteParticle::s_twoPi = 6.2831855f;
