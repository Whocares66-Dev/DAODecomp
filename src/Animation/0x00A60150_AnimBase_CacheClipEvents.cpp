#include <map>
#include "AnimBase/ClipEventsEntry.h"

template<class K, class V> class Map : public std::map<K, V> {
public:
    __declspec(noalias) V& FindValue(const K& key);
};

namespace AnimBase {
    typedef Map<int, ClipEventsEntry*> ClipEventMap;
    bool __stdcall CacheClipEvents(ClipEventMap* cache, const ECBase::ECString& clip, unsigned int hash);
}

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
            if (entry->resource.resource != 0) {
                std::pair<const int, ClipEventsEntry*> item(id, entry);
                ok = cache->insert(item).second;
            } else {
                delete entry;
            }
        }
    }
    return ok;
}
