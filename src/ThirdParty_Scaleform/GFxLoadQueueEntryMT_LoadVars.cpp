// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxLoaderImpl.h"

// FUNCTION: 0x00953BF0
GFxLoadQueueEntryMT_LoadVars::GFxLoadQueueEntryMT_LoadVars(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot)
    : GFxLoadQueueEntryMT(pqueueEntry, pmovieRoot)
{
    pLoadStates = *new GFxLoadStates(pMovieRoot->pLevel0Def->pLoaderImpl, pMovieRoot->GetSharedImpl());
    GFxString level0Path;
    pMovieRoot->GetLevel0Path(&level0Path);
    pTask = *new GFxLoadVarsTask(pLoadStates, level0Path, pqueueEntry->URL);
    pMovieRoot->GetTaskManager()->AddTask(pTask);
}

// FUNCTION: 0x00953D20
GFxLoadQueueEntryMT_LoadVars::~GFxLoadQueueEntryMT_LoadVars()
{
}

// FUNCTION: 0x009552E0 GFxLoadQueueEntryMT_LoadVars::`scalar deleting destructor'

// FUNCTION: 0x00956590
bool GFxLoadQueueEntryMT_LoadVars::LoadFinished()
{
    GFxString data;
    SInt fileLen;
    bool succeeded;
    if (!pTask->GetData(&data, &fileLen, &succeeded))
        return false;
    if (!succeeded && pQueueEntry->LoadVarsHolder.GetType() == GASValue::OBJECT)
        pQueueEntry->LoadVarsHolder.DropRefs();
    pMovieRoot->LoadVars(pQueueEntry, pLoadStates, data, fileLen);
    return true;
}
