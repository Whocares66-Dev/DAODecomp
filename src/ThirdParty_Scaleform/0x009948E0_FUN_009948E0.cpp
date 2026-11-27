// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextDocView.h"
#include "gfx/GFxFontManager.h"

extern GFxFontHandle* __fastcall FUN_0099E950(GFxFontManager*);

// FUNCTION: 0x009948E0
GFxFontHandle* GFxTextDocView::FindFont(FindFontInfo* pfontInfo)
{
    GASSERT(pfontInfo);
    GASSERT(pfontInfo->pCurrentFormat);

    if (!pfontInfo->pCurrentFont || !pfontInfo->pPrevFormat ||
        !pfontInfo->pCurrentFormat->IsFontSame(*pfontInfo->pPrevFormat))
    {
        GPtr<GFxFontHandle>* pcachedFont = (pfontInfo->pFontCache) ? pfontInfo->pFontCache->get(pfontInfo->pCurrentFormat) : NULL;
        if (pcachedFont)
        {
            pfontInfo->pCurrentFont = *pcachedFont;
        }
        else
        {
            if (pfontInfo->pCurrentFormat->IsFontHandleSet())
            {
                pfontInfo->pCurrentFont = pfontInfo->pCurrentFormat->GetFontHandle();
            }
            else
            {
                GFxFontManager* pfontMgr = GetFontManager();
                if (pfontInfo->pCurrentFormat->IsFontListSet())
                {
                    pfontInfo->pCurrentFont = *pfontMgr->CreateFontHandle(
                        pfontInfo->pCurrentFormat->GetFontList().ToCStr(),
                        pfontInfo->pCurrentFormat->IsBold(),
                        pfontInfo->pCurrentFormat->IsItalic(),
                        DoesUseDeviceFont(),
                        !pfontInfo->pCurrentFormat->IsSingleFontNameSet(),
                        NULL);
                }
                if (!pfontInfo->pCurrentFont)
                {
                    if (!(RTFlags & RTFlags_FontErrorDetected) && pLog)
                    {
                        GFxFontManager::FontSearchPathInfo searchInfo(1);
                        GPtr<GFxFontHandle> pfont = *pfontMgr->CreateFontHandle(
                            pfontInfo->pCurrentFormat->GetFontList().ToCStr(),
                            pfontInfo->pCurrentFormat->IsBold(),
                            pfontInfo->pCurrentFormat->IsItalic(),
                            DoesUseDeviceFont(),
                            !pfontInfo->pCurrentFormat->IsSingleFontNameSet(),
                            &searchInfo);
                        GFxString path = (pDocumentListener) ? pDocumentListener->GetCharacterPath() : GFxString();
                        pLog->LogError("Missing font \"%s\" in \"%s\". Search log:\n%s",
                                       pfontInfo->pCurrentFormat->GetFontList().ToCStr(),
                                       path.ToCStr(),
                                       searchInfo.Info.ToCStr());
                        RTFlags |= RTFlags_FontErrorDetected;
                    }
                    pfontInfo->pCurrentFont = *FUN_0099E950(pfontMgr);
                }
            }

            if (pfontInfo->pFontCache)
                pfontInfo->pFontCache->set(pfontInfo->pCurrentFormat, pfontInfo->pCurrentFont);
        }
    }

    pfontInfo->pPrevFormat = pfontInfo->pCurrentFormat;
    return pfontInfo->pCurrentFont;
}
