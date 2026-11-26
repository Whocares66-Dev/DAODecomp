// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// Returns the byte flag at offset 0x8E (GFxASCharacter slot 40).
// FUNCTION: 0x0091FDD0
bool GFxASCharacter::vfA0()
{
    return unk8E;
}
