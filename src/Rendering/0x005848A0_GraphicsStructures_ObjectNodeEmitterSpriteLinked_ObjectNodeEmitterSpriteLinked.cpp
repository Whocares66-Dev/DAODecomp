#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"

// FUNCTION: 0x005848A0
template<>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::SpriteParticle>::~ObjectNodeEmitterSpriteLinked()
{
    ReleaseDrawBatch();
}
