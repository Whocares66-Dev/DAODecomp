#include "General/SafePointerList.h"  // verified class header (tools/adopt.py)
namespace General {

template<>
class SafePointer<Renderer::ObjectNodeLightReference> {
public:
    int unk0;
    unsigned char unk4;
    void MakeWeak();
};

}

// FUNCTION: 0x0046A5E0
void General::SafePointer<Renderer::ObjectNodeLightReference>::MakeWeak()
{
    if (unk4 == 0) {
        unk4 = 1;
        if (unk0 != 0) {
            ((General::SafePointerList<Renderer::ObjectNodeLightReference>*)unk0)->ReleaseStrongReference();
        }
    }
}
