// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontManager.h"

// FUNCTION: 0x0099FE30
GFxFontManager::~GFxFontManager()
{
}

// FUNCTION: 0x009A0070
GFxFontManager::GFxFontManager(GFxMovieDefImpl *pdefImpl, GFxFontManagerStates *pstates)
{
    pDefImpl = pdefImpl;
    pFontStates = pstates;
    pUnk18 = 0;
    CommonInit();
}

// FUNCTION: 0x0099ED30
void GFxFontManager::RemoveFontHandle(GFxFontHandle *phandle)
{
    if (phandle != pEmptyFont)
        CreatedFonts.remove(phandle);
}

// FUNCTION: 0x0099FD60
void GFxFontManager::CommonInit()
{
    GPtr<GFxFontData> pfontData = *new GFxFontData;
    GPtr<GFxFontResource> pfont = *new GFxFontResource(pfontData, 0);
    pEmptyFont = *new GFxFontHandle(0, pfont);
}
