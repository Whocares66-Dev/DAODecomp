#pragma once
// GraphicsStructures::ObjectNodeEmitterMesh<T>: the mesh-particle emitter (T =
// MeshParticle, 0x60 bytes each), a class template like
// ObjectNodeEmitterSprite. ObjectNodeEmitter (0x500 bytes) plus the particle
// array at +0x500 (Array, 12 bytes) and the submission-queue program of the
// draw batch at +0x50C. Vftable 0x00AFAC34 and the secondary tables
// 0x00AFAC14/AC00/ABF4 (adjustor destructors 0x00583410/005833D0/005833F0;
// GetMemoryFootprint 0x005832B0 is in the +12 table). Overrides the same slots
// as the sprite emitter does.
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/Array.h"
#include "Renderer/SubmissionQueueProgram.h"

namespace GraphicsStructures
{
class MeshParticle;

template <class T> class ObjectNodeEmitterMesh : public ObjectNodeEmitter
{
  public:
    ObjectNodeEmitterMesh(Object *owner,
                          ObjectNodeBlueprint *blueprint); // 0x00583D10
    virtual ~ObjectNodeEmitterMesh();                      // 0x00583340 (deleting 0x005834E0)
    virtual int GetKind();                                 // 0x005832F0
    virtual void GetMemoryFootprint(int *a, int *b);       // 0x005832B0
    virtual bool InitializeDrawBatch();                    // 0x00583420
    virtual void Update(bool presimulate,
                        float dt); // 0x00583F80 (ret 8: the byte at [ebp+8], dt at [ebp+0xC])
    virtual void RegisterPhysics(Physics::IPhysicsScene *physicsWorld);   // 0x00455850 (folded no-op (ret 4))
    virtual void UnregisterPhysics(Physics::IPhysicsScene *physicsWorld); // 0x00455850 (folded no-op (ret 4))
    virtual unsigned int GetParticleCount();                              // 0x00550300 (folded with the sprite emitter)
    virtual void Render(Renderer::RenderContext *context);                // 0x00583640
    virtual void UpdateBonePalette();                                     // 0x005BDCF0 (folded no op)
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass,
                              unsigned int index); // 0x00583960
    virtual void SpawnParticle(float *position, float *direction, EmitterUpdateContext *updateContext,
                               bool directionGiven); // 0x00583DC0

    Array<T> particles;                     // +0x500
    Renderer::SubmissionQueueProgram queue; // +0x50C
    int spawnedParticleCount;               // +0x564, incremented by SpawnParticle
};
} // namespace GraphicsStructures
