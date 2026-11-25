#include "GraphicsStructures/ObjectNodeEmitterSpriteLinked.h"

// FUNCTION: 0x005846E0
template<>
GraphicsStructures::ObjectNodeEmitterSpriteLinked<GraphicsStructures::PhysicsSpriteParticle>::~ObjectNodeEmitterSpriteLinked()
{
    ReleaseDrawBatch();
}
