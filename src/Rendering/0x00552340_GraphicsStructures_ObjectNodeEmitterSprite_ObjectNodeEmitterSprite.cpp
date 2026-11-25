#include "GraphicsStructures/ObjectNodeEmitterSprite.h"

// FUNCTION: 0x00552340
template<>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::PhysicsSpriteParticle>::ObjectNodeEmitterSprite(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50C = false;
    unk510 = 0;
}
