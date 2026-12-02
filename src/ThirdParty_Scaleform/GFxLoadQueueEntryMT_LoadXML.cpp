// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxLoaderImpl.h"
#include "GFxLoadXMLTask.h"

// FUNCTION: 0x0094F8B0
bool GFxLoadQueueEntryMT_LoadXML::LoadFinished()
{
    if (!pQueueEntry->Canceled)
    {
        if (!static_cast<GFxLoadXMLTask *>(pTask.GetPtr())->IsDone())
            return false;
        GASEnvironment *penv = pMovieRoot->pLevel0Movie->GetASEnvironment();
        static_cast<GFxXMLFileLoader *>(pQueueEntry->XMLHolder.Loader.GetPtr())
            ->InitASXml(penv, pQueueEntry->XMLHolder.ASObj.ToObject(penv));
    }
    return true;
}

// FUNCTION: 0x00953D60
GFxLoadQueueEntryMT_LoadXML::GFxLoadQueueEntryMT_LoadXML(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot)
    : GFxLoadQueueEntryMT(pqueueEntry, pmovieRoot)
{
    pLoadStates = *new GFxLoadStates(pMovieRoot->pLevel0Def->pLoaderImpl, pMovieRoot->GetSharedImpl());
    GFxString level0Path;
    pMovieRoot->GetLevel0Path(&level0Path);
    pTask = *new GFxLoadXMLTask(pLoadStates, level0Path, pqueueEntry->URL, pqueueEntry->XMLHolder);
    pMovieRoot->GetTaskManager()->AddTask(static_cast<GFxLoadXMLTask *>(pTask.GetPtr()));
}

// FUNCTION: 0x00953EB0
GFxLoadQueueEntryMT_LoadXML::~GFxLoadQueueEntryMT_LoadXML()
{
}

// FUNCTION: 0x00955300 GFxLoadQueueEntryMT_LoadXML::`scalar deleting destructor'
