#include "GAcquireInterface.h"  // verified class header (tools/adopt.py)

// FUNCTION: 0x00418100
bool GWaitable::Acquire(UInt delay)
{
    GWaitable* object = this;
    return GAcquireInterface::AcquireOneOfMultipleObjects(&object, 1, delay) == 0;
}
