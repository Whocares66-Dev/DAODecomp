// Candidate for 0x00A3A2E0 CombatAnimTable::UnpackKey.

#include "CombatAnimTable.h"

// FUNCTION: 0x00A3A2E0
void CombatAnimTable::UnpackKey(unsigned int key, unsigned int* first, unsigned int* second, unsigned int* third)
{
    *first = ((int)key >> (thirdBits + secondBits)) & ((1 << firstBits) - 1);
    *second = ((int)key >> thirdBits) & ((1 << secondBits) - 1);
    *third = key & ((1 << thirdBits) - 1);
}
