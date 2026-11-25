// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// Constructs the character with its parent and stores its character definition.
// FUNCTION: 0x0097BE70
GFxGenericCharacter::GFxGenericCharacter(GFxCharacterDef* pdef, GFxASCharacter* pparent, GFxResourceId id)
    : GFxCharacter(pparent, id)
{
    pDef = pdef;
    GASSERT(pDef);
}

// The bounds slots are emitted with the vftable stored by the constructor above.
// FUNCTION: 0x00943B20 GFxGenericCharacter::GetBounds
// FUNCTION: 0x00943B50 GFxGenericCharacter::GetRectBounds
