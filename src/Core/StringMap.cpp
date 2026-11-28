#include "StringMap.h"
#include "ECBase/ECString.h"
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

template <> UIntStringMap::Cursor UIntStringMap::Map::_Mybase::insert(const UIntStringMap::Map::value_type &);
template <>
MorphParameterMap::Cursor MorphParameterMap::Map::_Mybase::insert(const MorphParameterMap::Map::value_type &);
template <>
std::pair<const ECBase::ECString, MorphParameterArray>::pair(const ECBase::ECString &, const MorphParameterArray &);
template <> void std::vector<Math::VectorUA4f>::_Tidy() throw();
template <> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray()
{
}

// FUNCTION: 0x00569BA0 StringMap<GraphicsStructures::Morph::NodeInfo>::GetValueOrDefault
template const GraphicsStructures::Morph::NodeInfo &StringMap<GraphicsStructures::Morph::NodeInfo>::GetValueOrDefault(
    const ConstCursor &) const;

// FUNCTION: 0x0056A2A0 StringMap<GraphicsStructures::Morph::NodeInfo>::~StringMap
template <class T, class K> StringMap<T, K>::~StringMap()
{
}

template StringMap<GraphicsStructures::Morph::NodeInfo>::~StringMap();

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
