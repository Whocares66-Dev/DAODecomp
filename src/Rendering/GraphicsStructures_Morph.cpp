#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GUI/HeadPreset.h"
#include "StringMap.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include <vector>

namespace ECBase
{
inline size_t hash_value(const ECString &value)
{
    return stdext::hash_value(value.textref());
}
} // namespace ECBase

typedef Multithreading::SynchSafePointer<GraphicsStructures::ObjectBlueprint> BlueprintHandle;
typedef GraphicsStructures::Morph::TargetEntry TargetEntry;
typedef GraphicsStructures::Morph::TargetMap TargetMap;

template <class T, class K> typename StringMap<T, K>::Cursor StringMap<T, K>::Find(const K &key)
{
    Cursor r;
    r.second = false;
    typename Map::iterator i = map.find(key);
    if (i != map.end())
    {
        r.second = true;
        r.first = i;
    }
    return r;
}

template <> __declspec(noinline) TargetMap::StringMap(TargetEntry value);
template <> inline __declspec(noinline) TargetMap::~StringMap();
template <> bool TargetMap::Insert(const ECBase::ECString &key, const TargetEntry &value);
template <>
StringMap<GraphicsStructures::Morph::NodeInfo, ECBase::ECString>::StringMap(GraphicsStructures::Morph::NodeInfo);

typedef StringMap<std::vector<Math::Float4>, ECBase::ECString> InnerMorphMap;
typedef StringMap<InnerMorphMap, ECBase::ECString> OuterMorphMap;

// From src/Rendering/0x00570450_StringMap_StringMap.cpp
// FUNCTION: 0x00570450
template <> OuterMorphMap::~StringMap()
{
}

typedef TargetMap::Map TargetTable;
typedef stdext::_Hmap_traits<ECBase::ECString, TargetEntry, TargetTable::key_compare, TargetTable::allocator_type,
                             false>
    TargetTraits;
template <> __forceinline TargetTraits::_Hmap_traits(const key_compare &) : comp()
{
}

// FUNCTION: 0x0056DFF0 stdext::_Hash<ObjectBlueprint,TargetNode>::_Hash
// FUNCTION: 0x0056E940
template <>
__declspec(noinline) TargetMap::StringMap(TargetEntry value)
    : map(Map::key_compare(), Map::allocator_type()), defaultValue(value)
{
}

// FUNCTION: 0x0056E9D0
template <> inline __declspec(noinline) TargetMap::~StringMap()
{
}

void dao_emit_GraphicsStructures_Morph_TargetMap_dtor(TargetMap *p)
{
    p->~TargetMap();
}

// FUNCTION: 0x0056FFF0
template <> bool TargetMap::Insert(const ECBase::ECString &key, const TargetEntry &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

typedef OuterMorphMap::Map OuterMorphTable;
typedef stdext::_Hmap_traits<ECBase::ECString, InnerMorphMap, OuterMorphTable::key_compare,
                             OuterMorphTable::allocator_type, false>
    OuterMorphTraits;
template <> __forceinline OuterMorphTraits::_Hmap_traits(const key_compare &) : comp()
{
}

// FUNCTION: 0x00570080 stdext::_Hash<StringMap,Float4>::_Hash
// FUNCTION: 0x005703C0
template <>
OuterMorphMap::StringMap(InnerMorphMap value)
    : map(OuterMorphMap::Map::key_compare(), OuterMorphMap::Map::allocator_type()), defaultValue(value)
{
}
