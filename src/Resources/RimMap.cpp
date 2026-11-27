#include "ECResMan/RimMap.h"

typedef ECResMan::RimMap::Map RimTable;
template <>
__declspec(noinline)
RimTable::hash_map(const RimTable::key_compare &compare,
                   const RimTable::allocator_type &allocator)
    : _Mybase(compare, allocator) {}

template <>
__forceinline StringMap<ECResMan::RimEntry, ECBase::ECString>::StringMap(
    ECResMan::RimEntry fallback)
    : map(Map::key_compare(), Map::allocator_type()), defaultValue(fallback) {}

// FUNCTION: 0x004C77F0
ECResMan::RimMap::RimMap(RimEntry fallback)
    : StringMap<RimEntry, ECBase::ECString>(fallback) {}
