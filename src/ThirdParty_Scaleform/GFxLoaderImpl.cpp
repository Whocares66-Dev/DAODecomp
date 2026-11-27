// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxImageResource.h"
GImageInfo* FUN_00913AE0();
void FUN_00913CB0(const GFxLogBase<GFxLog>*, const char*, ...);
#include "GFxLoader.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoadProcess.h"
#include <new>

// GFxLoaderImpl's destructor on the SDK's class (gfx/GFxLoaderImpl.h). The game's destructor body is a separate
// function, 0x009135F0 (it abandons the pending load tasks: it gets the task manager, state 0x16, and walks the load
// process list under the lock). The SDK header has no such member, so it is called as the unnamed function it is
// and is not decompiled yet.

void __fastcall FUN_009135F0(GFxLoaderImpl* loader);

// From src/ThirdParty_Scaleform/0x009135F0_FUN_009135F0.cpp
// FUNCTION: 0x009135F0
void GFxLoaderImpl::CancelLoading()
{
    GPtr<GFxTaskManager> ptm = pSharedState->GetTaskManager();
    if (!ptm)
        return;

    GLock::Locker guard(&LoadProcessesLock);
    GFxLoadProcessNode* pnode = LoadProcesses.GetFirst();
    while (!LoadProcesses.IsNull(pnode))
    {
        LoadProcesses.Remove(pnode);
        ptm->AbandonTask(pnode->pTask);
        delete pnode;
        pnode = LoadProcesses.GetFirst();
    }
}

// FUNCTION: 0x00913810
GFxMovieDefImpl* GFxLoaderImpl::CreateMovieDefImpl(GFxLoadStates* pls,
    GFxMovieDataDef* pmd, UInt loadConstants,
    GFxMovieBindProcess** ppbindProcess, bool checkCreate,
    LoadStackItem* ploadStack)
{
    GUNUSED(checkCreate);
    GFxMovieDefBindStates* pbindStates = pls->GetBindStates();
    GFxResourceLib::BindHandle bh;
    GFxResourceKey key = GFxMovieDefImpl::CreateMovieKey(pmd, pbindStates);
    GFxMovieDefImpl* pm = 0;

    if (pls->GetLib()->BindResourceKey(&bh, key) == GFxResourceLib::RS_NeedsResolve)
    {
        pm = new GFxMovieDefImpl(pmd, pbindStates, pls->pLoaderImpl, loadConstants,
            pls->pLoaderImpl->pSharedState, 0);
        if (ppbindProcess)
        {
            *ppbindProcess = new GFxMovieBindProcess(pls, pm, ploadStack);
            if (!*ppbindProcess)
            {
                if (pm)
                    pm->Release();
                pm = 0;
            }
        }
        if (pm)
        {
            bh.ResolveResource(pm);
        }
        else
        {
            GFxString errorMessage = GFxString("Failed to bind SWF file \"") + pmd->GetFileURL() + "\"\n";
            bh.CancelResolve(errorMessage.ToCStr());
            return 0;
        }
    }
    else
    {
        pm = (GFxMovieDefImpl*)bh.WaitForResolve();
        if (!pm)
        {
            if (pls->GetLog())
                pls->GetLog()->LogError("Error: %s", bh.GetResolveError());
            return 0;
        }
    }

    return pm;
}

// FUNCTION: 0x00913A60
GFxMovieDefImpl* GFxLoaderImpl::CreateMovie_LoadState(GFxLoadStates* states, GFxMovieDataDef* data, UInt flags)
{
    if (data)
        states->SetRelativePathForDataDef(data);

    GPtr<GFxMovieBindProcess> process;
    GFxMovieDefImpl* movie = CreateMovieDefImpl(states, data, flags, &process.GetRawRef(), false, 0);
    if (!movie)
        return 0;
    return BindMovieAndWait(movie, process, states, flags);
}

// FUNCTION: 0x00914340
GFxLoaderImpl::~GFxLoaderImpl()
{
    FUN_009135F0(this);
}

// FUNCTION: 0x009143A0 [thunk]:GFxLoaderImpl::`vector deleting destructor'
// FUNCTION: 0x009143B0 [thunk]:GFxLoaderImpl::`vector deleting destructor'

// FUNCTION: 0x009143C0 GFxLoaderImpl::GetSharedImpl

// FUNCTION: 0x00914E70
GFxImageResource* GFxLoaderImpl::LoadMovieImage(const char* filename, GFxImageLoader* loader, GFxLog* log)
{
    GImageInfoBase* image = loader ? loader->LoadImage(filename) : 0;
    if (!image)
    {
        if (log)
            FUN_00913CB0(log, "Could not load user image \"%s\" - GFxImageLoader failed or not specified\n", filename);
        image = FUN_00913AE0();
    }
    GFxImageResource* result = image ? new GFxImageResource(image, GFxResource::Use_Bitmap) : 0;
    if (image)
        image->Release();
    return result;
}

// FUNCTION: 0x00915070
GFxMovieDef* GFxLoaderImpl::CreateMovie(const char* filename, UInt loadConstants)
{
    GPtr<GFxLoadStates> states = *new GFxLoadStates(this, 0, 0);
    if (loadConstants & GFxLoader::LoadOnThread)
        states->ThreadedLoading = true;
    if (!states->GetLib())
        return 0;
    GFxURLBuilder::LocationInfo location(GFxURLBuilder::File_Regular, filename);
    return CreateMovie_LoadState(states, location, loadConstants, 0);
}

// From src/ThirdParty_Scaleform/0x00915840_FUN_00915840.cpp
// FUNCTION: 0x00915840
GFxLoaderImpl::GFxLoaderImpl(GFxResourceLib* pownerLib)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    if (pownerLib)
        pWeakResourceLib = pownerLib->GetWeakLib();
    pSharedState = *new GFxSharedStateImpl(0);

    if (pSharedState) {
        pSharedState->SetLog(GPtr<GFxLog>(*new GFxLog));
        pSharedState->SetImageCreator(GPtr<GFxImageCreator>(*new GFxImageCreator));
        pSharedState->SetFontPackParams(0);
        pSharedState->SetFontCacheManager(GPtr<GFxFontCacheManager>(*new GFxFontCacheManager(true)));
        pSharedState->SetTextClipboard(GPtr<GFxTextClipboard>(*new GFxTextClipboard));
        pSharedState->SetTextKeyMap(GPtr<GFxTextKeyMap>(*(new GFxTextKeyMap)->InitWindowsKeyMap()));
    }
}
