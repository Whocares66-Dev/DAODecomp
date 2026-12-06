// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontLib.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxFontResource.h"

typedef GTL::garray_base<GPtr<GFxMovieDataDef>, GTL::garray<GPtr<GFxMovieDataDef> > > GFxMovieDataDefPtrArrayBase;

class GFxFontLibImpl : public GNewOverrideBase
{
  public:
    GTL::garray<GPtr<GFxMovieDataDef> > FontMovies;
};

// FUNCTION: 0x0090D5F0
void GFxFontLib::FontResult::SetResult(GFxMovieDef *movie, GFxFontResource *font)
{
    if (movie)
        movie->AddRef();
    if (font)
        font->AddRef();
    if (pMovieDef)
        pMovieDef->Release();
    if (pFontResource)
        pFontResource->Release();
    pFontResource = font;
    pMovieDef = movie;
}

// FUNCTION: 0x0090D640
GFxFontLib::FontResult::~FontResult()
{
    if (pMovieDef)
        pMovieDef->Release();
    if (pFontResource)
        pFontResource->Release();
}

// FUNCTION: 0x0090D6B0
bool GFxFontLib::FindFont(FontResult *presult, const char *name, UInt fontFlags, GFxMovieDef *puserDef,
                          GFxSharedState *psharedStates)
{
    fontFlags &= GFxFont::FF_CreateFont_Mask | GFxFont::FF_DeviceFont;

    if (!pImpl)
        return 0;

    GFxMovieDataDef *pdef = 0;
    UInt fontBindIndex = 0;
    bool fontFound = 0;

    for (UInt i = 0; (i < pImpl->FontMovies.size()) && !fontFound; i++)
    {
        pdef = pImpl->FontMovies[i];
        pdef->WaitForLoadFinish();

        GFxFontDataUseNode *pfont = pdef->GetFirstFont();
        while (pfont)
        {
            if (pfont->pFontData->MatchFont(name, fontFlags))
            {
                fontBindIndex = pfont->BindIndex;
                fontFound = 1;
                break;
            }
            pfont = pfont->pNext;
        }
    }

    if (!fontFound)
        return 0;

    GFxMovieDefImpl *puserDefImpl = static_cast<GFxMovieDefImpl *>(puserDef);
    GPtr<GFxLoadStates> pls = *new GFxLoadStates(puserDefImpl->pLoaderImpl, psharedStates, puserDefImpl->pBindStates);
    GPtr<GFxMovieDefImpl> pfontMovieDef =
        *GFxLoaderImpl::CreateMovie_LoadState(pls, pdef, puserDefImpl->GetLoadFlags() | GFxLoader::LoadWaitCompletion);

    if (!pfontMovieDef)
        return 0;

    GFxResourceBindData rbd;
    pfontMovieDef->GetResourceBinding().GetResourceData(&rbd, fontBindIndex);
    if (rbd.pResource)
    {
        presult->SetResult(pfontMovieDef, static_cast<GFxFontResource *>(rbd.pResource.GetPtr()));
        return 1;
    }

    return 0;
}

// From src/ThirdParty_Scaleform/0x0090D8C0_FUN_0090D8C0.cpp
// FUNCTION: 0x0090D8C0 std::garray_base::push_back
template void GFxMovieDataDefPtrArrayBase::push_back(const GPtr<GFxMovieDataDef> &);

// FUNCTION: 0x0090D910
void GFxFontLib::AddFontsFrom(GFxMovieDef *movie, bool pinFonts)
{
    if (pImpl && movie)
    {
        GFxMovieDefImpl *impl = static_cast<GFxMovieDefImpl *>(movie);
        pImpl->FontMovies.push_back(impl->GetDataDef());
        if (pinFonts)
            impl->PinResource();
    }
}

// FUNCTION: 0x0090D970
GFxFontLib::GFxFontLib() : GFxState(GFxState::State_FontLib)
{
    pImpl = new GFxFontLibImpl;
}

// FUNCTION: 0x0090D9C0
GFxFontLib::~GFxFontLib()
{
    delete pImpl;
}

// FUNCTION: 0x0090D660 GFxResourceBinding::GetResourceData
