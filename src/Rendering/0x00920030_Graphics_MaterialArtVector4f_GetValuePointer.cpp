// `lea eax,[ecx+0x14]; ret`: a tiny body the linker folded far from the art parameters' unit (0x0050F070..); the
// library names this address for the vector parameter's slot 9.
#include "Graphics/MaterialArtVector4f.h"

// FUNCTION: 0x00920030
void* Graphics::MaterialArtVector4f::GetValuePointer()
{
    return &values;
}
