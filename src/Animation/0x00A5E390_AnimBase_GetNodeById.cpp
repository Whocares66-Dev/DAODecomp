#include <Multithreading/ScopedLock.h>
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)

namespace std {


template<class K, class V>
struct map {
    struct node {
        int pad0[10];
        V value;
    };

    struct iterator {
        map* container;
        node* ptr;
    };

    iterator* find(iterator* out, const K& key);

    int unk0;
    node* head;
    int pad8[8];
};
}

namespace ECBase {


template<class T>
struct ECDynArray {
    int unk0;
    T* volatile first;
    T* last;
    T* end;
    static T s_default;

    __forceinline unsigned size() const {
        unsigned count = 0;
        T* begin = first;
        if (begin)
            count = last - begin;
        return count;
    }

    __forceinline T& operator[](unsigned index) {
        return index < size() ? first[index] : s_default;
    }
};
}

void __cdecl _invalid_parameter_noinfo();

template<class T>
struct WStringMap {
    typedef std::map<ECBase::ECString, T> MapType;
    typedef typename MapType::iterator Iterator;

    MapType map;
    T defaultValue;

    __forceinline T& Get(const ECBase::ECString& key, Iterator& current, Iterator& last) {
        Iterator* found = map.find(&current, key);
        MapType* container = found->container;
        typename MapType::node* node = found->ptr;
        last.ptr = map.head;
        if (!container || container != &map)
            _invalid_parameter_noinfo();

        if (node != last.ptr) {
            if (!container)
                _invalid_parameter_noinfo();
            if (node == container->head)
                _invalid_parameter_noinfo();
            return node->value;
        }
        return defaultValue;
    }
};

class AnimNode;

template<class K, class V>
struct Map {
    V& FindValue(const K& key);
};

typedef Map<int, AnimNode*> NodeMap;

struct TreeRecord {
    NodeMap* nodes;
};

class AnimBase {
public:
    AnimNode* GetNodeById(unsigned int id);

    char pad0[0x38];
    WStringMap<TreeRecord*> treeRecords;
    ECBase::ECDynArray<ECBase::ECString> treeNames;
    char pad74[0xf4 - 0x74];
    Multithreading::Mutex mutex;
};

// FUNCTION: 0x00A5E390
AnimNode* AnimBase::GetNodeById(unsigned int id)
{
    typedef WStringMap<TreeRecord*>::Iterator Iterator;
    struct {
        union {
            int key;
            AnimNode* node;
        };
        Iterator last;
    } lookup;

    lookup.node = 0;
    if (id == 0)
        return 0;

    {
        struct LockedIterator {
            Multithreading::ScopedLock lock;
            Iterator current;

            __forceinline LockedIterator(Multithreading::Mutex& mutex) : lock(&mutex, true) {}
        } search(mutex);

        for (unsigned i = 0; i < treeNames.size(); ++i) {
            TreeRecord* record = treeRecords.Get(treeNames[i], search.current, lookup.last);
            NodeMap* nodes;
            if (record && (nodes = record->nodes) != 0) {
                lookup.key = id;
                lookup.node = nodes->FindValue(lookup.key);
                if (lookup.node)
                    break;
            }
        }
    }
    return lookup.node;
}
