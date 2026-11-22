#define wstring StandardWideString
#include "std/_Tree/const_iterator.h"
#include <vector>
#undef wstring
#include <intrin.h>
// Keep the dependency header's string type and its separate owner-bearing layout.
#define Object DependencyOwner
#define Dependency OwnerDependency
#define IMemoryFootprint OwnerMemoryFootprint
#include "GraphicsStructures/Dependency.h"
#undef IMemoryFootprint
#undef Dependency
#undef Object

// The node attachment uses offset 0x2C for the follower. Its header omits
// the out-of-line base constructor and initialization member.
#define ObjectNode AttachmentFollower
#define OnDetached() OnDetached(); Dependency(); void Initialize(void*, void*, const std::wstring*)
#define followerNode followerNode; __forceinline NodeAttachDependency(AttachmentFollower* follower) : followerNode(follower) {}
#include "GraphicsStructures/NodeAttachDependency.h"
#undef followerNode
#undef OnDetached
#undef ObjectNode

#define ObjectNode AttachmentNodeBase
#define IMemoryFootprint NodeMemoryFootprint
#include "GraphicsStructures/ObjectNodeCrust.h"
#undef IMemoryFootprint
#undef ObjectNode
namespace GraphicsStructures { class CrustHookMap; }
namespace Graphics {
class IBaseObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual GraphicsStructures::CrustHookMap* GetCrustMap();
};
}
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace ECBase {
template<class T> struct ECDynArray : std::vector<T> {
    static T s_default;
    __forceinline T& at(unsigned i) { return i < this->size() ? (*this)[i] : s_default; }
};
}
namespace Core {
template<class K, class V> class Map {
public:
    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i) const {
        if (entries.size()) {
            i.it = entries.begin();
            i.valid = true;
        } else {
            i.valid = false;
        }
    }
    __forceinline V const& Value(const Iterator& i) const {
        return i.valid ? i.it->second : defaultValue;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            i.it._Inc();
            if (i.it == entries.end()) i.valid = false;
        }
    }
    __forceinline const K& Key(const Iterator& i) const {
        return i.valid ? i.it->first : defaultKey;
    }
    __forceinline const V& FindValue(const K& key, typename std::map<K,V>::const_iterator& result) const {
        result = entries.find(key);
        if (result != entries.end()) return result->second;
        return defaultValue;
    }
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
};
}

namespace GraphicsStructures {
class CrustHookMap {
public:
    typedef ECBase::ECDynArray<ObjectNodeCrust*> NodeList;
    typedef Core::Map<unsigned, NodeList*> Hooks;
    Hooks hooks;
    Object* followedObject;
    bool HasSameNodeCounts(const CrustHookMap&) const;
    bool AttachObject(Object*);
};
}
// FUNCTION: 0x00562FE0
bool GraphicsStructures::CrustHookMap::AttachObject(Object* childObject)
{
    CrustHookMap* otherMap = ((Graphics::IBaseObject*)((char*)childObject + 8))->GetCrustMap();
    if (!HasSameNodeCounts(*otherMap)) return false;
    followedObject = childObject;
    unsigned hookCount = hooks.entries.size();
    Hooks::Iterator i;
    std::map<unsigned, NodeList*>::const_iterator first, second;
    if (hookCount) { i.it = hooks.entries.begin(); i.valid = true; } else i.valid = false;
    for (; i.valid; hooks.Next(i)) {
        unsigned key = hooks.Key(i);
        NodeList* otherNodes = otherMap->hooks.FindValue(key, first);
        NodeList* nodes = hooks.FindValue(key, second);
        if (otherNodes && nodes) {
            key = nodes->size();
            _ReadWriteBarrier();
            for (unsigned j = 0; j < key; ++j) {
                ObjectNodeCrust* local = nodes->at(j);
                ObjectNodeCrust* target = otherNodes->at(j);
                Dependency* dep = new NodeAttachDependency(reinterpret_cast<AttachmentFollower*>(local));
                dep->Initialize(childObject, target, (const std::wstring*)target->GetName());
                local->SetAttachDependency(dep);
            }
        }
    }
    return true;
}
