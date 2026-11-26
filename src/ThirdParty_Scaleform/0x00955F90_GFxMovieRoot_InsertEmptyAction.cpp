// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"

// FUNCTION: 0x00955F90
GFxMovieRoot::ActionEntry* GFxMovieRoot::ActionQueueType::InsertEntry(Priority prio)
{
    ActionEntry* pentry = pFreeEntry;
    if (pentry)
    {
        pFreeEntry = pentry->pNextEntry;
        pentry->pNextEntry = 0;
        --FreeEntriesCount;
    }
    else
    {
        pentry = new ActionEntry;
        if (!pentry)
            return 0;
    }

    ActionQueueEntry& queue = Entries[prio];
    if (queue.pInsertEntry == 0)
    {
        pentry->pNextEntry = queue.pActionRoot;
        queue.pActionRoot = pentry;
    }
    else
    {
        pentry->pNextEntry = queue.pInsertEntry->pNextEntry;
        queue.pInsertEntry->pNextEntry = pentry;
    }
    queue.pInsertEntry = pentry;
    if (pentry->pNextEntry == 0)
        queue.pLastEntry = pentry;
    pentry->SessionId = CurrentSessionId;
    ++ModId;
    return pentry;
}
