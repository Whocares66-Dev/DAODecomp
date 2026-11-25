// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// Concatenates the matrices from the level's root down to this character.
// FUNCTION: 0x0097B090
void GFxCharacter::GetLevelMatrix(Matrix *pm) const
{
    GASSERT(pm);
    if (pParent)
    {
        pParent->GetLevelMatrix(pm);
        pm->Prepend(GetMatrix());
    }
    else
    {
        *pm = Matrix();
    }
}
