#include "CombatAnimTable.h"

// From src/Game/0x00A3A2E0_CombatAnimTable_UnpackKey.cpp
// FUNCTION: 0x00A3A2E0
void CombatAnimTable::UnpackKey(unsigned int key, unsigned int* first, unsigned int* second, unsigned int* third)
{
    *first = ((int)key >> (thirdBits + secondBits)) & ((1 << firstBits) - 1);
    *second = ((int)key >> thirdBits) & ((1 << secondBits) - 1);
    *third = key & ((1 << thirdBits) - 1);
}

// From src/Game/0x00A3A340_CombatAnimTable_PackKey.cpp
// FUNCTION: 0x00A3A340
unsigned int CombatAnimTable::PackKey(unsigned int first, unsigned int second, unsigned int third)
{
    return first << (secondBits + thirdBits) | second << thirdBits | third;
}
