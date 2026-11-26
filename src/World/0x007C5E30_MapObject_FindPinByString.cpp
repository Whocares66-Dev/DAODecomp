// Candidate for 0x007C5E30 MapObject::FindPinByString.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {


template <class T> T ECDynArray<T>::s_default;

}

class MapLocation;

class LocationsAttr {
public:
    void* GetAddress_0xC();
};

class MapLocation {
public:
    char pad0[0x158];
};

class MapObject {
public:
    char pad0[0xD0];
    LocationsAttr locations;
    void* FindPinByString(void* areaTag);
};

// FUNCTION: 0x007C5E30
void* MapObject::FindPinByString(void* areaTag)
{
    ECBase::ECDynArray<MapLocation*>* arr = (ECBase::ECDynArray<MapLocation*>*)locations.GetAddress_0xC();
    unsigned int count = arr->size();
    for (unsigned int i = 0; i < count; ++i) {
        MapLocation** slot = arr->GetOrDefault(i);
        void* other = ((LocationsAttr*)((char*)*slot + 0x158))->GetAddress_0xC();
        if (((ECBase::ECString*)areaTag)->operator==(*(const ECBase::ECString*)other)) {
            return *arr->GetOrDefault(i);
        }
    }
    return 0;
}
