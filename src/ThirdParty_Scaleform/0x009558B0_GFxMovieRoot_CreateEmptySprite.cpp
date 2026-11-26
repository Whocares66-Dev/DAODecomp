// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

// FUNCTION: 0x009558B0
GFxSprite* GFxMovieRoot::CreateEmptySprite(GFxLoadStates* pls, SInt level)
{
    GFxResourceKey key = GFxMovieDataDef::CreateMovieFileKey("", 0, 0, 0, 0);
    GPtr<GFxMovieDataDef> pdataDef = *new GFxMovieDataDef(key, GFxMovieDataDef::MT_Empty, "");
    GPtr<GFxMovieDefImpl> pdefImpl;
    if (pdataDef)
    {
        pdataDef->InitEmptyMovieDef();
        pls->SetRelativePathForDataDef(pdataDef);
        pdefImpl = *new GFxMovieDefImpl(
            pdataDef, pls->GetBindStates(), pls->pLoaderImpl, 0, pSharedState->GetDelegate(), true);
    }
    if (!pdefImpl)
        return 0;
    GFxSprite* psprite = new GFxSprite(pdataDef, pdefImpl, this, 0, GFxResourceId(0x40000), true);
    psprite->SetLevel(level);
    SetLevelMovie(level, psprite);
    return psprite;
}
