#include <algorithm>
#include "MinimizedAbilityHeaderList.h"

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
