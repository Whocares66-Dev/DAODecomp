#include <intrin.h>
#include "GraphicsStructures/CrustHookMap.h"
#include "GraphicsStructures/ObjectNodeCrust.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/NodeAttachDependency.h"

namespace {
// find(key)'s value or the map's default, inline here (std::map::find out of line, 0x007F4F60)
template<class K, class V> __forceinline const V& FindOrDefault(const Map<K, V>& map, const K& key,
                                                                typename Map<K, V>::Tree::const_iterator& found)
{
    found = map.entries.find(key);
    if (found != map.entries.end()) return found->second;
    return map.defaultValue;
}
}

// FUNCTION: 0x00562FE0
bool GraphicsStructures::CrustHookMap::AttachObject(Object* childObject)
{
    CrustHookMap* otherMap = childObject->GetCrustMap();
    if (!HasSameNodeCounts(*otherMap)) return false;
    followedObject = childObject;
    unsigned int hookCount = hooks.entries.size();
    Hooks::Iterator i;
    Hooks::Tree::const_iterator first, second;
    if (hookCount) { i.it = hooks.entries.begin(); i.valid = true; } else i.valid = false;
    for (; i.valid; hooks.Next(i)) {
        unsigned int key = hooks.Key(i);
        NodeList* otherNodes = FindOrDefault(otherMap->hooks, key, first);
        NodeList* nodes = FindOrDefault(hooks, key, second);
        if (otherNodes && nodes) {
            key = nodes->size();
            _ReadWriteBarrier();
            for (unsigned int j = 0; j < key; ++j) {
                ObjectNodeCrust* local = (*nodes)[j];
                ObjectNodeCrust* target = (*otherNodes)[j];
                Dependency* dep = new NodeAttachDependency(local);
                dep->Initialize(childObject, target, static_cast<const ECBase::ECString*>(target->GetName()));
                local->SetAttachDependency(dep);
            }
        }
    }
    return true;
}
