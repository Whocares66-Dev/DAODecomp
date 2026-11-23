#include "General/SafePointerList.h"  // verified class header (tools/adopt.py)
#include "General/SafePointer.h"

// FUNCTION: 0x00462CE0
template<>
General::SafePointer<Renderer::ObjectNodeLightReference>& General::SafePointer<Renderer::ObjectNodeLightReference>::operator=(void* light)
{
    if (target != 0) {
        ((General::SafePointerList<Renderer::ObjectNodeLightReference>*)target)->RemoveReference(this, weak);
    }
    target = static_cast<Renderer::ObjectNodeLightReference*>(light);
    weak = 0;
    if (light != 0) {
        ((General::SafePointerList<Renderer::ObjectNodeLightReference>*)light)->AddReference(this, 0);
    }
    return *this;
}
