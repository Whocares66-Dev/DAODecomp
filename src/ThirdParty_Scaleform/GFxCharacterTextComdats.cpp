// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxSprite.h"

#pragma inline_depth(0)
void EmitGFxCharacterTextComdats(GFxCharacter *c, const GFxEventId &ev, int *keyMask, const GFxCharacter::Matrix &m)
{
    c->GFxCharacter::GetMovieRoot();
    c->GFxCharacter::GetResourceMovieDef();
    c->GFxCharacter::GetFontManager();
    c->GFxCharacter::GetLevelMovie(0);
    c->GFxCharacter::GetASRootMovie();
    c->GFxCharacter::OnEventLoad();
    c->GFxCharacter::OnKeyEvent(ev, keyMask);
    c->GFxCharacter::GetRectBounds(m);
}
#pragma inline_depth()

// FUNCTION: 0x0091FBA0 GFxCharacter::GetMovieRoot

// FUNCTION: 0x0091FBC0 GFxCharacter::GetResourceMovieDef

// FUNCTION: 0x0091FBD0 GFxCharacter::GetFontManager

// FUNCTION: 0x0091FBE0 GFxCharacter::GetLevelMovie

// FUNCTION: 0x0091FBF0 GFxCharacter::GetASRootMovie

// FUNCTION: 0x0091FC00 GFxCharacter::OnEventLoad

// FUNCTION: 0x0091FC40 GFxCharacter::OnKeyEvent

// FUNCTION: 0x00922F80 GFxCharacter::GetRectBounds

// FUNCTION: 0x0092AB10 GFxCharacter::GetWorldMatrix
GFxCharacter::Matrix (GFxCharacter::*EmitCharacterWorldMatrix())() const
{
    return &GFxCharacter::GetWorldMatrix;
}
