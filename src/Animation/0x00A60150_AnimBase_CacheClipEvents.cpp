namespace ECBase { class ECString; }
class Resource;
void* operator_new(unsigned int size);
void operator_delete(void* p);

// Supply the constructor from 0x00A385B0 and the game's allocation functions
// alongside the destructor until the shared header declares them.
#define ClipEventsEntry() ClipEventsEntry(); \
    ClipEventsEntry(const ECBase::ECString& clipName, unsigned int id); \
    static __forceinline void* operator new(unsigned int size) { return operator_new(size); } \
    static __forceinline void operator delete(void* p) { operator_delete(p); }
#include "AnimBase/ClipEventsEntry.h"
#undef ClipEventsEntry

namespace std {
template<class K, class V> struct pair {
    K first;
    V second;
};
template<class K, class V> class map {
public:
    struct iterator { const map* owner; void* node; };
    pair<iterator, bool> insert(const pair<const K, V>& value);
};
}

template<class K, class V> class Map : public std::map<K, V> {
public:
    __declspec(noalias) V& FindValue(const K& key);
};

void* operator_new(unsigned int size);
void operator_delete(void* p);

namespace AnimBase {
    typedef Map<int, ClipEventsEntry*> ClipEventMap;
    bool __stdcall CacheClipEvents(ClipEventMap* cache, const ECBase::ECString& clip, unsigned int hash);
}

__forceinline void* operator new(unsigned int size) { return operator_new(size); }
__forceinline void operator delete(void* p) { operator_delete(p); }

// FUNCTION: 0x00A60150
bool __stdcall AnimBase::CacheClipEvents(ClipEventMap* cache, const ECBase::ECString& clip, unsigned int hash)
{
    bool ok = false;
    const unsigned int id = hash;
    if (id != 0) {
        ClipEventsEntry* entry = cache->FindValue(static_cast<int>(id));
        if (entry == 0)
            entry = new ClipEventsEntry(clip, id);
        if (entry != 0) {
            if (*reinterpret_cast<Resource**>(entry->resource.storage) != 0) {
                std::pair<const int, ClipEventsEntry*> item = {id, entry};
                ok = cache->insert(item).second;
            } else {
                delete entry;
            }
        }
    }
    return ok;
}
