// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxLoaderImpl.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094DED0
static GFxString GFx_MakeGfxUrl(const GFxString &url)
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
GFxMoviePreloadTask::GFxMoviePreloadTask(GFxMovieRoot *pmovieRoot, const GFxString &url, bool stripped, bool quietOpen)
    : GFxTask(GFxTask::Id_MovieDataLoad), Url(url), Done(0)
{
    pLoadStates = *new GFxLoadStates(pmovieRoot->pLevel0Def->pLoaderImpl, pmovieRoot->GetSharedImpl());
    LoadFlags =
        (pmovieRoot->pLevel0Def->GetLoadFlags() & ~(GFxLoader::LoadWaitCompletion | GFxLoader::LoadWaitFrame1)) |
        GFxLoader::LoadImageFiles;
    if (quietOpen)
        LoadFlags |= GFxLoader::LoadQuietOpen;
    pmovieRoot->GetLevel0Path(&Level0Path);
    if (stripped)
        UrlStrGfx = GFx_MakeGfxUrl(Url);
}

// FUNCTION: 0x0094F640 GFxMoviePreloadTask::~GFxMoviePreloadTask
// FUNCTION: 0x0094F6C0 GFxMoviePreloadTask::`scalar deleting destructor'

// FUNCTION: 0x0094F6E0
bool GFxMoviePreloadTask::IsDone() const
{
    UInt32 done = Done;
    _ReadWriteBarrier();
    return done == 1;
}

// FUNCTION: 0x009521F0
void GFxMoviePreloadTask::Execute()
{
    if (UrlStrGfx.GetLength() > 0)
    {
        GFxURLBuilder::LocationInfo location(GFxURLBuilder::File_LoadMovie, UrlStrGfx, Level0Path);
        pDefImpl = *GFxLoaderImpl::CreateMovie_LoadState(pLoadStates, location, LoadFlags, 0);
    }
    if (!pDefImpl)
    {
        GFxURLBuilder::LocationInfo location(GFxURLBuilder::File_LoadMovie, Url, Level0Path);
        pDefImpl = *GFxLoaderImpl::CreateMovie_LoadState(pLoadStates, location, LoadFlags, 0);
    }
    GAtomicOps<UInt32>::Exchange_Sync(&Done, 1);
}

// Shared ICF stub (0x004ECF70).
GFxMovieDefImpl *GFxMoviePreloadTask::GetMoiveDefImpl()
{
    return pDefImpl;
}
