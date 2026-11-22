#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> class ECDynArray {
public:
    int alloc;
    T* first;
    T* last;
    T* end;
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
    virtual ~MapObject();
    char pad0[0x130];
    ECBase::ECString parentMapName;
    void CopyPinsFrom(MapObject* other);
};

class Core {
public:
    template<class T> void VectorRemoveValue(T value);
};

class WorldMap {
public:
    char pad0[0x58];
    ECBase::ECDynArray<MapObject*> maps;
    MapObject* FindLoadedMapByName(ECBase::ECString* name);
    void MergeLoadedMaps();
};

// FUNCTION: 0x00701550
void WorldMap::MergeLoadedMaps()
{
    for (unsigned int i = 0; i < maps.size(); ++i) {
        MapObject* m = *maps.At(i);
        MapObject* key = m;
        MapObject* found = FindLoadedMapByName(&m->parentMapName);
        if (found) {
            if (found->parentMapName.size() == 0)
                found->CopyPinsFrom(*maps.At(i));
            ((Core*)&maps)->VectorRemoveValue<void*>(&key);
            delete m;
            --i;
        }
    }
}
