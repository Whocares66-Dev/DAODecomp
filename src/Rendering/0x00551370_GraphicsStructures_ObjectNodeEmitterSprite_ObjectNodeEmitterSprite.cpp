#include "GraphicsStructures/ObjectNodeEmitterSprite.h"

// FUNCTION: 0x00551370
template<>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}
