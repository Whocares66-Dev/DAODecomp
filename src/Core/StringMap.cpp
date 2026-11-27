#include "StringMap.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/Morph.h"
#include "Math/VectorUA4f.h"
#include "VC8StringOperations.h"

typedef StringMap<unsigned int, ECBase::ECString> UIntStringMap;
typedef ECBase::ECDynArray<Math::VectorUA4f> MorphParameterArray;
typedef StringMap<MorphParameterArray, ECBase::ECString> MorphParameterMap;

template<> UIntStringMap::Cursor UIntStringMap::Map::_Mybase::insert(const UIntStringMap::Map::value_type&);
template<> MorphParameterMap::Cursor MorphParameterMap::Map::_Mybase::insert(const MorphParameterMap::Map::value_type&);
template<> std::pair<const ECBase::ECString, MorphParameterArray>::pair(const ECBase::ECString&, const MorphParameterArray&);
template<> void std::vector<Math::VectorUA4f>::_Tidy() throw();
template<> inline ECBase::ECDynArray<Math::VectorUA4f>::~ECDynArray() {}

// FUNCTION: 0x00569BA0 StringMap<GraphicsStructures::Morph::NodeInfo>::GetValueOrDefault
template const GraphicsStructures::Morph::NodeInfo& StringMap<GraphicsStructures::Morph::NodeInfo>::GetValueOrDefault(const ConstCursor&) const;

// FUNCTION: 0x0056A2A0 StringMap<GraphicsStructures::Morph::NodeInfo>::~StringMap
template<class T, class K>
StringMap<T, K>::~StringMap()
{
}

template StringMap<GraphicsStructures::Morph::NodeInfo>::~StringMap();

// FUNCTION: 0x0056DE80 StringMap<ECBase::ECDynArray<Math::VectorUA4f>,ECBase::ECString>::~StringMap
template StringMap<MorphParameterArray, ECBase::ECString>::~StringMap();

// FUNCTION: 0x0056EA70
template<>
bool MorphParameterMap::Insert(const ECBase::ECString& key, const MorphParameterArray& value)
{
    return map.insert(Map::value_type(key, value)).second;
}

// FUNCTION: 0x005CB460
template<>
bool UIntStringMap::Insert(const ECBase::ECString& key, const unsigned int& value)
{
    return map.insert(Map::value_type(key, value)).second;
}
