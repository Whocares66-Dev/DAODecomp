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
class map : public _Tree<_Tmap_traits<K, V, less<K>, allocator<pair<const K, V> >, false> > {};
}

namespace ECBase {
struct ECString {
    int pad0[5];
    unsigned length;
    unsigned capacity;
    bool operator==(const ECString& other);
};
}
struct QuickslotEntry {
    int abilityId;
    ECBase::ECString itemTag;
};

template<class K, class V>
class Map {
public:
    std::map<K, V> map;
    K defaultKey;
    V defaultValue;

    struct Iterator {
        typename std::map<K, V>::const_iterator it;
        bool valid;
    };

    __forceinline const V& Value(const Iterator& cursor) const {
        if (cursor.valid) return cursor.it->second;
        return defaultValue;
    }
};

class CreatureAbilities {
public:
    char pad0[0x14C];
    Map<int, QuickslotEntry*> quickbars[5];
    int activeQuickbar;
    bool HasQuickslotFor(int abilityId, ECBase::ECString* itemTag);
};

// FUNCTION: 0x0062ACA0
bool CreatureAbilities::HasQuickslotFor(int abilityId, ECBase::ECString* itemTag)
{
    Map<int, QuickslotEntry*>& bar = quickbars[activeQuickbar];
    Map<int, QuickslotEntry*>::Iterator cursor;
    if (!bar.map.empty()) {
        cursor.it = bar.map.begin();
        cursor.valid = true;
        do {
            QuickslotEntry* entry = bar.Value(cursor);
            if (entry && entry->abilityId == abilityId &&
                (!itemTag || !itemTag->length || *itemTag == entry->itemTag))
                return true;
            if (!cursor.valid) break;
            ++cursor.it;
            if (cursor.it == bar.map.end()) break;
        } while (cursor.valid);
    }
    return false;
}
