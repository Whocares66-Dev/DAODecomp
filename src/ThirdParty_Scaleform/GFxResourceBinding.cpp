// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResourceHandle.h"

// FUNCTION: 0x0091D7C0
GFxResourceBinding::GFxResourceBinding() : ResourceLock(0)
{
    pResources = 0;
    ResourceCount = 0;
    Frozen = false;
    pOwnerDefRes = 0;
}

// FUNCTION: 0x0091DA20
GFxResourceBinding::~GFxResourceBinding()
{
    Destroy();
}
