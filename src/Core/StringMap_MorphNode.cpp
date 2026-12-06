#include "PCH/CorePCH.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECStringHashParams.h"
#include "GraphicsStructures/Morph.h"
#include "VC8StringOperations.h"

typedef StringMap<unsigned int, ECBase::ECString> UIntStringMap;

typedef stdext::_Hmap_traits<ECBase::ECString, unsigned int, UIntStringMap::Map::key_compare,
                             UIntStringMap::Map::allocator_type, false>
    UIntStringMapTraits;

template <> __forceinline UIntStringMapTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template __declspec(noinline) stdext::_Hash<UIntStringMapTraits>::_Hash(const UIntStringMap::Map::key_compare &,
                                                                        const UIntStringMap::Map::allocator_type &);

// FUNCTION: 0x00569BA0 StringMap<GraphicsStructures::Morph::NodeInfo,ECBase::ECString>::GetValueOrDefault
template const GraphicsStructures::Morph::NodeInfo &GraphicsStructures::Morph::NodeMap::GetValueOrDefault(
    const GraphicsStructures::Morph::NodeMap::ConstCursor &) const;

// FUNCTION: 0x0056A2A0 StringMap<GraphicsStructures::Morph::NodeInfo,ECBase::ECString>::~StringMap
template GraphicsStructures::Morph::NodeMap::~StringMap();

typedef ECBase::ECHashMap<ECBase::ECString, unsigned int> IndexedStringMap;

typedef IndexedStringMap::Base::_Mybase IndexedStringHash;

// FUNCTION: 0x0056A470 stdext::_Hash<ECHashParams,ECString>::_Copy
template __declspec(noinline) void IndexedStringHash::_Copy(const IndexedStringHash &);

// FUNCTION: 0x0056ACE0 stdext::_Hash<ECHashParams,ECString>::_Hash
template __declspec(noinline) IndexedStringHash::_Hash(const IndexedStringHash &);

// FUNCTION: 0x0056AF20 stdext::hash_map<ECString,Morph::NodeInfo>::operator[]
template __declspec(noinline) GraphicsStructures::Morph::NodeInfo &GraphicsStructures::Morph::NodeMap::Map::operator[](
    const ECBase::ECString &);

// FUNCTION: 0x0056C470 ECBase::ECHashMap<ECBase::ECString,unsigned int>::ECHashMap
template IndexedStringMap::ECHashMap(const IndexedStringMap &);
