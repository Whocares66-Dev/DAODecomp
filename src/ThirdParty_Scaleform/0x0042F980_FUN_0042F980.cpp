#include "gfx/GFxButtonCharacter.h"

// Returns pDef at +0x98 (GFxButtonCharacter/GFxEditTextCharacter/GFxSprite vftable slot 17).
// FUNCTION: 0x0042F980
GFxCharacterDef* GFxButtonCharacter::GetCharacterDef() const
{
    return pDef;
}
