#pragma once
// The combat animation table plus the last pick per attacker (0x50 + 0x18
// bytes): an engine Map keyed by the attacker's id, its default a zero pair.
// From the exe: the constructor 0x007AAA50 zeroes the default pair and assigns
// it after the tree's _Buynode (Map(const V&)); the destructor 0x007AAAD0 is
// the map's (erase(begin, end), out of line at 0x007A7EC0, then the head
// freed), then ~CombatAnimTable.
#include <utility>
#include "Map.h"
#include "CombatAnimTable.h"

class CombatAnimPicker : public CombatAnimTable
{
  public:
    CombatAnimPicker();
    ~CombatAnimPicker();
    unsigned int PickNonRepeating(int key,
                                  unsigned int attackerId); // 0x00A3AFE0
    unsigned int PickAnimation(ECBase::ECDynArray<int> *firstValues, ECBase::ECDynArray<int> *secondValues,
                               ECBase::ECDynArray<int> *thirdValues,
                               unsigned int attackerId); // 0x00A3B0D0

    Map<unsigned int, std::pair<unsigned int, unsigned int> > lastPickByAttacker; // +0x50
};
