#include "NamedHashMap.h"

template __declspec(noinline) void NamedHashMap::Map::_Mylist::clear();
template __declspec(noinline) void NamedHashMap::Map::_Myvec::_Assign_n(NamedHashMap::Map::_Myvec::size_type,
                                                                        const NamedHashMap::Map::_Myvec_value_type &);

// From src/World/0x00687F20_NamedHashMap_ClearAndDeleteValues.cpp
// FUNCTION: 0x00687F20
void NamedHashMap::ClearAndDeleteValues()
{
    Map::iterator it;
    for (it = map.begin(); it != map.end(); ++it)
    {
        delete (*it).second;
    }
    map.clear();
}

typedef StringMap<ECBase::ECDynArray<unsigned int> *, ECBase::ECString> PoolStringMap;
// The hash-map copy is out of line at 0x0068A540.
#pragma inline_depth(0)
template <> __forceinline PoolStringMap::StringMap(const Map &source) : map(source)
{
}

// FUNCTION: 0x0068A5B0
NamedHashMap::NamedHashMap(const NamedHashMap &source) : Base(source.map)
{
}

#pragma inline_depth()
