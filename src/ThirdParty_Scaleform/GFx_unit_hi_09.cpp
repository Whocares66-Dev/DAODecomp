// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "CSSHandler.h"
#include "gfx/GFxBitmapData.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/Text/GFxStyleSheet.h"

// Loads a bitmap resource by name, including img:// and imgps:// callbacks.
// From src/ThirdParty_Scaleform/0x009A5920_FUN_009A5920.cpp
// FUNCTION: 0x009A5920
GASBitmapData *GASBitmapData::LoadBitmap(GASEnvironment *penv, const GASString &linkageId)
{
    GASBitmapData *pobj = 0;
    GPtr<GFxMovieDefImpl> pmd = penv->GetTarget()->GetResourceMovieDef();
    if (pmd)
    {
        const char *str = linkageId.ToCStr();
        bool isImage = false;
        if (*str == 'i' || *str == 'I')
        {
            GASString lurl = linkageId.ToLower();
            if (lurl.Substring(0, 6) == "img://")
                isImage = true;
            else if (lurl.Substring(0, 8) == "imgps://")
                isImage = true;
        }
        if (isImage)
        {
            GFxSharedState *pshared = penv->GetMovieRoot()->pSharedState;
            GPtr<GFxImageResource> pimageRes =
                *GFxLoaderImpl::LoadMovieImage(str, pshared->GetImageLoader(), pshared->GetLog());
            if (pimageRes)
            {
                pobj = new GASBitmapData(penv);
                pobj->SetImage(penv, pimageRes);
            }
            else
            {
                penv->LogScriptWarning(
                    "GASBitmapData::LoadBitmap: LoadMovieImageCallback failed to load image \"%s\"\n", str);
            }
        }
        else
        {
            GFxResourceBindData resBindData;
            if (!pmd->GetExportedResource(&resBindData, linkageId.ToCStr()))
                return 0;
            if (resBindData.pResource->GetResourceType() != GFxResource::RT_Image)
                return 0;
            GFxImageResource *pimageRes = static_cast<GFxImageResource *>(resBindData.pResource.GetPtr());
            if (pimageRes)
            {
                pobj = new GASBitmapData(penv);
                pobj->SetImage(penv, pimageRes);
            }
        }
    }
    return pobj;
}

// Builds a comma-separated font family list and applies it to each text format.
// From src/ThirdParty_Scaleform/0x009A96E0_FUN_009A96E0.cpp
// FUNCTION: 0x009A96E0
template <>
void TextStyleParserHandler<wchar_t>::FUN_009A96E0(GTL::garray<GFxTextStyle *> &styles,
                                                   const GTL::garray<GFxCSSValue<wchar_t> > &tokens)
{
    UPInt count = tokens.size();
    UPInt i = 0;
    GFxString families;

    while (i < count)
    {
        if (families.GetSize() > 0)
            families.AppendChar(',');

        if (tokens[i].Type == 2)
        {
            ++i;
            if (count < i + 1)
                return;
        }

        int type = tokens[i].Type;
        if (type != 0 && (type != 1 || tokens[i].Length <= 2))
            return;

        const wchar_t *text = tokens[i].pData;
        UPInt length = tokens[i].Length;
        if (type == 1)
        {
            ++text;
            length -= 2;
        }
        families.AppendString(text, (SPInt)length);

        while (i < count && tokens[i++].Type != 5)
        {
        }
    }

    for (UPInt j = 0; j < styles.size(); ++j)
        styles[j]->TextFormat.SetFontList(families.ToCStr());
}
