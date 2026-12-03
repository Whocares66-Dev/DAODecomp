// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/Text/GFxStyledText.h"
#include "gfx/Text/GFxTextDocView.h"
#include <string.h>

// From src/ThirdParty_Scaleform/0x009287F0_FUN_009287F0.cpp
// FUNCTION: 0x009287F0
void GFxEditTextCharacter::FUN_009287F0()
{
    if (pCSS)
    {
        memset(&pCSS->UrlZones + 1, 0, 0x20);
        pCSS->UrlZones.RemoveAll();
        GFxStyledText *ptext;
        static_cast<GFxStyledText *volatile &>(ptext) = pDocument->GetStyledText();
        GFxString curUrl;
        UInt count = ptext->GetParagraphsCount();
        SPInt start = 0;
        UPInt length = 0;
        UInt32 zoneStorage[sizeof(CSSHolder::UrlZone) / sizeof(UInt32)];
        for (UInt i = 0; i < count; ++i)
        {
            const GFxTextParagraph *ppara = ptext->GetParagraph(i);
            GFxTextParagraph::FormatRunIterator it = ppara->GetIterator();
            for (; !it.IsFinished(); ++it)
            {
                SPInt pos = it->Index + ppara->GetStartIndex();
                if (it->pFormat->IsUrlSet())
                {
                    if (!curUrl.IsEmpty())
                    {
                        if (strcmp(curUrl.ToCStr(), it->pFormat->GetUrl().ToCStr()) != 0)
                        {
                            zoneStorage[1] = 0;
                            zoneStorage[2] = 0;
                            GFxStyledText *copied = pDocument->GetStyledText()->CopyStyledText(start, start + length);
                            zoneStorage[0] = reinterpret_cast<UInt32>(copied);
                            pCSS->UrlZones.InsertRange(start, length,
                                                       *reinterpret_cast<CSSHolder::UrlZone *>(zoneStorage));
                            curUrl.Clear();
                            if (copied)
                                copied->Release();
                        }
                        else
                        {
                            length += it->Length;
                        }
                    }
                    if (curUrl.IsEmpty())
                    {
                        start = pos;
                        length = it->Length;
                        curUrl = it->pFormat->GetUrl();
                    }
                }
            }
        }
        if (!curUrl.IsEmpty())
        {
            zoneStorage[1] = 0;
            zoneStorage[2] = 0;
            GFxStyledText *copied = pDocument->GetStyledText()->CopyStyledText(start, start + length);
            zoneStorage[0] = reinterpret_cast<UInt32>(copied);
            pCSS->UrlZones.InsertRange(start, length, *reinterpret_cast<CSSHolder::UrlZone *>(zoneStorage));
            if (copied)
                copied->Release();
        }
    }
}
