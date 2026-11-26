// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"

// From src/ThirdParty_Scaleform/0x00954080_GFxMovieRoot_AddLoadQueueEntryMT.cpp
// FUNCTION: 0x00954080
void GFxMovieRoot::AddLoadQueueEntryMT(GFxLoadQueueEntry* pqueueEntry)
{
    GFxLoadQueueEntryMT* pentryMT = NULL;
    if (pqueueEntry->Type & GFxLoadQueueEntry::LTF_VarsFlag)
    {
        pentryMT = new GFxLoadQueueEntryMT_LoadVars(pqueueEntry, this);
    }
    else if (pqueueEntry->Type & GFxLoadQueueEntry::LTF_XMLFlag)
    {
        if (pqueueEntry->URL.GetLength())
        {
            pentryMT = new GFxLoadQueueEntryMT_LoadXML(pqueueEntry, this);
            if (pentryMT && pentryMT->pQueueEntry->XMLHolder.ToObject())
            {
                GASObject* pxmlObj = pentryMT->pQueueEntry->XMLHolder.ToObject();
                GFxLoadQueueEntryMT* pcur = pLoadQueueMTHead;
                while (pcur)
                {
                    pcur->pQueueEntry->CancelByXML(pxmlObj);
                    pcur = pcur->pNext;
                }
            }
        }
    }
    else if (pqueueEntry->Type & GFxLoadQueueEntry::LTF_CSSFlag)
    {
        if (pqueueEntry->URL.GetLength())
        {
            pentryMT = new GFxLoadQueueEntryMT_LoadCSS(pqueueEntry, this);
            if (pentryMT && pentryMT->pQueueEntry->CSSHolder.ToObject())
            {
                GASObject* pcssObj = pentryMT->pQueueEntry->CSSHolder.ToObject();
                GFxLoadQueueEntryMT* pcur = pLoadQueueMTHead;
                while (pcur)
                {
                    pcur->pQueueEntry->CancelByCSS(pcssObj);
                    pcur = pcur->pNext;
                }
            }
        }
    }
    else
    {
        pentryMT = new GFxLoadQueueEntryMT_LoadMovie(pqueueEntry, this);
        if (pentryMT)
        {
            GFxLoadQueueEntryMT* pcur = pLoadQueueMTHead;
            while (pcur)
            {
                if (pentryMT->pQueueEntry->pCharacter)
                    pcur->pQueueEntry->CancelByNamePath(pentryMT->pQueueEntry->pCharacter->GetNamePath());
                else
                    pcur->pQueueEntry->CancelByLevel(pentryMT->pQueueEntry->Level);
                pcur = pcur->pNext;
            }
        }
    }

    if (!pentryMT)
    {
        delete pqueueEntry;
        return;
    }

    if (pLoadQueueMTHead == NULL)
    {
        pLoadQueueMTHead = pentryMT;
    }
    else
    {
        GFxLoadQueueEntryMT* pcur = pLoadQueueMTHead;
        while (pcur->pNext != NULL)
            pcur = pcur->pNext;
        pcur->pNext = pentryMT;
        pentryMT->pPrev = pcur;
    }
}

// From src/ThirdParty_Scaleform/0x009558B0_GFxMovieRoot_CreateEmptySprite.cpp
// FUNCTION: 0x009558B0
GFxSprite* GFxMovieRoot::CreateEmptySprite(GFxLoadStates* pls, SInt level)
{
    GFxResourceKey key = GFxMovieDataDef::CreateMovieFileKey("", 0, 0, 0, 0);
    GPtr<GFxMovieDataDef> pdataDef = *new GFxMovieDataDef(key, GFxMovieDataDef::MT_Empty, "");
    GPtr<GFxMovieDefImpl> pdefImpl;
    if (pdataDef)
    {
        pdataDef->InitEmptyMovieDef();
        pls->SetRelativePathForDataDef(pdataDef);
        pdefImpl = *new GFxMovieDefImpl(
            pdataDef, pls->GetBindStates(), pls->pLoaderImpl, 0, pSharedState->GetDelegate(), true);
    }
    if (!pdefImpl)
        return 0;
    GFxSprite* psprite = new GFxSprite(pdataDef, pdefImpl, this, 0, GFxResourceId(0x40000), true);
    psprite->SetLevel(level);
    SetLevelMovie(level, psprite);
    return psprite;
}

// From src/ThirdParty_Scaleform/0x00955F90_GFxMovieRoot_InsertEmptyAction.cpp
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
