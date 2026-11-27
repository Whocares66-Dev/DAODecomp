// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// Clears dirty/cached-bounds flags (bits 2 and 3) on GFxCharacter::Flags (+0x6A).
// FUNCTION: 0x0097B310
void GFxCharacter::SetDirtyFlag()
{
    Flags &= ~0x0C;
}
