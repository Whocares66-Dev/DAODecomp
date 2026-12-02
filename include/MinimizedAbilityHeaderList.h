#pragma once
// The list of minimized ability headers: a std::vector of short attributes
// (IndexOf 0x006AE450 searches with std::find, Remove 0x006AFF00 erases with
// std::remove). The shared == lives out of line in the exe.
#include <vector>
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<short> AbilityHeader;

namespace SmartData
{
bool operator==(const Attribute<short> &a, const Attribute<short> &b);
}

class MinimizedAbilityHeaderList : public std::vector<AbilityHeader>
{
  public:
    int IndexOf(AbilityHeader *entry);       // 0x006AE450
    void Remove(const AbilityHeader &value); // 0x006AFF00
};
