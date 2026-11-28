#pragma once
#include "GAcquireInterface.h"

// The waitable that GSemaphore::CreateWaitableIncrement returns: it watches the
// semaphore and, when acquired, adds Value to it.
class GSemaphoreWaitableIncrement : public GWaitable, public GAcquireInterface
{
  public:
    GSemaphoreWaitableIncrement(GWaitable *semaphore, int value) throw();
    virtual ~GSemaphoreWaitableIncrement() throw();
    virtual bool TryAcquire();
    virtual bool CanAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
    // new slots 3-5 of the primary vftable 0x00AE08AC (6 slots); GSemaphore's has
    // 3, so they are this class's own and unnamed in the library
    virtual void vf0C();       // slot 3, Stub::NoOp 0x005BDCF0
    virtual void vf10(void *); // slot 4, Stub::NoOp_4 0x00455850
    virtual bool vf14(void *); // slot 5, Stub::ReturnTrue_4 0x00722AE0

    GWaitable *pSemaphore;
    int Value;
};
