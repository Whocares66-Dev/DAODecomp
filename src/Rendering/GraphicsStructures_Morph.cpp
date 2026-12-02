#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectBlueprint.h"
#include "GUI/HeadPreset.h"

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

template <> TargetMap::Map::iterator TargetMap::Map::_Mybase::lower_bound(const ECBase::ECString &);

template <>
GraphicsStructures::Morph::NodeMap::Map::iterator GraphicsStructures::Morph::NodeMap::Map::_Mybase::lower_bound(
    const ECBase::ECString &);

template <class T, class K> typename StringMap<T, K>::Cursor StringMap<T, K>::FUN_004C5BF0(const K &key)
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

// From src/Rendering/0x00571B30_GraphicsStructures_Morph_HasNode.cpp
// FUNCTION: 0x00571B30
bool GraphicsStructures::Morph::HasNode(const std::wstring *name)
{
    return nodes.HasKey(*reinterpret_cast<const ECBase::ECString *>(name));
}

#include "StringMap.h"
#include "ECBase/ECString.h"
#include "Math/Float4.h"
#include <vector>

typedef StringMap<std::vector<Math::Float4>, ECBase::ECString> InnerMorphMap;
typedef StringMap<InnerMorphMap, ECBase::ECString> OuterMorphMap;

// From src/Rendering/0x00570450_StringMap_StringMap.cpp
// FUNCTION: 0x00570450
template <> OuterMorphMap::~StringMap()
{
}

// FUNCTION: 0x0056E9D0
template <> TargetMap::~StringMap()
{
}

// FUNCTION: 0x0056FFF0
template <> bool TargetMap::Insert(const ECBase::ECString &key, const TargetEntry &value)
{
    return map.insert(Map::value_type(key, value)).second;
}

typedef OuterMorphMap::Map OuterMorphTable;
template __declspec(noinline) OuterMorphTable::hash_map(const key_compare &traits, const allocator_type &alloc);

// FUNCTION: 0x005703C0
template <>
OuterMorphMap::StringMap(InnerMorphMap value)
    : map(OuterMorphMap::Map::key_compare(), OuterMorphMap::Map::allocator_type()), defaultValue(value)
{
}
