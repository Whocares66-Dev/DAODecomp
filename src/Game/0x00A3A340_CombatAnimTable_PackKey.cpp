// Candidate for 0x00A3A340 CombatAnimTable::PackKey.

#include "CombatAnimTable.h"

// FUNCTION: 0x00A3A340
unsigned int CombatAnimTable::PackKey(unsigned int first, unsigned int second, unsigned int third)
{
    return first << (secondBits + thirdBits) | second << thirdBits | third;
}
