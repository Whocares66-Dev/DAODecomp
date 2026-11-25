#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x00584DB0
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::Clear()
{
    unsigned int index = unk520;
    if (index != unk524) {
        do {
            particles[index].ReleasePhysicsActor();
            index = NextRingIndex(index);
        } while (index != unk524);
    }
    unk520 = 0;
    unk524 = 0;
}