#include "GSemaphoreWaitableIncrement.h"

void FUN_004176A0(void *);

struct GRefCountStandIn {
  int unk0;
  int refCount;
  bool IsReferenced() const;
};

// From src/ThirdParty_Scaleform/0x004179D0_FUN_004179D0.cpp
// FUNCTION: 0x004179D0
GSemaphoreWaitableIncrement::GSemaphoreWaitableIncrement(GWaitable *p,
                                                         int v) throw()
    : GWaitable(1), pSemaphore(p), Value(v) {
  p->AddWaitHandler((GWaitable::WaitHandler)FUN_004176A0, this);
}

// From src/ThirdParty_Scaleform/0x00417A20_FUN_00417A20.cpp
// FUNCTION: 0x00417A20
GSemaphoreWaitableIncrement::~GSemaphoreWaitableIncrement() throw() {
  pSemaphore->RemoveWaitHandler((GWaitable::WaitHandler)FUN_004176A0, this);
}

// From src/ThirdParty_Scaleform/0x00417250_FUN_00417250.cpp
// FUNCTION: 0x00417250
bool GRefCountStandIn::IsReferenced() const { return refCount ? true : false; }
