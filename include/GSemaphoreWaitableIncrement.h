#pragma once
#include "gfx/GThreads.h"

// The waitable that GSemaphore::CreateWaitableIncrement returns: it is
// signaled while the semaphore has Count free, and acquiring it obtains Count.
// RTTI vftables 0x00AE08AC (primary, 6 slots) and the GAcquireInterface one at
// +0x14; allocated as 0x20 bytes (0x00417A70).
class GSemaphoreWaitableIncrement : public GWaitable, public GAcquireInterface
{
  public:
    GSemaphoreWaitableIncrement(GSemaphore *psemaphore, SInt count) throw(); // 0x004179D0
    virtual ~GSemaphoreWaitableIncrement() throw();                          // 0x00417A20

    virtual bool IsSignaled() const;                 // 0x00417260
    virtual GAcquireInterface *GetAcquireInterface() // folded into 0x00417280
    {
        return this;
    }

    virtual bool CanAcquire();       // 0x00417210
    virtual bool TryAcquire();       // 0x00417230
    virtual bool TryAcquireCommit(); // 0x00417250
    virtual bool TryAcquireCancel(); // 0x00417A50

    // Primary slots 3-5: reference counting is the semaphore's, so these do
    // nothing (Stub::NoOp 0x005BDCF0, Stub::NoOp_4 0x00455850, Stub::ReturnTrue_4
    // 0x00722AE0).
    virtual void AddRef()
    {
    }
    virtual void Release(UInt flags = 0)
    {
        GUNUSED(flags);
    }
    virtual bool SetRefCountMode(UInt mode)
    {
        GUNUSED(mode);
        return 1;
    }

    GSemaphore *pSemaphore; // +0x18
    SInt Count;             // +0x1C
};
