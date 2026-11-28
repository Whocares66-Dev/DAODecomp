#include "GUI/ScaleformAtlas.h"

template <>
__declspec(noinline) stdext::hash_map<ECBase::ECString, GUI::AtlasEntry>::hash_map(const key_compare &compare,
                                                                                   const allocator_type &allocator)
    : _Mybase(compare, allocator)
{
}

template <>
__forceinline StringMap<GUI::AtlasEntry, ECBase::ECString>::StringMap(GUI::AtlasEntry value)
    : map(Map::key_compare(), Map::allocator_type())
{
    defaultValue = value;
}

// FUNCTION: 0x00523710
template <>
DefaultHashMap<ECBase::ECString, GUI::AtlasEntry>::DefaultHashMap(GUI::AtlasEntry value)
    : StringMap<GUI::AtlasEntry, ECBase::ECString>(value)
{
}
