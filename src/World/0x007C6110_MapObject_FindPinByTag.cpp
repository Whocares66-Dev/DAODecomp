// Candidate for 0x007C6110 MapObject::FindPinByTag.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
class MapLocation;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {


template <class T> T ECDynArray<T>::s_default;

}

class MapLocationTagAttr {
public:
    void* GetAddress_0xC();
};

class MapLocation {
public:
    char pad0[0x130];
    MapLocationTagAttr tag;
};

class LocationsAttr {
public:
    void* GetAddress_0xC();
};

class MapObject {
public:
    char pad0[0xD0];
    LocationsAttr locations;
    void* FindPinByTag(void* tag);
};

// FUNCTION: 0x007C6110
void* MapObject::FindPinByTag(void* tag)
{
    MapLocation* result = 0;
    ECBase::ECDynArray<MapLocation*>* arr = (ECBase::ECDynArray<MapLocation*>*)locations.GetAddress_0xC();
    unsigned count = arr->size();
    for (unsigned i = 0; i < count; ++i) {
        void* other = (*arr->GetOrDefault(i))->tag.GetAddress_0xC();
        if (((ECBase::ECString*)tag)->operator==(*(const ECBase::ECString*)other)) {
            result = *arr->GetOrDefault(i);
        }
    }
    return result;
}
