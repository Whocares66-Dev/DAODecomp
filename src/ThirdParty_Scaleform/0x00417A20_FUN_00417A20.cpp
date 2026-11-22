#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)
#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

class GWaitable : public GRefCountBaseImpl {
public:
    void* handlers;
    virtual ~GWaitable() throw();
    void RemoveWaitHandler(void (*handler)(void*), void* data);
};
void FUN_004176A0(void*);
class GSemaphoreWaitableIncrement : public GWaitable, public GAcquireInterface {
public:
    GWaitable* unk18;
    virtual ~GSemaphoreWaitableIncrement() throw();
    virtual bool TryAcquire();
    virtual bool CanAcquire();
    virtual bool TryAcquireCommit();
    virtual bool TryAcquireCancel();
};
// Removes the wait handler before destroying the base classes.
// FUNCTION: 0x00417A20
GSemaphoreWaitableIncrement::~GSemaphoreWaitableIncrement() {
    unk18->RemoveWaitHandler(FUN_004176A0, this);
}

