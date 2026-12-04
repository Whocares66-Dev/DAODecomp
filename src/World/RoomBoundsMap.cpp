#include "EC/RoomBoundsMap.h"

// FUNCTION: 0x005C9AA0
EC::RoomBoundsMap::RoomBoundsMap(RoomBounds value)
{
    defaultValue = value;
}

// FUNCTION: 0x005C9B80 EC::RoomBoundsMap::~RoomBoundsMap
EC::RoomBoundsMap::~RoomBoundsMap()
{
}

// FUNCTION: 0x005D1100
bool EC::RoomBoundsMap::insert(const int &key, const RoomBounds &value)
{
    return std::map<int, RoomBounds>::insert(std::pair<const int, RoomBounds>(key, value)).second;
}

// FUNCTION: 0x005D0B10
EC::RoomBounds &EC::RoomBoundsMap::MapFindValue(const int &key)
{
    std::map<int, RoomBounds>::iterator found;
    found = find(key);
    return found != end() ? found->second : defaultValue;
}
