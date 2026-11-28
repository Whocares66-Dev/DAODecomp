#include "RoomDoorMap.h"

typedef ECBase::ECDynArray<unsigned int> RoomIds;
typedef Map<RoomDoorKey, RoomIds> DoorMap;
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

// FUNCTION: 0x0067FC80 Map<RoomDoorKey,ECBase::ECDynArray<unsigned int>>::TryFind
template DoorMap::Iterator DoorMap::TryFind(const RoomDoorKey &);

// FUNCTION: 0x00688C70 Map<RoomDoorKey,ECBase::ECDynArray<unsigned int>>::~Map
template void std::_Destroy<DoorMap>(DoorMap *);
