#include "gfx/GFxSprite.h"

// Forwards const GetASObject() to non-const GFxSprite::GetASObject() (0x0096CFA0).
// FUNCTION: 0x0096D010
GASObject* GFxSprite::GetASObject() const
{
    return const_cast<GFxSprite*>(this)->GFxSprite::GetASObject();
}
