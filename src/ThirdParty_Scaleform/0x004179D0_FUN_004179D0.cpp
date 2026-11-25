#include "GSemaphoreWaitableIncrement.h"

void FUN_004176A0(void*);
// Registers a wait handler on the supplied waitable with this increment as context.
// FUNCTION: 0x004179D0
GSemaphoreWaitableIncrement::GSemaphoreWaitableIncrement(GWaitable* p, int v) throw() : GWaitable(1), pSemaphore(p), Value(v) {
    p->AddWaitHandler((GWaitable::WaitHandler)FUN_004176A0, this);
}
