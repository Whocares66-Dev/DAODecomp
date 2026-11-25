#include "PooledList.h"  // verified class header (tools/adopt.py)
#include "AIEventList.h"

// FUNCTION: 0x00A3BB90
void* AIEventList::StepForward(void** a0)
{
    // Preserve the original wrapper's list load before the static tail call.
    __asm mov ecx, [ecx]
    return PooledList::StepForward(a0);
}
