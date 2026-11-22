#include "std/_Tree/const_iterator.h"
extern "C" void __cdecl _invalid_parameter_noinfo();

namespace std {
template<class T> struct vector {
    int proxy;
    T* first;
    T* last;
    T* end;
    __forceinline unsigned size() const { return first == 0 ? 0 : unsigned(last - first); }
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
class Object;
class CrustHookMap {
public:
    typedef std::vector<void*> NodeList;
    typedef Core::Map<unsigned, NodeList*> Hooks;
    Hooks hooks;
    Object* followedObject;
    bool HasSameNodeCounts(const CrustHookMap& otherMap) const;
};
}

// FUNCTION: 0x00562E50
bool GraphicsStructures::CrustHookMap::HasSameNodeCounts(const CrustHookMap& otherMap) const
{
    bool same = true;
    Hooks::Iterator i;
    std::map<unsigned, NodeList*>::const_iterator first, second;
    for (hooks.Begin(i); i.valid; hooks.Next(i)) {
        unsigned key = hooks.Key(i);
        NodeList* nodes = hooks.FindValue(key, first);
        NodeList* otherNodes = otherMap.hooks.FindValue(key, second);
        if (nodes && otherNodes && nodes->size() != otherNodes->size())
        {
            same = false;
            break;
        }
    }
    return same;
}
