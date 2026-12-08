#pragma once
// GraphicsStructures::PhysicsSpriteParticle: a SpriteParticle (0x80 bytes)
// driven by a Physics::PhysicsParticleActor. 0x90 bytes:
// Array<PhysicsSpriteParticle>::operator[] 0x005502C0 strides 0x90. The
// constructor 0x00553F40 zeroes +0x80 and +0x84; CreatePhysicsActor 0x00554080
// stores its scene argument at +0x84 and the new actor at +0x80;
// RemoveParticleSwapLast 0x005521E0 clears both on the moved-from particle.
// The emitter it belongs to is GraphicsStructures/ObjectNodeEmitterSprite.h /
// ObjectNodeEmitterSpriteLinked.h.
#include "GraphicsStructures/SpriteParticle.h"

namespace Physics
{
class PhysicsParticleActor;
class PhysicsScene;
} // namespace Physics
namespace GraphicsStructures
{
class ObjectNodeEmitter;
class EmitterParameters;
struct EmitterUpdateContext;

class PhysicsSpriteParticle : public SpriteParticle
{
  public:
    PhysicsSpriteParticle();                                                  // 0x00553F40
    ~PhysicsSpriteParticle();                                                 // 0x00553FF0
    void ReleasePhysicsActor();                                               // 0x00553F60
    void SetActorRadius(float radius);                                        // 0x00553FB0
    void RebindActorUserData();                                               // 0x00553FD0
    PhysicsSpriteParticle *CopyActorFrom(const PhysicsSpriteParticle *other); // 0x00554050
    void CreatePhysicsActor(Physics::PhysicsScene *scene,
                            ObjectNodeEmitter *emitter); // 0x00554080
    void UpdateFromPhysics(EmitterUpdateContext *updateContext, EmitterParameters *params,
                           float dt);                        // 0x00554220
    void OnContact(float *contactPoint, float *contactNormal); // 0x00554280

    Physics::PhysicsParticleActor *actor; // +0x80
    Physics::PhysicsScene *physicsScene;  // +0x84
};
} // namespace GraphicsStructures
typedef char PhysicsSpriteParticle_size_0x90[sizeof(GraphicsStructures::PhysicsSpriteParticle) == 0x90 ? 1 : -1];
