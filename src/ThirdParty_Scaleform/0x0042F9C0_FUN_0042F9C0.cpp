#include "gfx/GFxButtonCharacter.h"

// Returns pASButtonObj at +0xB8 (GFxButtonCharacter vftable slot 53, GetASObject).
// FUNCTION: 0x0042F9C0
GASObject* GFxButtonCharacter::GetASObject()
{
    return pASButtonObj;
}
