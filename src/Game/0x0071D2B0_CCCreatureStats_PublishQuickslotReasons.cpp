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
    int unk20[(0x64-0x20)/4];
    int reason;
    unsigned char perceptionFlag;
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

    __forceinline void First(Iterator& cursor) const {
        if (map.empty()) cursor.valid = false;
        else { cursor.it = map.begin(); cursor.valid = true; }
    }
    __forceinline void Next(Iterator& cursor) const {
        if (cursor.valid) {
            ++cursor.it;
            if (cursor.it == map.end()) cursor.valid = false;
        }
    }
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
    void SetInstanceError(int abilityId, int errorStrRef, void* itemTag);
};
class CCCreatureStats {
public:
    char pad0[0x1b4];
    CreatureAbilities* creatureAbilities;
    void RefreshQuickslotUsable(unsigned char all);
    void PublishQuickslotReasons();
};

// FUNCTION: 0x0071D2B0
void CCCreatureStats::PublishQuickslotReasons() {
    Map<int, QuickslotEntry*>& bar = creatureAbilities->quickbars[creatureAbilities->activeQuickbar];
    Map<int, QuickslotEntry*>::Iterator cursor;
    bar.First(cursor);
    while (cursor.valid) {
        QuickslotEntry* entry = bar.Value(cursor);
        if (entry && entry->perceptionFlag) { RefreshQuickslotUsable(1); break; }
        bar.Next(cursor);
    }
    bar.First(cursor);
    while (cursor.valid) {
        QuickslotEntry* entry = bar.Value(cursor);
        if (entry) creatureAbilities->SetInstanceError(entry->abilityId, entry->reason, &entry->itemTag);
        bar.Next(cursor);
    }
}
