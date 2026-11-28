#include "NamedHashMap.h"

template <> void NamedHashMap::Map::_Mylist::clear();
template <>
void NamedHashMap::Map::_Myvec::_Assign_n(NamedHashMap::Map::_Myvec::size_type,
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
