#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
struct RefObj { int pad0[3]; int refs; unsigned hash; void FUN_009802B0(); };
struct RefPtr {
    RefObj* obj;
    __forceinline RefPtr(const RefPtr& other) : obj(other.obj) { ++obj->refs; }
    __forceinline RefPtr& operator=(const RefPtr& other) {
        RefObj* incoming = other.obj; ++incoming->refs;
        RefObj* old = obj; if (--old->refs == 0) old->FUN_009802B0();
        obj = incoming; return *this;
    }
};
struct Pair { const RefPtr* obj; const unsigned* value; };
struct PairData {
    RefPtr key; unsigned value;
    __forceinline PairData(const PairData& other) : key(other.key) { unsigned v = other.value; _ReadWriteBarrier(); value = v; }
    __forceinline PairData& operator=(const Pair& pair) { key = *pair.obj; value = *pair.value; return *this; }
};
struct Entry { unsigned next; PairData data; __forceinline Entry(const Entry& other) : next(other.next), data(other.data) {} };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Owner { Table* table; void FUN_00953890(unsigned); void FUN_00955C70(Pair*, unsigned); };
// Inserts a pair into the hash table, relocating an occupied entry when needed.
// FUNCTION: 0x00955C70
void Owner::FUN_00955C70(Pair* pair, unsigned hash) {
    volatile int unused = 0;
    if (!table) FUN_00953890(8);
    else if (table->count * 5 > (table->mask + 1) * 4) FUN_00953890((table->mask + 1) * 2);
    Table* current = table;
    _ReadWriteBarrier();
    unsigned index = *(volatile unsigned*)&hash;
    index &= current->mask;
    ++current->count;
    Table* data = table;
    Entry* entry = &data->entries[index];
    unsigned state = *(volatile unsigned*)&entry->next; if (state == 0xfffffffe) {
        RefObj* obj = pair->obj->obj;
        ++obj->refs;
        unsigned value = *pair->value;
        *(volatile unsigned*)&entry->next = 0xffffffff;
        entry->data.key.obj = obj;
        ++obj->refs;
        entry->data.value = value;
        if (--obj->refs == 0) obj->FUN_009802B0();
    } else {
        unsigned mask = data->mask;
        unsigned freeIndex = index;
        do { freeIndex = (freeIndex + 1) & mask; } while (data->entries[freeIndex].next != 0xfffffffe);
        Entry* freeEntry = &data->entries[freeIndex];
        unsigned home = entry->data.key.obj->hash & mask;
        if (home == index) {
            new (freeEntry) Entry(*entry);
            entry->data = *pair;
            *(volatile unsigned*)&entry->next = freeIndex;
        } else {
            Entry* prev = &data->entries[home];
            while (prev->next != index) prev = &data->entries[prev->next];
            new (freeEntry) Entry(*entry);
            prev->next = freeIndex;
            entry->data = *pair;
            *(volatile unsigned*)&entry->next = 0xffffffff;
        }
    }
}



