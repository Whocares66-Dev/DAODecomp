struct MapObject;

namespace SmartData {
template<class T, class L, class S, class N> class Attribute {
public:
    T Get();
};
struct NoMemberLookup {};
struct PointerMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
}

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

class WorldMap {
public:
    char pad0[0x68];
    SmartData::Attribute<MapObject*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> primaryMap;
    void RaiseBeginTravelEvent(void* fromLocation, void* toLocation);
    void BeginTravelFromAreaTransition(void* param_1, unsigned int param_2);
};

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
