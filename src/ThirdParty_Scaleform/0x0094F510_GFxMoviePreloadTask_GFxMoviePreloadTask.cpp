// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"

static GFxString GFx_MakeGfxUrl(const GFxString& url)
{
    GFxString res;
    if (url.GetSize() > 4 && GFxString::CompareNoCase(url.ToCStr() + url.GetSize() - 4, ".swf") == 0)
    {
        res = url;
        res.Resize(res.GetSize() - 4);
        res += ".gfx";
    }
    return res;
}

// FUNCTION: 0x0094F510
GFxMoviePreloadTask::GFxMoviePreloadTask(GFxMovieRoot* pmovieRoot, const GFxString& url, bool stripped, bool quietOpen)
    : GFxTask(GFxTask::Id_MovieDataLoad), Url(url), Done(0)
{
    pLoadStates = *new GFxLoadStates(pmovieRoot->pLevel0Def->pLoaderImpl, pmovieRoot->GetSharedImpl());
    LoadFlags = (pmovieRoot->pLevel0Def->GetLoadFlags() & ~(GFxLoader::LoadWaitCompletion | GFxLoader::LoadWaitFrame1))
                | GFxLoader::LoadImageFiles;
    if (quietOpen)
        LoadFlags |= GFxLoader::LoadQuietOpen;
    pmovieRoot->GetLevel0Path(&Level0Path);
    if (stripped)
        UrlStrGfx = GFx_MakeGfxUrl(Url);
}
