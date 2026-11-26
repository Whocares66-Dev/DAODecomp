// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"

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
