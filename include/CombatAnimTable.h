#pragma once
// CombatAnimTable: combat animations keyed by three packed column values (structs.csv: sizeof 0x50).
#include "ECBase/ECDynArray.h"

class CombatAnimTable {
public:
    CombatAnimTable();
    ~CombatAnimTable();
    // members: callers keep this in ecx for it (0x00A3AE63), though its body never reads it
    void Load(unsigned int tableId, void* firstColumns, void* secondColumns, void* thirdColumns);
    int GetColumnBitWidth(unsigned int columnId, void* gdaTable);
    void ComputeColumnWidths(ECBase::ECDynArray<int>* columnIds, ECBase::ECDynArray<unsigned int>* outWidths,
                             int* totalBits, void* gdaTable);
    unsigned int PackKey(unsigned int first, unsigned int second, unsigned int third);
    void UnpackKey(unsigned int key, unsigned int* first, unsigned int* second, unsigned int* third);

    char rowsByKey[0x14];                            // +0x00 map of key -> rows (type not yet proven)
    ECBase::ECDynArray<unsigned int> firstWidths;   // +0x14
    ECBase::ECDynArray<unsigned int> thirdWidths;   // +0x24
    ECBase::ECDynArray<unsigned int> secondWidths;  // +0x34
    int thirdBits;   // +0x44
    int firstBits;   // +0x48
    int secondBits;  // +0x4C
};

typedef char CombatAnimTable_size_0x50[sizeof(CombatAnimTable) == 0x50 ? 1 : -1];
