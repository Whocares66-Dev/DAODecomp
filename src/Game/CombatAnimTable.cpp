#include <math.h>
#include <stdlib.h>
#include "CombatAnimTable.h"
#include "CombatAnimPicker.h"
#include "C2DASource.h"

template <> std::vector<int>::size_type std::vector<int>::size() const;

namespace Core {
template <class T> void __fastcall ClearMapOfOwnedVectors(T *map);
}

// FUNCTION: 0x00A3A260
int CombatAnimTable::GetColumnBitWidth(unsigned int columnId,
                                       C2DASource *gdaTable) {
  unsigned int bits = 0;
  for (int row = 0; row < gdaTable->vf14(); ++row) {
    int value;
    if (gdaTable->GetIntByRowId(row, columnId, &value))
      bits |= value;
  }
  int signedBits = (int)bits;
  return (int)(log((double)signedBits) / log(2.0)) + 1;
}

// FUNCTION: 0x00A3A2E0
void CombatAnimTable::UnpackKey(unsigned int key, unsigned int *first,
                                unsigned int *second, unsigned int *third) {
  *first = ((int)key >> (thirdBits + secondBits)) & ((1 << firstBits) - 1);
  *second = ((int)key >> thirdBits) & ((1 << secondBits) - 1);
  *third = key & ((1 << thirdBits) - 1);
}

// FUNCTION: 0x00A3A340
unsigned int CombatAnimTable::PackKey(unsigned int first, unsigned int second,
                                      unsigned int third) {
  return first << (secondBits + thirdBits) | second << thirdBits | third;
}

// FUNCTION: 0x00A3A3B0
unsigned int
CombatAnimTable::PackBitList(ECBase::ECDynArray<unsigned int> *values,
                             ECBase::ECDynArray<unsigned int> *widths,
                             int totalBits) {
  unsigned int result = 0;
  int bits = totalBits;
  for (unsigned int i = 0; i < values->size(); ++i) {
    bits -= (*widths)[i];
    result |= (*values)[i] << bits;
  }
  return result;
}

// FUNCTION: 0x00A3A440
unsigned int CombatAnimTable::PackKeyFromLists(void *firstValues,
                                               void *secondValues,
                                               void *thirdValues) {
  typedef ECBase::ECDynArray<unsigned int> List;
  unsigned int first =
      PackBitList(static_cast<List *>(firstValues), &firstWidths, firstBits);
  unsigned int second =
      PackBitList(static_cast<List *>(secondValues), &secondWidths, secondBits);
  unsigned int third =
      PackBitList(static_cast<List *>(thirdValues), &thirdWidths, thirdBits);
  return PackKey(first, second, third);
}

// FUNCTION: 0x00A3A4A0
unsigned int CombatAnimTable::PickRandomRow(unsigned int key) {
  ECBase::ECDynArray<unsigned int> *list = rowsByKey.FindValue(key);
  int count;
  if (list == 0 || list->RawFirst() == 0 ||
      (unsigned int)(count = ((int)list->RawLast() - (int)list->RawFirst()) >>
                             2) < 1)
    return 0;
  unsigned int index = 0;
  if ((unsigned int)count > 1)
    index = (unsigned int)rand() % (unsigned int)count;
  return (*list)[index];
}

// FUNCTION: 0x00A3A510
unsigned int CombatAnimTable::PickRandomAnimation(void *firstValues,
                                                  void *secondValues,
                                                  void *thirdValues) {
  return PickRandomRow(
      PackKeyFromLists(firstValues, secondValues, thirdValues));
}

// FUNCTION: 0x00A3AD20
void CombatAnimTable::SplitKey(unsigned int key,
                               ECBase::ECDynArray<unsigned int> *widths,
                               int totalBits,
                               ECBase::ECDynArray<unsigned int> *outValues) {
  int bits = totalBits;
  for (unsigned int i = 0; i < widths->size(); ++i) {
    bits -= (*widths)[i];
    unsigned int w = (*widths)[i];
    int value = ((int)key >> bits) & ((1 << w) - 1);
    outValues->push_back(reinterpret_cast<const unsigned int &>(value));
  }
}

// FUNCTION: 0x00A3AE10
void CombatAnimTable::ComputeColumnWidths(
    ECBase::ECDynArray<int> *columnIds,
    ECBase::ECDynArray<unsigned int> *outWidths, int *totalBits,
    C2DASource *gdaTable) {
  *totalBits = 0;
  for (unsigned int i = 0; i < columnIds->size(); ++i) {
    unsigned int width =
        (unsigned int)GetColumnBitWidth((*columnIds)[i], gdaTable);
    outWidths->push_back(width);
    *totalBits += width;
  }
}

// FUNCTION: 0x00A3AEF0
bool CombatAnimTable::ReadRowColumns(
    unsigned int row, ECBase::ECDynArray<int> *columnIds,
    ECBase::ECDynArray<unsigned int> *outValues, C2DASource *gdaTable) {
  bool ok = true;
  for (unsigned int i = 0; i < columnIds->size(); ++i) {
    unsigned int value = 0;
    ok &= gdaTable->GetIntByRowId(row, (*columnIds)[i], (int *)&value);
    outValues->push_back(value);
  }
  return ok;
}

// FUNCTION: 0x00A3AFE0
unsigned int CombatAnimTable::PickNonRepeating(unsigned int key,
                                               unsigned int attackerId) {
  ECBase::ECDynArray<unsigned int> *list = rowsByKey.FindValue(key);
  if (list == 0 || list->Count() < 1)
    return 0;
  Map<unsigned int, std::pair<unsigned int, unsigned int> > *picks =
      &static_cast<CombatAnimPicker *>(this)->lastPickByAttacker;
  std::pair<unsigned int, unsigned int> prev = picks->GetOrDefault(attackerId);
  unsigned int prevIndex = prev.first;
  unsigned int prevKey = prev.second;
  unsigned int index = 0;
  unsigned int count = list->Count();
  if (count > 1) {
    if (prevKey == key) {
      unsigned int step = 1;
      if (count > 2)
        step = rand() % (count - 2) + 1;
      index = (prevIndex + step) % count;
    } else {
      index = rand() % count;
      prevKey = key;
    }
    std::pair<unsigned int, unsigned int> &p = picks->entries[attackerId];
    p.first = index;
    p.second = prevKey;
  }
  return (*list)[index];
}

// FUNCTION: 0x00A3B0D0
unsigned int CombatAnimTable::PickAnimation(void *firstValues,
                                            void *secondValues,
                                            void *thirdValues,
                                            unsigned int attackerId) {
  return PickNonRepeating(
      PackKeyFromLists(firstValues, secondValues, thirdValues), attackerId);
}

// FUNCTION: 0x00A3B100
CombatAnimTable::CombatAnimTable() {}

// FUNCTION: 0x00A3B1A0
CombatAnimTable::~CombatAnimTable() {
  Core::ClearMapOfOwnedVectors(&rowsByKey);
}
