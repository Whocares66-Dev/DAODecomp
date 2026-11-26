#include "gfx/GThreads.h"

// FUNCTION: 0x004172C0
GAcquireInterface* GWaitable::GetAcquireInterface()
{
    return GDefaultAcquireInterface::GetDefaultAcquireInterface();
}
