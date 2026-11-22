// Candidate for 0x007C6110 MapObject::FindPinByTag.

#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
class MapLocation;

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {

template <class T>
class ECDynArray {
public:
    int pad0;
    T* first;
    T* last;
    static T s_default;

    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }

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
