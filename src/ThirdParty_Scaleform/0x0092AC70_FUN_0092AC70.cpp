// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxEditTextCharacter.h"

// Returns ASTextFieldObj at offset 0xEC (GFxEditTextCharacter::GetASObject, slots 53/54).
// FUNCTION: 0x0092AC70
GASObject* GFxEditTextCharacter::GetASObject() const
{
    return ASTextFieldObj;
}
