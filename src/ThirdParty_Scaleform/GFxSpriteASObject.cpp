// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxSprite.h"

// FUNCTION: 0x0096CFA0
GASObject *GFxSprite::GetASObject()
{
    if (!ASMovieClipObj)
        ASMovieClipObj = *new GASMovieClipObject(GetGC(), this);
    return ASMovieClipObj;
}

// FUNCTION: 0x0096D010
GASObject *GFxSprite::GetASObject() const
{
    return const_cast<GFxSprite *>(this)->GFxSprite::GetASObject();
}

// FUNCTION: 0x0096D640
void GFxSprite::SetHasButtonHandlers(bool has)
{
    GASMovieClipObject *movieClip = static_cast<GASMovieClipObject *>(GFxSprite::GetASObject());
    if (movieClip)
        movieClip->SetHasButtonHandlers(has);
}
