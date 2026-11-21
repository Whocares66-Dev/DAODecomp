#include <xtree>

namespace std {
template<class K, class V, class Compare, class Alloc, bool Multi>
class _Tmap_traits : public _Container_base {
public:
    typedef K key_type;
    typedef pair<const K, V> value_type;
    typedef Compare key_compare;
    class value_compare;
    typedef Alloc allocator_type;
    typedef value_type* _ITptr;
    typedef value_type& _IReft;
    enum { _Multi = Multi };
    Compare comp;
};

template<class K, class V>
class map : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> > {
public:
    V& operator[](const K& key);
};
}


template<class K, class V>
class Map {
public:
    std::map<K, V> entries;
    K defaultKey;
    V defaultValue;
    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };
    __forceinline void Begin(Iterator& i) const {
        if (!entries.empty()) {
            i.it = entries.begin();
            i.valid = true;
        } else {
            i.valid = false;
        }
    }
    __forceinline const K& Key(const Iterator& i) const {
        return i.valid ? i.it->first : defaultKey;
    }
    __forceinline void Next(Iterator& i) const {
        if (i.valid) {
            ++i.it;
            if (i.it == entries.end()) i.valid = false;
        }
    }
};

class CameraRig {
public:
    char pad0[0xA8];
    Map<unsigned int, float> nearFadeTargets;
    void SetNearFadeTarget(float target, unsigned int objectId);
};

// FUNCTION: 0x006C3C80
void CameraRig::SetNearFadeTarget(float target, unsigned int objectId)
{
    if (objectId != ~0u) {
        nearFadeTargets.entries[objectId] = target;
        return;
    }
    Map<unsigned int, float>::Iterator i;
    for (nearFadeTargets.Begin(i); i.valid; nearFadeTargets.Next(i)) {
        objectId = nearFadeTargets.Key(i);
        nearFadeTargets.entries[objectId] = target;
    }
}
