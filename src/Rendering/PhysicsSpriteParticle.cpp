#include "PCH/PhysicsPCH.h"
#include <string>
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
    if (bp->splat.spawnOnContact == 1)
    {
        actorType = 6;
        shapeType = 6;
    }
    sphere->collisionGroup = shapeType;
    sphere->name74 = emitter->GetPhysicsMaterial();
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
void GraphicsStructures::PhysicsSpriteParticle::UpdateFromPhysics(EmitterUpdateContext *updateContext,
                                                                  EmitterParameters *params, float dt)
{
    Math::Matrix4x4f mtx;
    if (actor != 0)
    {
        actor->AddForce(&params->worldAccelerationX, 5);
        actor->GetGlobalPose(&mtx);
        mtx.GetTranslationDivW(position.m128_f32);
    }
}

// FUNCTION: 0x00554280
void GraphicsStructures::PhysicsSpriteParticle::OnContact(float *contactPoint, float *contactNormal)
{
    touchedWorld = 1;
    const Vector3 *b = reinterpret_cast<const Vector3 *>(&axisB);
    const Vector3 *a = reinterpret_cast<const Vector3 *>(&axisA);
    Math::Vector4f particleNormal;
    Math::Vector4f scratch;

    particleNormal.x = a->y * b->z - a->z * b->y;
    particleNormal.y = static_cast<const volatile float &>(a->z) * b->x - a->x * b->z;
    particleNormal.z =
        static_cast<const volatile float &>(b->y) * a->x - static_cast<const volatile float &>(a->y) * b->x;
    float *normalComponents = scratch.CopyXYZ(contactNormal);
    Math::Vector4f surfaceNormal;
    surfaceNormal.x = -normalComponents[0];
    surfaceNormal.y = -normalComponents[1];
    surfaceNormal.z = -normalComponents[2];

    scratch.x = particleNormal.y * surfaceNormal.z - particleNormal.z * surfaceNormal.y;
    scratch.y = surfaceNormal.x * particleNormal.z - particleNormal.x * surfaceNormal.z;
    scratch.z = surfaceNormal.y * particleNormal.x - particleNormal.y * surfaceNormal.x;
    __declspec(align(16)) Vector3 axis;
    Vector3 *rotation = reinterpret_cast<Vector3 *>(&scratch);
    Vector3::Normalized(&axis, rotation);
    float dot =
        surfaceNormal.y * particleNormal.y + surfaceNormal.x * particleNormal.x + surfaceNormal.z * particleNormal.z;
    float angle = static_cast<float>(acos(static_cast<double>(dot)));
    Quaternion q;
    q.FromAxisAngle(&axis.x, angle);
    normal = surfaceNormal.v;
    Vector3 *rotated = Quaternion::RotateVector(rotation, &q, a);
    axisA = _mm_load_ps(&rotated->x);
    rotated = Quaternion::RotateVector(rotation, &q, b);
    axisB = _mm_load_ps(&rotated->x);
    particleNormal.CopyXYZ(contactPoint);
    const double offset = 0.01f;
    scratch.x = surfaceNormal.x * offset;
    scratch.y = surfaceNormal.y * offset;
    scratch.z = surfaceNormal.z * offset;
    position = _mm_add_ps(particleNormal.v, scratch.v);
    if (actor != 0)
    {
        ReleasePhysicsActor();
    }
}

float GraphicsStructures::SpriteParticle::s_twoPi = 6.2831855f;
