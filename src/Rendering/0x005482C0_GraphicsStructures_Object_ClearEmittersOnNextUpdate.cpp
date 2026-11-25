#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"

// FUNCTION: 0x005482C0
void GraphicsStructures::Object::ClearEmittersOnNextUpdate()
{
    unsigned int count = emitters.size();
    unsigned int i = 0;
    if (i < count) {
        do {
            emitters[i]->b4dc = true;
            ++i;
        } while (i < count);
    }
}
