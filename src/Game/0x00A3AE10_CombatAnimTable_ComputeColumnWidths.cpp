#include "CombatAnimTable.h"

template<> std::vector<int>::size_type std::vector<int>::size() const;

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
