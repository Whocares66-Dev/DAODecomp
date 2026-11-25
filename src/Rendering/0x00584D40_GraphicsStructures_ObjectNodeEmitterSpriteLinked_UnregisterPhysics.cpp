#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "Physics/IPhysicsScene.h"

// FUNCTION: 0x00584D40
template<>
void GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::UnregisterPhysics(void* physicsWorld)
{
    if (emitterBlueprint->flags130 & 1) {
        static_cast<Physics::IPhysicsScene*>(physicsWorld)->ReleaseMaterial(&owner->textureVariant);
        unsigned int index = unk520;
        if (index != unk524) {
            do {
                particles[index].ReleasePhysicsActor();
                index = NextRingIndex(index);
            } while (index != unk524);
        }
    }
}