#include "CombatAnimTable.h"

template<> std::vector<int>::size_type std::vector<int>::size() const;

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

// From src/Game/0x00A3AE10_CombatAnimTable_ComputeColumnWidths.cpp
// FUNCTION: 0x00A3AE10
void CombatAnimTable::ComputeColumnWidths(ECBase::ECDynArray<int>* columnIds, ECBase::ECDynArray<unsigned int>* outWidths, int* totalBits, void* gdaTable)
{
    *totalBits = 0;
    for (unsigned int i = 0; i < columnIds->size(); ++i) {
        unsigned int width = (unsigned int)GetColumnBitWidth((*columnIds)[i], gdaTable);
        outWidths->push_back(width);
        *totalBits += width;
    }
}
