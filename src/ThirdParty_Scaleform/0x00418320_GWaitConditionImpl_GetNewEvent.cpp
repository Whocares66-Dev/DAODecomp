#include "GWaitConditionImpl.h"

// An event for a waiting thread: a pooled one when there is one, otherwise a new manual-reset event, not signaled.
// FUNCTION: 0x00418320
GWaitConditionImpl::EventPoolEntry* GWaitConditionImpl::GetNewEvent()
{
    EventPoolEntry* entry = pFreeEventList;
    if (entry)
    {
        pFreeEventList = entry->pNext;
        return entry;
    }
    entry = (EventPoolEntry*)GMemory::Alloc(sizeof(EventPoolEntry));
    entry->pNext = 0;
    entry->pPrev = 0;
    entry->hEvent = ::CreateEventA(0, TRUE, FALSE, 0);
    return entry;
}
