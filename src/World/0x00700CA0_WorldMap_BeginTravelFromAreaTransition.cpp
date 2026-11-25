struct MapObject;


class MapLocation {
public:
    char pad[0x1cc];
    MapLocation(unsigned int ownerMapId);
    ~MapLocation();
};

class MapObject {
public:
    void* FindPinByString(void* areaTag);
    void* PinAt(unsigned int index);
};

#include "WorldMap.h"


// FUNCTION: 0x00700CA0
void WorldMap::BeginTravelFromAreaTransition(void* param_1, unsigned int param_2)
{
    void* fromLocation;
    void* toLocation;
    if (primaryMap.Get() != 0) {
        MapLocation loc(0xffffffff);
        fromLocation = primaryMap.Get()->FindPinByString(param_1);
        toLocation = primaryMap.Get()->PinAt(param_2);
        if (fromLocation == 0) {
            fromLocation = &loc;
        }
        if (toLocation != 0) {
            RaiseBeginTravelEvent(fromLocation, toLocation);
        }
    }
}
