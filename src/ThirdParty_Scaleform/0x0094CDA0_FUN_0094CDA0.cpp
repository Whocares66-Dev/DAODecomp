// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeWithStyles.h"

// Returns the shape's MaxStrokeExtent (+0x74).
// FUNCTION: 0x0094CDA0
Float GFxShapeWithStyles::vf15_00948960() const
{
    return MaxStrokeExtent;
}
