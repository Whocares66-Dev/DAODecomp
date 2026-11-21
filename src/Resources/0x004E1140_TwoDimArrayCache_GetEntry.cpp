extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct MapInsertResult {
    int a;
    int b;
    int c;
};

template<class V> struct EntryKeyPair {
    unsigned int key;
    V entry;
};

namespace std {
template<class K, class V> struct map {
    int pad[3];
    V* find_or_default(const K* key);
    void FUN_004E07B0(unsigned int value);
    MapInsertResult FUN_004E0050(const EntryKeyPair<V>* p);
};
}

namespace std {
template<class T> struct list {
    int pad[4];
    T& front();
    void push_back(const T& v);
};
}
namespace Core {
template<class T> class ListQueue : public std::list<T> {
public:
    unsigned int GetDword_0x8();
    T PopFront();
};

}

class TwoDimArrayCache {
public:
    class Entry {
    public:
        virtual ~Entry();
        virtual void Load();
        unsigned int key;
        unsigned int referenceCount;
        void Reset();
        __forceinline unsigned int GetReferenceCount() const { return referenceCount; }
    };
    virtual Entry* CreateEntry() = 0;
    virtual ~TwoDimArrayCache();
    unsigned int entryLimit;
    Core::ListQueue<Entry*> entryList;
    std::map<unsigned int, Entry*> entryMap;
    void* GetEntry(volatile unsigned int key);
};

void TwoDimArrayCache::Entry::Reset() { key = 0; referenceCount = 0; }

// FUNCTION: 0x004E1140
void* TwoDimArrayCache::GetEntry(volatile unsigned int key)
{
    std::map<unsigned int, Entry*>& m = entryMap;
    Entry** slot = m.find_or_default((const unsigned int*)&key);
    if (*slot != 0) {
        return *slot;
    }

    Entry* e;
    union { Entry* local; EntryKeyPair<Entry*> p; } temp;
    if (entryList.GetDword_0x8() >= entryLimit &&
        entryList.front()->GetReferenceCount() <= 0) {
        e = (Entry*)entryList.PopFront();
        temp.local = e;
        m.FUN_004E07B0((unsigned int)&e->key);
    } else {
        e = CreateEntry();
        temp.local = e;
    }
    e->Reset();
    unsigned int k = key;
    e->key = k;
    _ReadWriteBarrier();
    e->Load();
    {

        entryList.push_back(temp.local);
    }
    {
        temp.p.key = k;
        temp.p.entry = e;
        m.FUN_004E0050(&temp.p);
    }
    return e;
}



