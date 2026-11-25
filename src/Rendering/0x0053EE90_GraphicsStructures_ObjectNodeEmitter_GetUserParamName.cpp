#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "GraphicsStructures/ObjectNodeEmitterBlueprint.h"
// FUNCTION: 0x0053EE90
void GraphicsStructures::ObjectNodeEmitter::GetUserParamName(void* out)
{
    *static_cast<ECBase::ECString*>(out) = emitterBlueprint->wsD;
}
