#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECStringHashParams.h"

template <> __forceinline size_t stdext::hash_compare<ECBase::ECString>::operator()(const ECBase::ECString &key) const
{
    return ECBase::ECHashParams<ECBase::ECString>()(key);
}

#include "ECBase/ECDynArray.h"
#include "ECResMan/ResMan.h"
#include "GraphicsStructures/Morph.h"
#include "Math/VectorUA4f.h"
#include "VC8StringOperations.h"

typedef StringMap<unsigned int, ECBase::ECString> UIntStringMap;
typedef ECBase::ECDynArray<Math::VectorUA4f> MorphParameterArray;
typedef StringMap<MorphParameterArray, ECBase::ECString> MorphParameterMap;

typedef Core::ListQueue<ECResMan::ResourceSource *> ResourceSourceQueue;
typedef StringMap<ResourceSourceQueue *, ECBase::ECString> ResourceSourceMap;

// The two constructor families call separate out-of-line VC8 hash table
// constructors.
typedef stdext::_Hmap_traits<ECBase::ECString, unsigned int, UIntStringMap::Map::key_compare,
                             UIntStringMap::Map::allocator_type, false>
    UIntStringMapTraits;
typedef stdext::_Hmap_traits<ECBase::ECString, ResourceSourceQueue *, ResourceSourceMap::Map::key_compare,
                             ResourceSourceMap::Map::allocator_type, false>
    ResourceSourceMapTraits;

template __declspec(noinline) stdext::_Hash<UIntStringMapTraits>::_Hash(const UIntStringMap::Map::key_compare &,
                                                                        const UIntStringMap::Map::allocator_type &);
template __declspec(noinline) stdext::_Hash<ResourceSourceMapTraits>::_Hash(
    const ResourceSourceMap::Map::key_compare &, const ResourceSourceMap::Map::allocator_type &);

// FUNCTION: 0x004C6A50 stdext::_Hash<ECString,unsigned int>::insert
template __declspec(noinline) UIntStringMap::Cursor UIntStringMap::Map::_Mybase::insert(
    const UIntStringMap::Map::value_type &);
// FUNCTION: 0x0056E2F0 stdext::_Hash<ECString,ECDynArray<VectorUA4f>>::insert
template __declspec(noinline) MorphParameterMap::Cursor MorphParameterMap::Map::_Mybase::insert(
    const MorphParameterMap::Map::value_type &);
template <>
std::pair<const ECBase::ECString, MorphParameterArray>::pair(const ECBase::ECString &, const MorphParameterArray &);
template <> void std::vector<Math::VectorUA4f>::_Tidy() throw();
template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

// FUNCTION: 0x00569BA0 StringMap<GraphicsStructures::Morph::NodeInfo,ECBase::ECString>::GetValueOrDefault
template const GraphicsStructures::Morph::NodeInfo &GraphicsStructures::Morph::NodeMap::GetValueOrDefault(
    const GraphicsStructures::Morph::NodeMap::ConstCursor &) const;

// FUNCTION: 0x0056A2A0 StringMap<GraphicsStructures::Morph::NodeInfo,ECBase::ECString>::~StringMap
template <class T, class K> StringMap<T, K>::~StringMap()
{
}

template GraphicsStructures::Morph::NodeMap::~StringMap();

// FUNCTION: 0x0056DE80 StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>::~StringMap
template StringMap<MorphParameterArray, ECBase::ECString>::~StringMap();

// FUNCTION: 0x0056EA70
template <> bool MorphParameterMap::Insert(const ECBase::ECString &key, const MorphParameterArray &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x005CB3F0
template <> ResourceSourceMap::StringMap(ResourceSourceQueue *value) : defaultValue(value)
{
}

// FUNCTION: 0x005CB460
template <> bool UIntStringMap::Insert(const ECBase::ECString &key, const unsigned int &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x0084A7D0
template <> UIntStringMap::StringMap(unsigned int value) : defaultValue(value)
{
}

// The out-of-line destructors used by the resource, area and movie maps.
template ResourceSourceMap::~StringMap();
template UIntStringMap::~StringMap();
template StringMap<ECBase::ECDynArray<unsigned int> *, ECBase::ECString>::~StringMap();
template StringMap<ECResMan::RimEntry, ECBase::ECString>::~StringMap();

// From src/Core/0x00680000_StringMap_FindOrDefault.cpp
typedef StringMap<int> IntStringMap;
typedef stdext::_Hmap_traits<std::wstring, int, IntStringMap::Map::key_compare, IntStringMap::Map::allocator_type,
                             false>
    IntStringMapTraits;
template <class T, class K> T *StringMap<T, K>::FindOrDefault(const K &key)
{
    if (!map.empty())
    {
        typename Map::iterator it = map.find(key);
        if (it != map.end())
            return &it->second;
    }
    return &defaultValue;
}

// FUNCTION: 0x00680000 StringMap<?>::FindOrDefault
template int *IntStringMap::FindOrDefault(const std::wstring &);

// The list nodes store the string first, followed by the unsigned value.
// The hash traits copy no state, as in the other engine hash maps.
typedef ECBase::ECHashMap<ECBase::ECString, unsigned int> IndexedStringMap;
typedef IndexedStringMap::Base::_Mybase IndexedStringHash;

// FUNCTION: 0x0056A470 stdext::_Hash<ECHashParams,ECString>::_Copy
template __declspec(noinline) void IndexedStringHash::_Copy(const IndexedStringHash &);

// FUNCTION: 0x0056ACE0 stdext::_Hash<ECHashParams,ECString>::_Hash
template __declspec(noinline) IndexedStringHash::_Hash(const IndexedStringHash &);

// FUNCTION: 0x0056C470 ECBase::ECHashMap<ECBase::ECString,unsigned int>::ECHashMap
template IndexedStringMap::ECHashMap(const IndexedStringMap &);
