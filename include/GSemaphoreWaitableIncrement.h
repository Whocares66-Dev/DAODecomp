#pragma once
#include "GAcquireInterface.h"

// The waitable that GSemaphore::CreateWaitableIncrement returns: it watches the semaphore and, when acquired,
// adds Value to it.
class GSemaphoreWaitableIncrement : public GWaitable, public GAcquireInterface {
public:
    GSemaphoreWaitableIncrement(GWaitable* semaphore, int value) throw();
    virtual ~GSemaphoreWaitableIncrement() throw();
    virtual bool TryAcquire();
    virtual bool CanAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();

    GWaitable* pSemaphore;
    int Value;
};
