#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {

template<class T> class ECDynArray {
public:
    T* first;
    T* last;
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& ElementAt(unsigned int n)
    {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    __forceinline T* At(unsigned int i)
    {
        if (i < size())
            return &ElementAt(i);
        return &s_default;
    }
    static T s_default;
};
template<class T> T ECDynArray<T>::s_default;
}

class MapObject {
public:
    char pad0[0x150];
    ECBase::ECString ownResourceName;
};

class WorldMap {
public:
    char pad0[0x5c];
    ECBase::ECDynArray<MapObject*> maps;
    MapObject* FindLoadedMapByName(ECBase::ECString* name);
};

// FUNCTION: 0x00700F50
MapObject* WorldMap::FindLoadedMapByName(ECBase::ECString* name)
{
    MapObject* result = 0;
    for (unsigned int i = 0; i < maps.size(); ++i) {
        ECBase::ECString& key = (*maps.At(i))->ownResourceName;
        if (key.EqualsNoCase(name)) {
            result = *maps.At(i);
            break;
        }
    }
    return result;
}
