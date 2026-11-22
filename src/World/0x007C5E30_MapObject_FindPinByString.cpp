// Candidate for 0x007C5E30 MapObject::FindPinByString.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {

template <class T>
class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    static T s_default;

    __forceinline unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }

    __forceinline T& ElementAt(unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }

    __forceinline T* GetOrDefault(unsigned int index) {
        if (first != 0) {
            if (index < size()) {
                return &ElementAt(index);
            }
        }
        return &s_default;
    }
};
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
