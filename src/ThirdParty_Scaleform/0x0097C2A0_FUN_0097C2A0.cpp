// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// Keeps the current geometry before the flag changes whether timeline moves apply.
// FUNCTION: 0x0097C2A0
void GFxASCharacter::SetAcceptAnimMoves(bool accept)
{
    if (!pGeomData)
    {
        GeomDataType geomData;
        SetGeomData(GetGeomData(geomData));
    }
    SetAcceptAnimMovesFlag(accept);
    SetDirtyFlag();
}
