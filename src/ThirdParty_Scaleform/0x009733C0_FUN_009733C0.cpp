#include <math.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

struct Key {
    unsigned a, b;
};

struct Value {
    unsigned a, b, c, d;
};

struct KeyValue {
    Key key;
    Value value;
};

struct Entry {
    int next;
    KeyValue pair;
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

struct HashTable {
    Table* table;
    void FUN_009733C0(unsigned size);
    void FUN_00973AA0(const KeyValue& pair, unsigned hash);
};

void __fastcall FUN_00972C10(HashTable*);

__forceinline unsigned GetHash(const Key& key)
{
    return (key.a >> 6) ^ key.b ^ key.a;
}

// Resizes the hash table and reinserts each occupied key-value pair.
// FUNCTION: 0x009733C0
void HashTable::FUN_009733C0(unsigned size)
{
    if (size <= 0) {
        FUN_00972C10(this);
        return;
    }

    unsigned capacity;
    if (size < 8) {
        capacity = 8;
    } else {
        float exponent = (float)log((float)(size - 1));
        exponent = (float)(exponent / 0.6931471824645996);
        exponent = (float)(exponent + 1.0);
        capacity = 1u << (unsigned)exponent;
    }

    HashTable replacement;
    replacement.table = 0;
    replacement.table = (Table*)GMemory::Alloc(8 + capacity * sizeof(Entry));
    replacement.table->count = 0;
    replacement.table->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i)
        replacement.table->entries[i].next = -2;

    if (table) {
        unsigned mask = table->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &table->entries[i];
            if (entry->next != -2) {
                replacement.FUN_00973AA0(entry->pair, GetHash(entry->pair.key));
                entry->next = -2;
            }
        }
        GMemory::Free(table);
    }
    table = replacement.table;
}

