#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0053D520
void GraphicsStructures::ObjectNodeEmitterGroup::Render(void* context)
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeEmitter* e = emitters[i];
        e->Render(context);
    }
}
