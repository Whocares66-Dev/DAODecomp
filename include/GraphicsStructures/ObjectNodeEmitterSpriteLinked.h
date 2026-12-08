#pragma once
// GraphicsStructures::ObjectNodeEmitterSpriteLinked<T>: the ribbon emitter, a
// ObjectNodeEmitterSprite<T> with four more members at +0x520 (sizeof 0x530).
// Vftables (SpriteParticle): 0x00AFADAC, the secondary tables
// 0x00AFAD8C/AD78/AD6C and 0x00AFACDC; (PhysicsSpriteParticle): 0x00AFAF3C, ...
#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
namespace Physics { class IPhysicsScene; }

namespace GraphicsStructures
{
extern unsigned int ParticleRandomSeedRibbon; // 0x00C32234, the ribbon's random seed
template <class T> class ObjectNodeEmitterSpriteLinked : public ObjectNodeEmitterSprite<T>
{
  public:
    ObjectNodeEmitterSpriteLinked(Object *owner, ObjectNodeBlueprint *blueprint); // 0x00586090 / 0x00585830
    virtual ~ObjectNodeEmitterSpriteLinked();                                     // 0x005848A0 / 0x005846E0
    virtual void GetMemoryFootprint(int *a, int *b);                              // 0x00584860
    virtual void Render(Renderer::RenderContext *context);                                           // 0x00584790
    virtual void UnregisterPhysics(Physics::IPhysicsScene *physicsWorld);                           // 0x00584D40
    virtual void SpawnParticle(float *position, float *direction, EmitterUpdateContext *updateContext,
                               bool directionGiven);             // 0x00584A90
    virtual unsigned GetParticleCount();                         // 0x00584760
    virtual void UpdateParticles(EmitterUpdateContext *updateContext, float dt); // 0x00584FC0
    virtual void Clear();                                        // 0x00584DB0
    virtual bool CreateDrawBatch(VertexElement *vertexDeclaration);       // 0x005861A0
    virtual void Fill();                                         // 0x005850E0
    virtual void RemoveOldestParticle(unsigned int index);       // 0x00584F80
    unsigned int NextRingIndex(unsigned int index);              // 0x00584920 (both instances share it)

    unsigned int ringHead; // +0x520
    unsigned int ringTail; // +0x524
    unsigned int segmentCursor; // +0x528
    float flipPhase;        // +0x52C
};
} // namespace GraphicsStructures
