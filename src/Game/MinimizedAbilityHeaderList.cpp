#include <algorithm>
#include "MinimizedAbilityHeaderList.h"

namespace SmartData
{
template <> inline __declspec(noinline) bool operator== <short>(const Attribute<short> &a, const Attribute<short> &b)
{
    return a.Get() == b.Get();
}

__forceinline bool operator==(const Attribute<short> &a, const Attribute<short> &b)
{
    return SmartData::operator== <short>(a, b);
}
} // namespace SmartData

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
