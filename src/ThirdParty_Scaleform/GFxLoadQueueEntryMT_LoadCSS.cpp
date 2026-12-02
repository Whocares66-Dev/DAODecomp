// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GASStyleSheetProto.h"
#include "GFxLoadCSSTask.h"

// FUNCTION: 0x0094FA50
bool GFxLoadQueueEntryMT_LoadCSS::LoadFinished()
{
    if (!pQueueEntry->Canceled)
    {
        if (!static_cast<GFxLoadCSSTask *>(pTask.GetPtr())->IsDone())
            return false;
        GASEnvironment *penv = pMovieRoot->pLevel0Movie->GetASEnvironment();
        static_cast<GFxASCSSFileLoader *>(pQueueEntry->CSSHolder.Loader.GetPtr())
            ->Init(penv, pQueueEntry->CSSHolder.ASObj.ToObject(penv));
    }
    return true;
}

// FUNCTION: 0x00953EF0
GFxLoadQueueEntryMT_LoadCSS::GFxLoadQueueEntryMT_LoadCSS(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot)
    : GFxLoadQueueEntryMT(pqueueEntry, pmovieRoot)
{
    pLoadStates = *new GFxLoadStates(pMovieRoot->pLevel0Def->pLoaderImpl, pMovieRoot->GetSharedImpl());
    GFxString level0Path;
    pMovieRoot->GetLevel0Path(&level0Path);
    pTask = *new GFxLoadCSSTask(pLoadStates, level0Path, pqueueEntry->URL, pqueueEntry->CSSHolder);
    pMovieRoot->GetTaskManager()->AddTask(static_cast<GFxLoadCSSTask *>(pTask.GetPtr()));
}

// FUNCTION: 0x00954040
GFxLoadQueueEntryMT_LoadCSS::~GFxLoadQueueEntryMT_LoadCSS()
{
}

// FUNCTION: 0x00955320 GFxLoadQueueEntryMT_LoadCSS::`scalar deleting destructor'
