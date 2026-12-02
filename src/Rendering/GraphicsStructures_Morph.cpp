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

// FUNCTION: 0x0056B400
GraphicsStructures::ObjectNodeBlueprint *GraphicsStructures::Morph::FindBlueprintNode(
    const Multithreading::SynchSafePointer<ObjectBlueprint> &blueprintHandle, const ECBase::ECString &name)
{
    if (!blueprintHandle.IsValid())
    {
        return 0;
    }
    Multithreading::SynchSafePointer<ObjectBlueprint> &bh =
        const_cast<Multithreading::SynchSafePointer<ObjectBlueprint> &>(blueprintHandle);
    TargetMap::Cursor cur = targets.FUN_004C5BF0(bh.Get()->name);
    if (cur.second && targets.GetValue(cur).first == blueprintHandle)
    {
        TargetNodeMap &inner = const_cast<TargetNodeMap &>(
            targets.GetValueOrDefault(reinterpret_cast<const TargetMap::ConstCursor &>(cur)).second);
        TargetNodeMap::Cursor innerCur = inner.FUN_004C5BF0(name);
        if (innerCur.second)
        {
            return inner.GetValueOrDefault(reinterpret_cast<const TargetNodeMap::ConstCursor &>(innerCur)).node;
        }
        ObjectNodeBlueprint *node = bh.Get()->FindNodeByName(name);
        inner.Insert(name, node);
        return node;
    }
    return bh.Get()->FindNodeByName(name);
}

// From src/Rendering/0x0056EB00_GraphicsStructures_Morph_Morph.cpp
// FUNCTION: 0x0056EB00
GraphicsStructures::Morph::Morph(void *manager)
    : name(), nodes(NodeInfo()), manager(manager), partNames(0), tintFileNames(0), targets(TargetEntry())
{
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

// FUNCTION: 0x005701A0
void GraphicsStructures::Morph::AddTargets(const void *preset)
{
    const GUI::HeadPreset *headPreset = static_cast<const GUI::HeadPreset *>(preset);
    for (unsigned int i = 0; i < headPreset->weights.size(); ++i)
    {
        const GUI::HeadPreset::ModelWeight &entry = headPreset->weights[i];
        if (entry.handle.target != 0)
        {
            BlueprintHandle &handle = *reinterpret_cast<BlueprintHandle *>(const_cast<ResourceHandle *>(&entry.handle));
            const ECBase::ECString &key = handle.Get()->name;
            bool exists = targets.HasKey(key);
            if (exists)
            {
                const ECBase::ECString &key2 = handle.Get()->name;
                if (targets.FindOrDefault(key2)->first == handle)
                {
                    continue;
                }
            }
            TargetEntry value;
            value.first = reinterpret_cast<const BlueprintHandle &>(entry.handle);
            targets.Insert(handle.Get()->name, value);
        }
    }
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
