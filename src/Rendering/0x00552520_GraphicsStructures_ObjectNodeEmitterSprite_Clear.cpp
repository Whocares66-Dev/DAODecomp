#include "GraphicsStructures/ObjectNodeEmitterSprite.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
#include "GraphicsStructures/PhysicsSpriteParticle.h"
#include "GraphicsStructures/SplatObject.h"
#include "GraphicsStructures/SplatObjectVertexPool.h"

// FUNCTION: 0x00552520
template<>
void GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::Clear()
{
    unsigned int n = particles.size;
    for (unsigned int i = 0; i < n; ++i) {
        particles[i].ReleasePhysicsActor();
    }
    particles.SetSize(0);
    SplatObject* b = splatObject;
    if (b != 0) {
        unsigned int m = b->arr.size;
        for (unsigned int i = 0; i < m; ++i) {
            SplatObject* bb = splatObject;
            bb->vertexPool->ReleaseSlot(bb->arr[i].poolSlot);
        }
        splatObject->arr.SetSize(0);
    }
}