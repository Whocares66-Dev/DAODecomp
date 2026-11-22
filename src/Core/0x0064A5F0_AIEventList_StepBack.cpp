#include "PooledList.h"  // verified class header (tools/adopt.py)

class AIEventList {
public:
    PooledList* p;
    void* StepBack(void** a0);
};
// FUNCTION: 0x0064A5F0
void* AIEventList::StepBack(void** a0)
{
    // Retain the original list-pointer load before the static iterator helper.
    __asm mov ecx, [ecx]
    return PooledList::StepBack(a0);
}
