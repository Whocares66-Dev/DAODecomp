#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
#include <new>
#include <string.h>

struct Key {
    unsigned a, b;
};

struct Value {
    unsigned a, b, c, d;

    __forceinline Value(const Value& other) { *this = other; }
};

struct KeyValue {
    Key key;
    Value value;
};

struct Entry {
    unsigned next;
    KeyValue pair;

    __forceinline Entry(const Entry& other)
        : next(other.next), pair(other.pair) {}
};

struct Table {
    unsigned count;
    int mask;
    Entry entries[1];
};

class HashTable {
public:
    Table* table;

    void FUN_009733C0(unsigned size);
    void FUN_00973AA0(const KeyValue& data, unsigned hash);
};

__forceinline unsigned GetHash(const Key& key)
{
    return (key.a >> 6) ^ key.b ^ key.a;
}

// Inserts a key-value pair into a chained hash table, relocating collisions.
// FUNCTION: 0x00973AA0
void HashTable::FUN_00973AA0(const KeyValue& data, unsigned hash)
{
    if (!table) {
        FUN_009733C0(8);
    } else if (table->count * 5 > (unsigned)table->mask * 4 + 4) {
        FUN_009733C0((unsigned)table->mask * 2 + 2);
    }

    Table* current = table;
    unsigned index = (volatile unsigned&)hash;
    index &= current->mask;
    ++current->count;
    Table* t = table;
    Entry* entry = &t->entries[index];
    if (entry->next == 0xfffffffe) {
        entry->next = 0xffffffff;
        memcpy(&entry->pair.key, &data.key, sizeof(Key));
        memcpy(&entry->pair.value, &data.value, sizeof(Value));
        return;
    }

    unsigned freeIndex = index;
    do {
        freeIndex = (freeIndex + 1) & t->mask;
    } while (t->entries[freeIndex].next != 0xfffffffe);
    Entry* freeEntry = &t->entries[freeIndex];

    if ((GetHash(entry->pair.key) & t->mask) == index) {
        new (freeEntry) Entry(*entry);
        entry->pair = data;
        entry->next = freeIndex;
    } else {
        unsigned home = GetHash(entry->pair.key) & t->mask;
        Entry* prev = &t->entries[home];
        while (prev->next != index) {
            prev = &t->entries[prev->next];
        }
        new (freeEntry) Entry(*entry);
        prev->next = freeIndex;
        entry->pair = data;
        entry->next = 0xffffffff;
    }
}
