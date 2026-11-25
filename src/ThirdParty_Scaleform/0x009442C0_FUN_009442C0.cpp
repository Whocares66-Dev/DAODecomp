// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxText.h"

// Constructs an empty static text definition with an identity matrix.
// FUNCTION: 0x009442C0
GFxStaticTextCharacterDef::GFxStaticTextCharacterDef()
    : Flags(0)
{
}

// The bounds slot is emitted with the vftable stored by the constructor above.
// FUNCTION: 0x00944310 GFxStaticTextCharacterDef::GetBoundsLocal
