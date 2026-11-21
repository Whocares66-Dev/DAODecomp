#include <intrin.h>
#include <new>
#pragma intrinsic(_ReadWriteBarrier)

struct RefObj {
    int pad0[3];
    int refs;
    unsigned hash;
    void FUN_009802B0();
};

struct RefPtr {
    RefObj* obj;

    __forceinline RefPtr(const RefPtr& other) : obj(other.obj) {
        ++obj->refs;
    }

    __forceinline RefPtr& operator=(const RefPtr& other) {
        RefObj* incoming = other.obj;
        ++incoming->refs;
        RefObj* old = obj;
        if (--old->refs == 0)
            old->FUN_009802B0();
        obj = incoming;
        return *this;
    }
};

struct Pair {
    RefPtr key;
    unsigned value;

    __forceinline Pair(const RefPtr& k, const unsigned& v) : key(k), value(v) {}
    __forceinline Pair(const Pair& other) : key(other.key) {
        unsigned v = other.value;
        _ReadWriteBarrier();
        value = v;
    }
};

struct Entry {
    unsigned next;
    Pair data;

    __forceinline Entry(const Entry& other) : next(other.next), data(other.data) {}
    __forceinline Entry(const Pair& pair) : next(-1), data(pair.key, pair.value) {}
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct Owner {
    Table* table;
    void FUN_00953890(unsigned size);
    void FUN_00955160(const Pair& pair, unsigned hash);
};

// Inserts a key and value into the hash table, moving an occupied entry and repairing its chain.
// FUNCTION: 0x00955160
void Owner::FUN_00955160(const Pair& pair, unsigned hash) {
    Table* t = table;
    if (!t) {
        FUN_00953890(8);
    } else if (t->count * 5 > t->mask * 4 + 4) {
        FUN_00953890((volatile unsigned&)t->mask * 2 + 2);
    }

    t = (Table* volatile&)table;
    unsigned index = (volatile unsigned&)hash;
    _ReadWriteBarrier();
    index &= t->mask;
    ++t->count;

    t = table;
    Entry* e = &t->entries[index];
    unsigned next = e->next;
    _ReadWriteBarrier();
    if (next == 0xfffffffe) {
        e->Entry::Entry(pair);
        return;
    }

    unsigned mask = t->mask;
    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);

    Entry* freeEntry = &t->entries[freeIndex];
    unsigned home = e->data.key.obj->hash & mask;
    if (home == index) {
        new (freeEntry) Entry(*e);
        e->data = pair;
        e->next = freeIndex;
    } else {
        Entry* prev = &t->entries[home];
        while (prev->next != index)
            prev = &t->entries[prev->next];
        new (freeEntry) Entry(*e);
        prev->next = freeIndex;
        e->data = pair;
        e->next = 0xffffffff;
    }
}
