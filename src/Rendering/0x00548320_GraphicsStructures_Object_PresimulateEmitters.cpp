#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"

extern float DAT_00ae2e00;

// FUNCTION: 0x00548320
void GraphicsStructures::Object::PresimulateEmitters()
{
    if (blueprint.target != 0) {
        ObjectBlueprint* bp = blueprint.Get();
        float zero = 0.0f;
        if (bp->presimulateTime > zero) {
            unsigned int count = emitters.size();
            unsigned int i = 0;
            if (i < count) {
                do {
                    (*emitters.GetOrDefault(i))->Update(true, DAT_00ae2e00);
                    ++i;
                } while (i < count);
            }
        }
    }
}
