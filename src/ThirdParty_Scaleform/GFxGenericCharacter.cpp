// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"
#include "gfx/GFxCharacterDef.h"

// FUNCTION: 0x0097B680
bool GFxGenericCharacter::PointTestLocal(const GPointF &point, UInt8 hitTestMask) const
{
    return pDef->DefPointTestLocal(point, (hitTestMask & 1) != 0, this);
}

// FUNCTION: 0x0097BE70
GFxGenericCharacter::GFxGenericCharacter(GFxCharacterDef *pdef, GFxASCharacter *pparent, GFxResourceId id)
    : GFxCharacter(pparent, id)
{
    pDef = pdef;
}

// FUNCTION: 0x0097BEB0
void GFxGenericCharacter::Display(GFxDisplayContext &context)
{
    pDef->Display(context, this);
}

// The bounds slots are emitted with the vftable the constructor stores.
// FUNCTION: 0x00943B20 GFxGenericCharacter::GetBounds
// FUNCTION: 0x00943B50 GFxGenericCharacter::GetRectBounds
