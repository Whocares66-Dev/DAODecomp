#include "GraphicsStructures/ObjectNodeEmitterSprite.h"

// FUNCTION: 0x00552840
template<>
GraphicsStructures::ObjectNodeEmitterSprite<GraphicsStructures::SpriteParticle>::ObjectNodeEmitterSprite(Object* owner, ObjectNodeBlueprint* blueprint)
    : ObjectNodeEmitter(owner, blueprint), particles(0x100)
{
    unk50C = false;
    unk510 = 0;
}
