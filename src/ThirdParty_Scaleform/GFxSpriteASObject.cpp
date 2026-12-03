// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"

// FUNCTION: 0x0096CFA0
GASObject *GFxSprite::CreateASObject()
{
    if (!ASMovieClipObj)
        ASMovieClipObj = *new GASMovieClipObject(GetGC(), this);
    return ASMovieClipObj;
}

// FUNCTION: 0x0096D010
GASObject *GFxSprite::GetASObject() const
{
    return const_cast<GFxSprite *>(this)->CreateASObject();
}

// The exe's slot 54 holds the const slot's body (0x0096D010): the same code.
GASObject *GFxSprite::GetASObject()
{
    return CreateASObject();
}

// FUNCTION: 0x0096D640
void GFxSprite::SetHasButtonHandlers(bool has)
{
    GASMovieClipObject *movieClip = static_cast<GASMovieClipObject *>(CreateASObject());
    if (movieClip)
        movieClip->SetHasButtonHandlers(has);
}
