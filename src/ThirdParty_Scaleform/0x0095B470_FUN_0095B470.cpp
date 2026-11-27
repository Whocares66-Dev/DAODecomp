// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxIMEManager.h"
#include "GFxFontManagerStates.h"

struct GFxMovieRootUnk9EC : public GNewOverrideBase
{
    void FUN_00955BD0();
    ~GFxMovieRootUnk9EC() { FUN_00955BD0(); }
};

// FUNCTION: 0x0095B470
GFxMovieRoot::~GFxMovieRoot()
{
    GPtr<GFxIMEManager> pimeManager = GetIMEManager();
    if (pimeManager && pimeManager->IsMovieActive(this))
        pimeManager->ClearActiveMovie();

    delete pIMECandidateListStyle;

    pFontManagerStates = 0;

    if (pLevel0Movie)
    {
        pGlobalContext->GetStringManager()->SetLeakReportLog(
            pLevel0Movie->GetLog(),
            pLevel0Def->GetFileURL());
    }

    ShutdownTimers();

    for (UPInt i = MovieLevels.size(); i > 0; --i)
        MovieLevels[i - 1].pSprite->ClearDisplayList();

    for (UPInt i = MovieLevels.size(); i > 0; --i)
        MovieLevels[i - 1].pSprite->ForceShutdown();

    MovieLevels.clear();

    ClearStickyVariables();

    delete pRetValHolder;

    while (pLoadQueueHead)
    {
        GFxLoadQueueEntry* pentry = pLoadQueueHead;
        pLoadQueueHead = pentry->pNext;
        delete pentry;
    }

    while (pLoadQueueMTHead)
    {
        GFxLoadQueueEntryMT* pentry = pLoadQueueMTHead;
        pLoadQueueMTHead = pentry->pNext;
        delete pentry;
    }

    *(GFxMovieRoot**)((UByte*)pGlobalContext.GetPtr() + 0x27C) = 0;

    delete (GFxMovieRootUnk9EC*)unk9EC;
}
