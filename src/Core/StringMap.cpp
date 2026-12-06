#include "PCH/CorePCH.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECResMan/ResMan.h"
#include "Math/VectorUA4f.h"
#include "VC8StringOperations.h"

typedef StringMap<unsigned int, ECBase::ECString> UIntStringMap;

// 0x005CB460 / 0x004C6A50 are the copies the int-valued maps call (GdaTables, CResGFF); the unsigned-valued ones
// (FacialAnimationBlueprint::boneIndices, MoviePlayerInternal::preloaded) call the other copies, 0x0084D460 /
// 0x00849F20.
typedef StringMap<int, ECBase::ECString> IntECStringMap;

typedef Core::ListQueue<ECResMan::ResourceSource *> ResourceSourceQueue;

typedef StringMap<ResourceSourceQueue *, ECBase::ECString> ResourceSourceMap;

typedef stdext::_Hmap_traits<ECBase::ECString, unsigned int, UIntStringMap::Map::key_compare,
                             UIntStringMap::Map::allocator_type, false>
    UIntStringMapTraits;

typedef stdext::_Hmap_traits<ECBase::ECString, ResourceSourceQueue *, ResourceSourceMap::Map::key_compare,
                             ResourceSourceMap::Map::allocator_type, false>
    ResourceSourceMapTraits;

template <> __forceinline UIntStringMapTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template <> __forceinline ResourceSourceMapTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template __declspec(noinline) stdext::_Hash<ResourceSourceMapTraits>::_Hash(
    const ResourceSourceMap::Map::key_compare &, const ResourceSourceMap::Map::allocator_type &);

// StringMap::Find (0x004C5BF0) and StringMap::Erase (0x004C6410), out of line per
// map type: the position of the key, else an invalid cursor; the erased position's
// successor.
template <class T, class K> typename StringMap<T, K>::Cursor StringMap<T, K>::Find(const K &key)
{
    Cursor result;
    typename Map::iterator it = map.find(key);
    if (it != map.end())
    {
        result.second = true;
        result.first = it;
    }
    return result;
}

// FUNCTION: 0x004C5BF0 StringMap<Math::VectorUA4f,ECBase::ECString>::Find
template __declspec(noinline) StringMap<Math::VectorUA4f, ECBase::ECString>::Cursor StringMap<
    Math::VectorUA4f, ECBase::ECString>::Find(const ECBase::ECString &);

template <class T, class K> __declspec(noalias) typename StringMap<T, K>::Cursor StringMap<T, K>::Erase(Cursor *where)
{
    Cursor next;
    if (where->second)
    {
        where->second = false;
        next.first = map.erase(where->first);
        if (next.first != map.end())
            next.second = true;
    }
    return next;
}

// FUNCTION: 0x004C6410 StringMap<ECResMan::RimEntry,ECBase::ECString>::Erase
template __declspec(noinline) __declspec(noalias) StringMap<ECResMan::RimEntry, ECBase::ECString>::Cursor StringMap<
    ECResMan::RimEntry, ECBase::ECString>::Erase(Cursor *);

// FUNCTION: 0x004C6A50 stdext::_Hash<ECString,int>::insert
template __declspec(noinline) IntECStringMap::Cursor IntECStringMap::Map::_Mybase::insert(
    const IntECStringMap::Map::value_type &);

template <> bool IntECStringMap::Insert(const ECBase::ECString &key, const int &value);

template <> ResourceSourceMap::StringMap(ResourceSourceQueue *value);

extern __declspec(selectany) bool (IntECStringMap::*const g_emit_IntECStringMap_Insert)(
    const ECBase::ECString &, const int &) = &IntECStringMap::Insert;

// The out-of-line destructors used by the resource, area and movie maps.
template ResourceSourceMap::~StringMap();

template UIntStringMap::~StringMap();

template StringMap<ECBase::ECDynArray<unsigned int> *, ECBase::ECString>::~StringMap();

template StringMap<ECResMan::RimEntry, ECBase::ECString>::~StringMap();

// From src/Core/0x00680000_StringMap_FindOrDefault.cpp
typedef StringMap<int> IntStringMap;

// FUNCTION: 0x005CB3F0
template <> inline __declspec(noinline) ResourceSourceMap::StringMap(ResourceSourceQueue *value) : defaultValue(value)
{
}

// FUNCTION: 0x005CB460
template <> inline __declspec(noinline) bool IntECStringMap::Insert(const ECBase::ECString &key, const int &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x00680000 StringMap<?>::FindOrDefault
template int *IntStringMap::FindOrDefault(const std::wstring &);

template unsigned int *StringMap<unsigned int, ECBase::ECString>::FindOrDefault(const ECBase::ECString &);

void dao_emit_StringMap_specs(ResourceSourceMap *rsm, IntECStringMap *ism, const ECBase::ECString &key,
                              ResourceSourceQueue *q, int value)
{
    ism->Insert(key, value);
    new (rsm) ResourceSourceMap(q);
}
