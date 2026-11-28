#include <vector>
#include <algorithm>
#include "SmartData/Attribute.h"

typedef SmartData::Attribute<short> AbilityHeader;

// Out of line in the exe (called by the std::find/std::remove instantiations).
namespace SmartData
{
bool operator==(const Attribute<short> &a, const Attribute<short> &b);
}

class MinimizedAbilityHeaderList : public std::vector<AbilityHeader>
{
  public:
    int IndexOf(AbilityHeader *entry);
    void Remove(const AbilityHeader &value);
};

// From src/Game/0x006AE450_MinimizedAbilityHeaderList_IndexOf.cpp
// FUNCTION: 0x006AE450
int MinimizedAbilityHeaderList::IndexOf(AbilityHeader *entry)
{
    std::vector<AbilityHeader>::iterator it = std::find(begin(), end(), *entry);
    if (it == end())
        return -1;
    return it - begin();
}

// From src/Game/0x006AFF00_MinimizedAbilityHeaderList_Remove.cpp
// FUNCTION: 0x006AFF00
void MinimizedAbilityHeaderList::Remove(const AbilityHeader &value)
{
    erase(std::remove(begin(), end(), value), end());
}
