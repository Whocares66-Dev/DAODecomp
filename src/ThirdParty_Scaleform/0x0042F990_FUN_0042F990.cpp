#include "gfx/GFxSprite.h"

// Returns pRoot at +0x9C (GFxSprite vftable slot 16, folded with GFxButtonCharacter::GetScale9Grid slot 14).
// FUNCTION: 0x0042F990
GFxMovieRoot* GFxSprite::GetMovieRoot() const
{
    return pRoot;
}
