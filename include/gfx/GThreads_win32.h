#ifndef INC_GTHREADS_WIN32_H
#define INC_GTHREADS_WIN32_H

// The Win32 implementations behind GMutex::pImpl and GWaitCondition::pImpl
// (src/ThirdParty_Scaleform/GThreads_win32_unit.cpp).

#include "GMutex_AreadyLockedAcquireInterface.h"
#include "GThreads.h"

#ifndef GFC_NO_THREADSUPPORT

// A kernel mutex (recursive) or semaphore (not), allocated by GMutex::GMutex
// (0x00418220).
class GMutexImpl : public GNewOverrideBase
{

    HANDLE hMutexOrSemaphore;
    bool Recursive;
    volatile UInt LockCount;

    GMutex_AreadyLockedAcquireInterface AreadyLockedAcquire;

    friend class GWaitConditionImpl;

  public:
    GMutexImpl(GMutex *pmutex, bool recursive = 1);
    ~GMutexImpl();

    void Lock();
    bool TryLock();
    void Unlock(GMutex *pmutex);

    bool IsLockedByAnotherThread(GMutex *pmutex);
    bool IsSignaled() const;
    GAcquireInterface *GetAcquireInterface(GMutex *pmutex);
};

// A queue of pooled kernel events, one per waiting thread; allocated 0x20 bytes
// by GWaitCondition::GWaitCondition (0x004185B0).
class GWaitConditionImpl : public GNewOverrideBase
{

    struct EventPoolEntry : public GNewOverrideBase
    {
        HANDLE hEvent;
        EventPoolEntry *pNext;
        EventPoolEntry *pPrev;
    };

    GLock WaitQueueLoc;

    EventPoolEntry *pFreeEventList;

    EventPoolEntry *pQueueHead;
    EventPoolEntry *pQueueTail;

    EventPoolEntry *GetNewEvent();
    void ReleaseEvent(EventPoolEntry *pevent);

    void QueuePush(EventPoolEntry *pentry);
    EventPoolEntry *QueuePop();
    void QueueFindAndRemove(EventPoolEntry *pentry);

  public:
    GWaitConditionImpl();
    ~GWaitConditionImpl();

    bool Wait(GMutex *pmutex, UInt delay = GFC_WAIT_INFINITE);

    void Notify();

    void NotifyAll();
};

#endif

#endif
