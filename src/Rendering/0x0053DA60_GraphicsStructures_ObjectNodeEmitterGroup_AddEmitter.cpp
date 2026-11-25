#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0053DA60
void GraphicsStructures::ObjectNodeEmitterGroup::AddEmitter(ObjectNodeEmitter* emitterNode)
{
    if (emitters.IndexOf(emitterNode) == -1) {
        emitters.push_back(emitterNode);
    }
}
