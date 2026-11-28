#include <Multithreading/ScopedLock.h>
#include "ECBase/ECString.h" // verified class header (tools/adopt.py)

void __cdecl _invalid_parameter_noinfo();

namespace std
{
template <class K, class V> struct map
{
    struct Node
    {
        Node *left;
        Node *parent;
        Node *right;
        K key;
        V mapped;
    };

    struct iterator
    {
        map *owner;
        Node *node;

        __forceinline V &value() const
        {
            if (!owner)
                _invalid_parameter_noinfo();
            if (node == owner->head)
                _invalid_parameter_noinfo();
            return node->mapped;
        }
    };

    int unk0;
    Node *head;
    unsigned size;
    iterator *find(iterator *out, const K &key);
};
} // namespace std

namespace ECBase
{
template <class T> struct ECDynArray
{
    int unk0;
    T *first;
    T *last;
    T *end;
    static T s_default;

    __forceinline unsigned size() const
    {
        if (!first)
            return 0;
        unsigned count = last - first;
        return count;
    }

    __forceinline const T &at(unsigned index) const
    {
        if (!first || index >= size())
            return s_default;
        T *const volatile &begin = first;
        return begin[index];
    }
};
} // namespace ECBase

template <class V> struct WStringMap
{
    typedef std::map<ECBase::PoolString, V> MapType;
    typedef typename MapType::iterator Iterator;
    MapType map;
    ECBase::PoolString name;
    V defaultValue;

    __forceinline V &Find(const ECBase::ECString &key, Iterator &last, Iterator &found)
    {
        Iterator it = *map.find(&found, key.textref());
        last.node = map.head;
        if (!it.owner || it.owner != &map)
            _invalid_parameter_noinfo();
        if (it.node != last.node)
            return it.value();
        return defaultValue;
    }
};

template <class K, class V> class Map
{
  public:
    V &FindValue(const K &key);
};

class AnimClip;

class AnimBase
{
  public:
    class ClipEventsEntry;
    struct TreeRecord
    {
        Map<int, AnimClip *> *gadCache;
        Map<int, ClipEventsEntry *> *eventsCache;
    };

    char pad0[0x38];
    WStringMap<void *> treeRecords;
    ECBase::ECDynArray<ECBase::ECString> treeNames;
    char pad74[0xF4 - 0x74];
    Multithreading::Mutex mutex;

    ClipEventsEntry *FindNodeByAnimationId(unsigned animId);
};

// FUNCTION: 0x00A5E500
AnimBase::ClipEventsEntry *AnimBase::FindNodeByAnimationId(unsigned animId)
{
    typedef WStringMap<void *>::Iterator Iterator;
    struct Search
    {
        union {
            int key;
            ClipEventsEntry *entry;
        };
        Iterator last;
    } lookup;
    lookup.entry = 0;
    if (!animId)
        return lookup.entry;

    {
        struct LockedRecords
        {
            Multithreading::ScopedLock lock;
            Iterator found;

            __forceinline LockedRecords(Multithreading::Mutex &mutex) : lock(&mutex, true)
            {
            }
        } records(mutex);

        for (unsigned i = 0; i < treeNames.size(); ++i)
        {
            TreeRecord *record =
                static_cast<TreeRecord *>(treeRecords.Find(treeNames.at(i), lookup.last, records.found));
            if (!record)
                continue;
            Map<int, ClipEventsEntry *> *cache = record->eventsCache;
            if (cache)
            {
                lookup.key = static_cast<int>(animId);
                lookup.entry = cache->FindValue(lookup.key);
                if (lookup.entry)
                    break;
            }
        }
    }
    return lookup.entry;
}
