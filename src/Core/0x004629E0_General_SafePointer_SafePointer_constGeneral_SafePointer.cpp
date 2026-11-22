#include "General/SafePointerList.h"  // verified class header (tools/adopt.py)

namespace General {

template<>
class SafePointer<Renderer::ObjectNodeLightReference> {
public:
    int unk0;
    unsigned char unk4;
    SafePointer(const SafePointer& source);
};

}

// FUNCTION: 0x004629E0
General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer(const SafePointer& source)
{
    if (this != &source) {
        unk4 = source.unk4;
        void* target = (void*)source.unk0;
        unk0 = (int)target;
        if (target != 0) {
            ((General::SafePointerList<Renderer::ObjectNodeLightReference>*)target)->AddReference(this, unk4);
        }
    }
}
