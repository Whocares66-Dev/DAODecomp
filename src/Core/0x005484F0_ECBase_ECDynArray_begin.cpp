#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

// Object::BindEmittersToPhysics 0x0054DD80 calls it on the blueprint's physicsBindRules (+0x270)
// FUNCTION: 0x005484F0 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::Begin
template GraphicsStructures::EmitterPhysicsBindRule* ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::Begin();
