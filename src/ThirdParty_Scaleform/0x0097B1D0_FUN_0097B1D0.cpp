#include "gfx/GFxCharacter.h"

// Forwards const GetASEnvironment() (slot 22, +0x58) to non-const GetASEnvironment() (slot 23, +0x5C).
// FUNCTION: 0x0097B1D0
const GASEnvironment* GFxCharacter::GetASEnvironment() const
{
    return const_cast<GFxCharacter*>(this)->GetASEnvironment();
}
