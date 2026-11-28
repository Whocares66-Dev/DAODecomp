#include "GraphicsStructures/Morph.h"
#include "GraphicsStructures/ObjectBlueprint.h"

template <>
StringMap<GraphicsStructures::Morph::NodeInfo>::Map::iterator StringMap<
    GraphicsStructures::Morph::NodeInfo>::Map::_Mybase::lower_bound(const std::wstring &);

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
    typedef StringMap<std::pair<Multithreading::SynchSafePointer<void>, StringMap<int> > > TargetMap;
    TargetMap::Cursor cur = targets.FUN_004C5BF0(reinterpret_cast<const std::wstring &>(bh.Get()->name));
    if (cur.second && targets.GetValue(cur).first ==
                          reinterpret_cast<const Multithreading::SynchSafePointer<void> &>(blueprintHandle))
    {
        StringMap<int> &inner = const_cast<StringMap<int> &>(
            targets.GetValueOrDefault(reinterpret_cast<const TargetMap::ConstCursor &>(cur)).second);
        StringMap<int>::Cursor innerCur = inner.FUN_004C5BF0(reinterpret_cast<const std::wstring &>(name));
        if (innerCur.second)
        {
            return reinterpret_cast<ObjectNodeBlueprint *>(
                inner.GetValueOrDefault(reinterpret_cast<const StringMap<int>::ConstCursor &>(innerCur)));
        }
        ObjectNodeBlueprint *node = bh.Get()->FindNodeByName(name);
        inner.Insert(reinterpret_cast<const std::wstring &>(name), reinterpret_cast<int>(node));
        return node;
    }
    return bh.Get()->FindNodeByName(name);
}

// From src/Rendering/0x0056EB00_GraphicsStructures_Morph_Morph.cpp
// FUNCTION: 0x0056EB00
GraphicsStructures::Morph::Morph(void *manager)
    : name(), nodes(NodeInfo()), manager(manager), unk90(0), unkA0(0),
      targets(std::pair<Multithreading::SynchSafePointer<void>, StringMap<int> >())
{
}

// From src/Rendering/0x00571B30_GraphicsStructures_Morph_HasNode.cpp
// FUNCTION: 0x00571B30
bool GraphicsStructures::Morph::HasNode(const std::wstring *name)
{
    return nodes.HasKey(*name);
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
