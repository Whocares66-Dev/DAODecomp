// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeNoStyles.h"

// Virtual slot 7: forwards to GFxShapeNoStyles::ComputeGeometryHash().
// FUNCTION: 0x00948C70
UInt32 GFxShapeNoStyles::vf07() const
{
    return ComputeGeometryHash();
}
