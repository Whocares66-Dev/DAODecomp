#include "Online/NameValueMap.h"

typedef Online::StringMap NameValueTable;
template __declspec(noinline) NameValueTable::hash_map(const key_compare &, const allocator_type &);

// FUNCTION: 0x00489200
Online::NameValueMap::NameValueMap(ECBase::ECString name) : ECHashMap(WithDefaultValue, name)
{
}
