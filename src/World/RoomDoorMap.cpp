#include "RoomDoorMap.h"

typedef ECBase::ECDynArray<unsigned int> RoomIds;
typedef Map<std::pair<unsigned int, unsigned int>, RoomIds> DoorMap;
template <> RoomIds::ECDynArray(const RoomIds &);

// The underlying std::map copy is out of line at 0x0068A750.
#pragma inline_depth(0)
template <>
__forceinline DoorMap::Map(const DoorMap &source)
    : entries(source.entries), key(source.key), defaultValue(source.defaultValue)
{
}

// FUNCTION: 0x0068C120
RoomDoorMap::RoomDoorMap(const RoomDoorMap &source) : Base(source)
{
}
#pragma inline_depth()

// From src/World/0x0067FC80_Map_TryFind.cpp
// FUNCTION: 0x0067FC80 Map<std::pair<unsigned int,unsigned int>,ECBase::ECDynArray<unsigned int>>::TryFind
// From src/World/0x00688C70_Map_Map.cpp
// FUNCTION: 0x00688C70 Map<std::pair<unsigned int,unsigned int>,ECBase::ECDynArray<unsigned int>>::~Map
template class Map<std::pair<unsigned int, unsigned int>, ECBase::ECDynArray<unsigned int> >;
