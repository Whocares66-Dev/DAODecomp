#pragma once
// CombatAnimTable: combat animations keyed by three packed column values
// (structs.csv: sizeof 0x50).
#include "ECBase/ECDynArray.h"
#include "Map.h"

class C2DASource;

class CombatAnimTable
{
  public:
    CombatAnimTable();  // 0x00A3B100
    ~CombatAnimTable(); // 0x00A3B1A0
    // members: callers keep this in ecx for it (0x00A3AE63), though its body
    // never reads it
    void Load(unsigned int tableId, ECBase::ECDynArray<int> *firstColumns, ECBase::ECDynArray<int> *secondColumns,
              ECBase::ECDynArray<int> *thirdColumns); // 0x00A3B240
    int GetColumnBitWidth(unsigned int columnId,
                          C2DASource *gdaTable); // 0x00A3A260
    void ComputeColumnWidths(ECBase::ECDynArray<int> *columnIds, ECBase::ECDynArray<int> *outWidths, int *totalBits,
                             C2DASource *gdaTable); // 0x00A3AE10
    bool ReadRowColumns(unsigned int row, ECBase::ECDynArray<int> *columnIds, ECBase::ECDynArray<int> *outValues,
                        C2DASource *gdaTable); // 0x00A3AEF0
    unsigned int PackBitList(ECBase::ECDynArray<int> *values, ECBase::ECDynArray<int> *widths,
                             int totalBits); // 0x00A3A3B0
    void SplitKey(unsigned int key, ECBase::ECDynArray<int> *widths, int totalBits,
                  ECBase::ECDynArray<int> *outValues); // 0x00A3AD20
    unsigned int PackKey(unsigned int first, unsigned int second,
                         unsigned int third); // 0x00A3A340
    void UnpackKey(unsigned int key, unsigned int *first, unsigned int *second,
                   unsigned int *third); // 0x00A3A2E0
    unsigned int PackKeyFromLists(ECBase::ECDynArray<int> *firstValues, ECBase::ECDynArray<int> *secondValues,
                                  ECBase::ECDynArray<int> *thirdValues); // 0x00A3A440
    unsigned int PickRandomRow(int key);              // 0x00A3A4A0
    unsigned int PickRandomAnimation(ECBase::ECDynArray<int> *firstValues, ECBase::ECDynArray<int> *secondValues,
                                     ECBase::ECDynArray<int> *thirdValues); // 0x00A3A510
    // avoids the attacker's last row: reads CombatAnimPicker::lastPickByAttacker
    // (+0x50)
    unsigned int PickNonRepeating(int key,
                                  unsigned int attackerId); // 0x00A3AFE0
    unsigned int PickAnimation(ECBase::ECDynArray<int> *firstValues, ECBase::ECDynArray<int> *secondValues, ECBase::ECDynArray<int> *thirdValues,
                               unsigned int attackerId); // 0x00A3B0D0

    Map<int, ECBase::ECDynArray<int> *> rowsByKey; // +0x00
    ECBase::ECDynArray<int> firstWidths;           // +0x14
    ECBase::ECDynArray<int> thirdWidths;           // +0x24
    ECBase::ECDynArray<int> secondWidths;          // +0x34
    int thirdBits;                                 // +0x44
    int firstBits;                                 // +0x48
    int secondBits;                                // +0x4C
};

typedef char CombatAnimTable_size_0x50[sizeof(CombatAnimTable) == 0x50 ? 1 : -1];
