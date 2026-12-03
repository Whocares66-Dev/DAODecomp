// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxFontLib.h"
#include "gfx/GFxMovieDef.h"

// From src/ThirdParty_Scaleform/0x0091E620_FUN_0091E620.cpp
// FUNCTION: 0x0091E620
bool GFxFontResourceCreator::CreateResource(DataHandle hdata, GFxResourceBindData *pbindData, GFxLoadStates *plp) const
{
    GFxFont *pfd = (GFxFont *)hdata;
    GASSERT(pfd);
    for (UPInt i = 0; i < plp->SubstituteFontMovieDefs.size(); i++)
    {
        GFxMovieDefImpl *pdefImpl = plp->SubstituteFontMovieDefs[i];
        GFxMovieDataDef::LoadTaskData *pdata = pdefImpl->GetDataDef()->pData;
        GFxFontDataUseNode *pnode = pdata->GetFirstFont();
        for (; pnode != 0; pnode = pnode->pNext)
        {
            GFxFont *pother = pnode->pFontData;
            if (pother->GetGlyphShapeCount() > 0 && pfd->MatchFont(pother->GetName(), pother->GetCreateFontFlags()))
            {
                pdefImpl->GetResourceBinding().GetResourceData(pbindData, pnode->BindIndex);
                return true;
            }
        }
    }
    if (!pfd->HasVectorOrRasterGlyphs() && pfd->GetName())
        pfd->SetNotResolvedFlag();
    if (!pbindData->pResource)
        pbindData->pResource = *new GFxFontResource(pfd, pbindData->pBinding);
    return pbindData->pResource ? 1 : 0;
}

GFxFontResourceCreator g_fontResourceCreator;
