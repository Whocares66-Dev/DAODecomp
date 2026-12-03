// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxEditTextCharacter.h"
#include "gfx/GFxLog.h"

// From src/ThirdParty_Scaleform/0x009256D0_FUN_009256D0.cpp
// FUNCTION: 0x009256D0
void GFxEditTextCharacter::GetInitialFormats(GFxTextFormat *ptextFmt, GFxTextParagraphFormat *pparaFmt)
{
    ptextFmt->InitByDefaultValues();
    pparaFmt->InitByDefaultValues();

    if (pDef->FontId.GetIdIndex() != 0)
    {
        GFxResourceBindData rbd = pBinding->GetResourceData(pDef->pFont);
        if (!rbd.pResource)
        {
            GPtr<GFxLog> plog = GetLog();
            if (plog)
            {
                plog->LogError("Error: Resource for font id = %d is not found in text field id = %d, def text = '%s'\n",
                               pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
            }
        }
        else if (rbd.pResource->GetResourceType() != GFxResource::RT_Font)
        {
            GPtr<GFxLog> plog = GetLog();
            if (plog)
            {
                plog->LogError("Error: Font id = %d is referring to non-font resource in text field id = %d, "
                               "def text = '%s'\n",
                               pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
            }
        }
        else
        {
            GFxFontResource *pfont = static_cast<GFxFontResource *>(rbd.pResource.GetPtr());
            if (pfont)
            {
                ptextFmt->SetFontName(pfont->GetName());
                if (!pDef->IsHtml())
                {
                    ptextFmt->SetBold(pfont->IsBold());
                    ptextFmt->SetItalic(pfont->IsItalic());
                    if (!pDef->DoesUseDeviceFont() && ((unsigned char)(~(pfont->GetFont()->GetFontFlags() >> 6)) & 1))
                    {
                        GPtr<GFxFontHandle> pfontHandle = *new GFxFontHandle(0, pfont);
                        ptextFmt->SetFontHandle(pfontHandle);
                    }
                }
            }
        }
    }

    ptextFmt->SetFontSizeInTwips((UInt)pDef->TextHeight);
    ptextFmt->SetColor(pDef->Color);

    GFxTextParagraphFormat defaultParaFmt;
    switch (pDef->Alignment)
    {
    case GFxEditTextCharacterDef::ALIGN_LEFT:
        pparaFmt->SetAlignment(GFxTextParagraphFormat::Align_Left);
        break;
    case GFxEditTextCharacterDef::ALIGN_RIGHT:
        pparaFmt->SetAlignment(GFxTextParagraphFormat::Align_Right);
        break;
    case GFxEditTextCharacterDef::ALIGN_CENTER:
        pparaFmt->SetAlignment(GFxTextParagraphFormat::Align_Center);
        break;
    case GFxEditTextCharacterDef::ALIGN_JUSTIFY:
        pparaFmt->SetAlignment(GFxTextParagraphFormat::Align_Justify);
        break;
    }

    if (pDef->HasLayout())
    {
        pparaFmt->SetLeftMargin((UInt)TwipsToPixels(pDef->LeftMargin));
        pparaFmt->SetRightMargin((UInt)TwipsToPixels(pDef->RightMargin));
        pparaFmt->SetIndent((SInt)TwipsToPixels(pDef->Indent));
        pparaFmt->SetLeading((SInt)TwipsToPixels(pDef->Leading));
    }
}
