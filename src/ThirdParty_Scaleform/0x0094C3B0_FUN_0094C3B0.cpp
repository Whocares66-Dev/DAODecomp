// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeNoStyles.h"

// Returns the address of the shape's PathsInfo block (+0x3C).
// FUNCTION: 0x0094C3B0
const UByte* GFxShapeNoStyles::vf16() const
{
    return reinterpret_cast<const UByte*>(&Paths);
}
