// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeBase.h"

// Returns the default maximum stroke extent (100.0f) for shapes without styles.
// FUNCTION: 0x00948960
Float GFxShapeBase::vf15_00948960() const
{
    return 100.0f;
}
