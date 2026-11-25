#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"

// FUNCTION: 0x005483B0
void GraphicsStructures::Object::ReloadEmitterParameters()
{
    unsigned count = emitters.InlineSize();
    for (unsigned i = 0; i < count; ++i) {
        ObjectNodeEmitter** p;
        if (i < emitters.InlineSize())
            p = emitters.RawFirst() + i;
        else
            p = &ECBase::ECDynArray<ObjectNodeEmitter*>::s_default;
        (*p)->LoadLiveParametersFromBlueprint();
    }
}
