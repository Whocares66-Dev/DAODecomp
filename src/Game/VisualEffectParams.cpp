#include "../../include/VisualEffectParams.h"

// From src/Game/0x007E9B50_VisualEffectParams_SetTint.cpp
// FUNCTION: 0x007E9B50
void VisualEffectParams::SetTint(void* rgba)
{
    if (this->tint == 0) {
        this->tint = (Math::VectorUA4f*)operator new(0x10);
    }
    this->tint->Math::VectorUA4f::VectorUA4f(rgba);
}
