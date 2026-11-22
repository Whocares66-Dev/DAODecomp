#include "General/SafePointerList.h"  // verified class header (tools/adopt.py)
namespace General {

template<>
class SafePointer<Renderer::ObjectNodeLightReference> {
public:
    int unk0;
    int unk4;
    void Reset();
};

}

// FUNCTION: 0x00462920
void General::SafePointer<Renderer::ObjectNodeLightReference>::Reset()
{
    if (unk0 != 0) {
        ((General::SafePointerList<Renderer::ObjectNodeLightReference>*)unk0)->RemoveReference(this, (unsigned char)unk4);
    }
    unk0 = 0;
}
