#include "GraphicsStructures/ObjectNodeEmitterGroup.h"
#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0053D5A0
void GraphicsStructures::ObjectNodeEmitterGroup::UpdateBonePalette()
{
    unsigned count = emitters.size();
    for (unsigned i = 0; i < count; ++i) {
        Graphics::IBaseObject* r = emitters[i]->GetOwnerObject();
        unsigned flags = r->GetFlags();
        if (flags & 0x20) {
            emitters[i]->UpdateBonePalette();
        }
    }
}
