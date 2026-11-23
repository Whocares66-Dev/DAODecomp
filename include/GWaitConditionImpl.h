#pragma once
#include <windows.h>
#include "GTypes.h"
#include "GMemory.h"
#include "GNewOverrideBase.h"

// The Windows side of a wait condition: waiting threads queue an event each; spare events are pooled for reuse.
class GWaitConditionImpl : public GNewOverrideBase
{
    struct EventPoolEntry : public GNewOverrideBase
    {
        HANDLE hEvent;            // +0x0
        EventPoolEntry* pNext;    // +0x4
        EventPoolEntry* pPrev;    // +0x8
    };

    UByte QueueLock[0x14];            // +0x0   guards the queue (0x14 bytes in this build)
    EventPoolEntry* pFreeEventList;   // +0x14  (shown by GetNewEvent)
    EventPoolEntry* pQueueHead;       // +0x18
    EventPoolEntry* pQueueTail;       // +0x1C

    EventPoolEntry* GetNewEvent();    // 0x00418320
};
