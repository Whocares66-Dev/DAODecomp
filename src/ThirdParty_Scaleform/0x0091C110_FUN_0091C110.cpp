// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxFontResource.h"

bool GFxMovieDataDef::LoadTaskData::GetResourceHandle(GFxResourceHandle* handleArg, GFxResourceId ridArg) const
{
    ResourceLocker lockVar(this);

    ResourceHash::const_iterator irVar = Resources.find(ridArg);
    if (irVar != Resources.end())
    {
        *handleArg = irVar->second;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0091C110
GFxFontResource* GFxMovieDefImpl::GetFontResource(const char* fontName, UInt styleFlags, SearchInfo* psearchInfo)
{
    GFxMovieDataDef* dataDef = GetDataDef();

    GFxFontDataUseNode* pfont = dataDef->GetFirstFont();

    for (; pfont != 0; pfont = pfont->pNext)
    {
        if (pfont->pFontData->MatchFont(fontName, styleFlags))
        {
            GFxResourceBindData rbd;
            pBindData->ResourceBinding.GetResourceData(&rbd, pfont->BindIndex);
            GFxFontResource* pfontRes = (GFxFontResource*)rbd.pResource.GetPtr();
            if (psearchInfo)
            {
                GFxFont* pf = pfontRes->GetFont();
                if ((((UByte)~(pf->GetFontFlags() >> 6)) & 1) == 0)
                {
                    psearchInfo->Status = SearchInfo::FoundInResourcesNeedFaux;
                }
                else if (!(styleFlags & GFxFont::FF_Style_Mask) || pf->HasVectorOrRasterGlyphs())
                {
                    psearchInfo->Status = SearchInfo::FoundInResources;
                }
                else
                {
                    psearchInfo->Status = SearchInfo::FoundInResourcesNoGlyphs;
                }
            }
            return pfontRes;
        }
    }

    GFxImportData* pimport = dataDef->GetFirstImport();

    for (; pimport != 0; pimport = pimport->pNext)
    {
        for (UInt j = 0; j < pimport->Imports.size(); j++)
        {
            if (psearchInfo)
            {
                psearchInfo->ImportSearchUrls.set(pimport->SourceUrl);
            }

            GFxResourceHandle rh;
            if (dataDef->GetResourceHandle(&rh, GFxResourceId(pimport->Imports[j].CharacterId)))
            {
                GFxResource* pres = rh.GetResource(&pBindData->ResourceBinding);

                if (pres && (pres->GetResourceType() == GFxResource::RT_Font))
                {
                    GFxFontResource* pfontRes = (GFxFontResource*)pres;
                    if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                    {
                        if (!pimport->Imports[j].SymbolName.CompareNoCase(fontName) ||
                            !GFxString::CompareNoCase(pfontRes->GetName(), fontName))
                        {
                            if (psearchInfo)
                            {
                                if (pimport->SourceUrl.GetSize() >= 14 &&
                                    !GFxString::CompareNoCase(pimport->SourceUrl.ToCStr() + pimport->SourceUrl.GetSize() - 14, "gfxfontlib.swf"))
                                {
                                    psearchInfo->Status = SearchInfo::FoundInImportsFontLib;
                                }
                                else
                                {
                                    psearchInfo->Status = SearchInfo::FoundInImports;
                                }
                                psearchInfo->ImportSearchName = pimport->SourceUrl;
                            }
                            return pfontRes;
                        }
                    }
                }
            }
        }
    }

    GFxResource* pres = GetResource(fontName);
    if (pres && (pres->GetResourceType() == GFxResource::RT_Font))
    {
        GFxFontResource* pfontRes = (GFxFontResource*)pres;
        if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
        {
            if (psearchInfo)
            {
                psearchInfo->Status = SearchInfo::FoundInExports;
            }
            return pfontRes;
        }
    }
    if (psearchInfo)
    {
        psearchInfo->Status = SearchInfo::NotFound;
    }
    return 0;
}
