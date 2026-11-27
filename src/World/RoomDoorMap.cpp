#include "RoomDoorMap.h"

// From src/World/0x0067FC80_Map_TryFind.cpp
// FUNCTION: 0x0067FC80 Map<std::pair<unsigned int,unsigned int>,ECBase::ECDynArray<unsigned int>>::TryFind
// From src/World/0x00688C70_Map_Map.cpp
// FUNCTION: 0x00688C70 Map<std::pair<unsigned int,unsigned int>,ECBase::ECDynArray<unsigned int>>::~Map
template class Map<std::pair<unsigned int, unsigned int>,
                   ECBase::ECDynArray<unsigned int> >;
