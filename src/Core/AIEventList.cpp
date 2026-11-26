#include "AIEventList.h"
#include "PooledList.h"  // verified class header (tools/adopt.py)

// From src/Core/0x0064A5E0_AIEventList_GetFrontValue.cpp
// FUNCTION: 0x0064A5E0
void* AIEventList::GetFrontValue()
{
    int* node = (int *)(data);
    if (*node == 0) {
        return 0;
    }
    return (void*)((int*)*node)[2];
}

// From src/Core/0x0064A5F0_AIEventList_StepBack.cpp
// FUNCTION: 0x0064A5F0
void* AIEventList::StepBack(void** a0)
{
    // Retain the original list-pointer load before the static iterator helper.
    __asm mov ecx, [ecx]
    return PooledList::StepBack(a0);
}

// From src/Core/0x00A3BB90_AIEventList_StepForward.cpp
// FUNCTION: 0x00A3BB90
void* AIEventList::StepForward(void** a0)
{
    // Preserve the original wrapper's list load before the static tail call.
    __asm mov ecx, [ecx]
    return PooledList::StepForward(a0);
}
