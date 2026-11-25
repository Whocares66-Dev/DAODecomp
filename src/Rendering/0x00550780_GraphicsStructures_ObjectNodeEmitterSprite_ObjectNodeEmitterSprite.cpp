#include "GraphicsStructures/ObjectNodeEmitterSprite.h"

// FUNCTION: 0x00550780
template<>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::~ObjectNodeEmitterSprite()
{
    ReleaseDrawBatch();
}
