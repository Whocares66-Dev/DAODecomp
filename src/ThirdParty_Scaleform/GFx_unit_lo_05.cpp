// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxFontResource.h"

// Creates font resources for the entries and appends an empty resource slot.
// From src/ThirdParty_Scaleform/0x0091BFE0_FUN_0091BFE0.cpp
// FUNCTION: 0x0091BFE0
bool GFxMovieDefImpl::BindTaskData::ResolveImportThroughFontLib(GFxImportData *pimport)
{
    for (UInt i = 0; i < pimport->Imports.size(); ++i)
    {
        GFxImportData::Symbol &symbol = pimport->Imports[i];
        GFxResourceBindData bindData;
        bindData.pBinding = &ResourceBinding;
        GPtr<GFxFontData> pfontData = *new GFxFontData(symbol.SymbolName.ToCStr(), 0);
        pfontData->SetNotResolvedFlag();
        bindData.pResource = *new GFxFontResource(pfontData, &ResourceBinding);
        SetResourceBindData(GFxResourceId(symbol.CharacterId), bindData, symbol.SymbolName.ToCStr());
    }
    GLock::Locker lock(&ImportSourceLock);
    ImportSourceMovies.push_back(GPtr<GFxMovieDefImpl>());
    return true;
}
