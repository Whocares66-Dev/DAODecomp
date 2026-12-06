#include "PCH/CorePCH.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECResMan/ResMan.h"
#include "VC8StringOperations.h"

typedef StringMap<int, ECBase::ECString> IntECStringMap;

typedef Core::ListQueue<ECResMan::ResourceSource *> ResourceSourceQueue;

typedef StringMap<ResourceSourceQueue *, ECBase::ECString> ResourceSourceMap;

typedef stdext::_Hmap_traits<ECBase::ECString, ResourceSourceQueue *, ResourceSourceMap::Map::key_compare,
                             ResourceSourceMap::Map::allocator_type, false>
    ResourceSourceMapTraits;

template <> __forceinline ResourceSourceMapTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <> bool IntECStringMap::Insert(const ECBase::ECString &key, const int &value);

template <> ResourceSourceMap::StringMap(ResourceSourceQueue *value);

extern __declspec(selectany) bool (IntECStringMap::*const g_emit_IntECStringMap_Insert)(
    const ECBase::ECString &, const int &) = &IntECStringMap::Insert;

// FUNCTION: 0x005CB3F0
template <> inline __declspec(noinline) ResourceSourceMap::StringMap(ResourceSourceQueue *value) : defaultValue(value)
{
}

// FUNCTION: 0x005CB460
template <> inline __declspec(noinline) bool IntECStringMap::Insert(const ECBase::ECString &key, const int &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

void dao_emit_StringMap_specs(ResourceSourceMap *rsm, IntECStringMap *ism, const ECBase::ECString &key,
                              ResourceSourceQueue *q, int value)
{
    ism->Insert(key, value);
    new (rsm) ResourceSourceMap(q);
}
