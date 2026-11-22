#include "PooledList.h"  // verified class header (tools/adopt.py)
class AIEventList {
public:
    PooledList* p;
    void* StepForward(void** a0);
};
// FUNCTION: 0x00A3BB90
void* AIEventList::StepForward(void** a0)
{
    // Preserve the original wrapper's list load before the static tail call.
    __asm mov ecx, [ecx]
    return PooledList::StepForward(a0);
}
