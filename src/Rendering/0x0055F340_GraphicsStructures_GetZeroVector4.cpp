#include "Math/Vector4f.h"


namespace GraphicsStructures {
void* __cdecl GetZeroVector4();
}

// FUNCTION: 0x0055F340
void* __cdecl GraphicsStructures::GetZeroVector4(void)
{
    static Math::Vector4f s_zero(0.0f, 0.0f, 0.0f, 0.0f);
    return &s_zero;
}
