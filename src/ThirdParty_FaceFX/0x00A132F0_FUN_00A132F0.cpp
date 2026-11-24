#include "Graphics/MaterialLogicTemp.h"

// FUNCTION: 0x00A132F0
// A FaceFX setter (unnamed in the library: store the argument at +0xC when +8 is empty), written on a stand-in owner
// until its class is known; its own body, not MaterialLogicTemp's SetTechnique 0x005095E0.
void Graphics::MaterialLogicTemp::SetTechnique(void* child)
{
    int* words = reinterpret_cast<int*>(this);
    if (words[2] == 0) {
        words[3] = reinterpret_cast<int>(child);
    }
}
