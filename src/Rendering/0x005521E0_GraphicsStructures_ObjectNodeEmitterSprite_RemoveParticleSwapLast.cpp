#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"

// FUNCTION: 0x005521E0
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::RemoveParticleSwapLast(unsigned int index, Array<PhysicsSpriteParticle>* array)
{
    int count = array->size;
    (*array)[index].ReleasePhysicsActor();
    unsigned int last = count - 1;
    if (index != last) {
        PhysicsSpriteParticle* src = &(*array)[last];
        PhysicsSpriteParticle* dst = &(*array)[index];
        *dst = *src;
        PhysicsSpriteParticle* tail = &(*array)[last];
        tail->physicsScene = 0;
        tail->actor = 0;
    }
    (*array)[index].RebindActorUserData();
    array->SetSize(last);
}