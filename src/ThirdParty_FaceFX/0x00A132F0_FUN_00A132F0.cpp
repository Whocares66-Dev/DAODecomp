#include "Graphics/MaterialLogicTemp.h"

// FUNCTION: 0x00A132F0
void Graphics::MaterialLogicTemp::SetTechnique(void* child)
{
    // Preserve the original accesses at offsets 0x08 and 0x0C.
    if (name.pad[0] == 0) {
        name.pad[1] = reinterpret_cast<int>(child);
    }
}
