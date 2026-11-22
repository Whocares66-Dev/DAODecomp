#include <math.h>

struct Source;

struct Argument {
    int kind;
    Source* source;
};

struct Entry {
    int next;
    unsigned hash;
    Argument value;
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

struct HashTable {
    Table* table;

    void FUN_0090BA30(unsigned size);
    void FUN_00933BA0();
    void FUN_0090B500(const Argument* value, unsigned hash);
    int FUN_0090B1A0(Argument* value) throw();
    __forceinline void Transfer(Entry& entry) {
        if (entry.next != -2) {
            int hash = FUN_0090B1A0(&entry.value);
            FUN_0090B500(&entry.value, hash);
            entry.next = -2;
        }
    }
    __forceinline void Rehash(HashTable& result);
};

__forceinline void HashTable::Rehash(HashTable& result)
{
    if (table) {
        unsigned mask = table->mask;
        for (unsigned index = 0; index <= mask; ++index) {
            Entry* entry = &table->entries[index];
            result.Transfer(*entry);
        }
        GMemory::Free(table);
    }
}

// Resizes the hash table and reinserts its occupied entries.
// FUNCTION: 0x0090BA30
void HashTable::FUN_0090BA30(unsigned size)
{
    if (size <= 0) {
        FUN_00933BA0();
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

    HashTable result;
    result.table = 0;
    result.table = (Table*)GMemory::Alloc(sizeof(Entry) * capacity + 8);
    result.table->count = 0;
    result.table->mask = capacity - 1;
    for (int i = 0; i < capacity; ++i)
        result.table->entries[i].next = -2;

    Rehash(result);
    table = result.table;
}

