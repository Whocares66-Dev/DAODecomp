#include "General/SafePointerList.h"  // verified class header (tools/adopt.py)
// FUNCTION: 0x00462CE0
template<>
General::SafePointer<Renderer::ObjectNodeLightReference>& General::SafePointer<Renderer::ObjectNodeLightReference>::operator=(void* light)
{
    int& unk0 = *(int*)this;
    unsigned char& unk4 = *((unsigned char*)this + 4);
    if (unk0 != 0) {
        ((General::SafePointerList<Renderer::ObjectNodeLightReference>*)unk0)->RemoveReference(this, unk4);
    }
    unk0 = (int)light;
    unk4 = 0;
    if (light != 0) {
        ((General::SafePointerList<Renderer::ObjectNodeLightReference>*)light)->AddReference(this, 0);
    }
    return *this;
}
