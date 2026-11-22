#include "General/SafePointerList.h"  // verified class header (tools/adopt.py)
namespace General {

template<>
class SafePointer<Renderer::ObjectNodeLightReference> {
public:
    int unk0;
    unsigned char unk4;
    SafePointer(void* target);
};

}

// FUNCTION: 0x00462CC0
General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer(void* target)
{
    unk0 = (int)target;
    unk4 = 0;
    if (target != 0) {
        ((General::SafePointerList<Renderer::ObjectNodeLightReference>*)target)->AddReference(this, 0);
    }
}
