// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontManager.h"

// FUNCTION: 0x0099ED30
void GFxFontManager::RemoveFontHandle(GFxFontHandle *phandle)
{
    if (phandle != pEmptyFont)
        CreatedFonts.remove(phandle);
}

// Detaches every created handle from this manager and forgets them.
// FUNCTION: 0x0099ED50
void GFxFontManager::CleanCache()
{
    for (FontSet::iterator it = CreatedFonts.begin(); it != CreatedFonts.end(); ++it)
        it->pNode->pFontManager = 0;
    CreatedFonts.clear();
}

// FUNCTION: 0x0099FD60
void GFxFontManager::CommonInit()
{
    GPtr<GFxFontData> pfontData = *new GFxFontData;
    GPtr<GFxFontResource> pfont = *new GFxFontResource(pfontData, 0);
    pEmptyFont = *new GFxFontHandle(0, pfont);
}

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
