#include "GSemaphoreWaitableIncrement.h"

void FUN_004176A0(void*);
// Removes the wait handler before destroying the base classes.
// FUNCTION: 0x00417A20
GSemaphoreWaitableIncrement::~GSemaphoreWaitableIncrement() throw() {
    pSemaphore->RemoveWaitHandler((GWaitable::WaitHandler)FUN_004176A0, this);
}
