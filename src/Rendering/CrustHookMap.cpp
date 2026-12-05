#include "GraphicsStructures/CrustHookMap.h"
#include <vector>
#include <intrin.h>
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/NodeAttachDependency.h"
#include "GraphicsStructures/Dependency.h"

namespace
{
// find(key)'s value or the map's default, inline here (std::map::find out of
// line, 0x007F4F60)
template <class K, class V>
__forceinline const V &FindOrDefault(const Map<K, V> &map, const K &key,
                                     typename Map<K, V>::Tree::const_iterator &found)
{
    found = map.entries.find(key);
    if (found != map.entries.end())
        return found->second;
    return map.defaultValue;
}

} // namespace
// From src/Rendering/0x00562E00_GraphicsStructures_CrustHookMap_FindSlot.cpp
// FUNCTION: 0x00562E00
void **GraphicsStructures::CrustHookMap::FindSlot(unsigned int hookId)
{
    return reinterpret_cast<void **>(&hooks.FindValue(hookId));
}

// From
// src/Rendering/0x00562E10_GraphicsStructures_CrustHookMap_GetNodeCount.cpp
// FUNCTION: 0x00562E10
unsigned int GraphicsStructures::CrustHookMap::GetNodeCount(unsigned int hookId)
{
    unsigned int count = 0;
    NodeList *nodes = hooks.FindValue(hookId);
    if (nodes != 0)
        count = nodes->size();
    return count;
}

// FUNCTION: 0x00562E50
bool GraphicsStructures::CrustHookMap::HasSameNodeCounts(const CrustHookMap &otherMap) const
{
    bool same = true;
    Hooks::Iterator i;
    Hooks::Tree::const_iterator first, second;
    for (hooks.Begin(i); i.valid; hooks.Next(i))
    {
        unsigned key = hooks.Key(i);
        NodeList *nodes = FindOrDefault(hooks, key, first);
        NodeList *otherNodes = FindOrDefault(otherMap.hooks, key, second);
        if (nodes && otherNodes && nodes->size() != otherNodes->size())
        {
            same = false;
            break;
        }
    }
    return same;
}

// From
// src/Rendering/0x00562FE0_GraphicsStructures_CrustHookMap_AttachObject.cpp
// FUNCTION: 0x00562FE0
bool GraphicsStructures::CrustHookMap::AttachObject(Object *childObject)
{
    CrustHookMap *otherMap = childObject->GetCrustMap();
    if (!HasSameNodeCounts(*otherMap))
        return false;
    followedObject = childObject;
    unsigned int hookCount = hooks.entries.size();
    Hooks::Iterator i;
    Hooks::Tree::const_iterator first, second;
    if (hookCount)
    {
        i.it = hooks.entries.begin();
        i.valid = true;
    }
    else
        i.valid = false;
    for (; i.valid; hooks.Next(i))
    {
        unsigned int key = hooks.Key(i);
        NodeList *otherNodes = FindOrDefault(otherMap->hooks, key, first);
        NodeList *nodes = FindOrDefault(hooks, key, second);
        if (otherNodes && nodes)
        {
            key = nodes->size();
            _ReadWriteBarrier();
            for (unsigned int j = 0; j < key; ++j)
            {
                ObjectNodeCrust *local = (*nodes)[j];
                ObjectNodeCrust *target = (*otherNodes)[j];
                Dependency *dep = new NodeAttachDependency(local);
                dep->Initialize(childObject, target, static_cast<const ECBase::ECString *>(target->GetName()));
                local->SetAttachDependency(dep);
            }
        }
    }
    return true;
}

// From
// src/Rendering/0x00563270_GraphicsStructures_CrustHookMap_DetachObject.cpp
// FUNCTION: 0x00563270
void GraphicsStructures::CrustHookMap::DetachObject(Object *childObject)
{
    if (followedObject)
    {
        if (followedObject == childObject)
        {
            Hooks::Iterator it;
            hooks.Begin(it);
            if (it.valid)
            {
                do
                {
                    unsigned int key = hooks.Key(it);
                    NodeList *list = hooks.FindValue(key);
                    unsigned int count = list->size();
                    for (unsigned int i = 0; i < count; ++i)
                    {
                        ObjectNodeCrust *node = (*list)[i];
                        Dependency *dep = reinterpret_cast<Dependency *>(node->GetAttachDependency());
                        if (dep)
                        {
                            if (dep->targetNode)
                                followedObject->RemoveDependent(dep);
                            node->DeleteAttachDependency();
                        }
                    }
                    hooks.Next(it);
                } while (it.valid);
            }
        }
        followedObject = 0;
    }
}

typedef GraphicsStructures::CrustHookMap::Hooks::Tree NodeMap;

namespace
{
struct DetachScope
{
    explicit DetachScope(GraphicsStructures::CrustHookMap *map) : owner(map)
    {
    }

    ~DetachScope()
    {
        owner = 0;
    }

    GraphicsStructures::CrustHookMap *owner;
};

} // namespace
// From src/Rendering/0x005633C0_GraphicsStructures_CrustHookMap_Tidy.cpp
// FUNCTION: 0x005633C0
void GraphicsStructures::CrustHookMap::Tidy()
{
    {
        DetachScope scope(this);
        if (followedObject)
            DetachObject(followedObject);
        hooks.ClearMapOfOwnedVectors();
    }
    hooks.entries.~NodeMap();
}

typedef NodeMap::_Mybase NodeTree;

template __declspec(noinline) void NodeTree::_Erase(NodeTree::_Nodeptr);

// From src/Rendering/0x00563450_GraphicsStructures_CrustHookMap_AddNode.cpp
// FUNCTION: 0x00563450
void GraphicsStructures::CrustHookMap::AddNode(void *node)
{
    int hookId = ((ObjectNodeCrust *)node)->GetHookID();
    NodeList *nodes = hooks.FindValue(hookId);
    if (nodes == 0)
    {
        nodes = new NodeList(0);
        hooks.entries.insert(Hooks::Tree::value_type(hookId, nodes));
    }
    nodes->push_back(reinterpret_cast<ObjectNodeCrust *&>(node));
}

template <> inline __declspec(noinline) void GraphicsStructures::CrustHookMap::Hooks::ClearMapOfOwnedVectors()
{
    for (Tree::iterator it = entries.begin(); it != entries.end(); ++it)
    {
        delete it->second;
    }
    entries.clear();
}
