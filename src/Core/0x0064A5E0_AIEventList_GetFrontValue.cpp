// Candidate for 0x0064A5E0 AIEventList::GetFrontValue. Check: python tools/daocheck.py <this file>

#include "AIEventList.h"

// FUNCTION: 0x0064A5E0
void* AIEventList::GetFrontValue()
{
    int* node = (int *)(data);
    if (*node == 0) {
        return 0;
    }
    return (void*)((int*)*node)[2];
}
