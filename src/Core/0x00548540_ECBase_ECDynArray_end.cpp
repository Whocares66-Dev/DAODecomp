#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"

// Object::BindEmittersToPhysics 0x0054DD80 calls it on the blueprint's physicsBindRules (+0x270)
// FUNCTION: 0x00548540 ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::End
template GraphicsStructures::EmitterPhysicsBindRule* ECBase::ECDynArray<GraphicsStructures::EmitterPhysicsBindRule>::End();
