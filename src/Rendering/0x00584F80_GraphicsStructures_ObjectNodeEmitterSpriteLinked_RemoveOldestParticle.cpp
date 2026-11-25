#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x00584F80
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::RemoveOldestParticle(unsigned int index)
{
    particles[index].ReleasePhysicsActor();
    unk520 = NextRingIndex(unk520);
}