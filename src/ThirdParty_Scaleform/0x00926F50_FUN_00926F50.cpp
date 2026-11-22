#include <math.h>
#include <stddef.h>
#include <windows.h>
#include "GRefCountBaseImpl.h"  // verified class header (tools/adopt.py)

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

typedef void (__fastcall *RefCountCallback)(GRefCountBaseImpl*, int);
__forceinline void Release(GRefCountBaseImpl* value)
{
    reinterpret_cast<RefCountCallback*>(value->unk8)[1](value, 0);
}

struct GStringData {
    unsigned length;
    int unk4;
    LONG refCount;
    unsigned char text[1];
};

struct KeyValue {
    GStringData* key;
    GRefCountBaseImpl* value;
};

struct Entry {
    int next;
    KeyValue data;
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

struct HashTable {
    Table* table;
    void FUN_00927E00(const KeyValue* pair, unsigned hash);
    void FUN_00926F50(unsigned size);
};

unsigned __stdcall FUN_0090F100(const unsigned char* text, unsigned length, unsigned initial);
void __fastcall FUN_00926310(Table** table);

// Resizes the hash table and rehashes each occupied entry using its case-insensitive string key.
// FUNCTION: 0x00926F50
void HashTable::FUN_00926F50(unsigned size)
{
    if (size <= 0) {
        FUN_00926310(&table);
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
    replacement.table = (Table*)GMemory::Alloc(capacity * sizeof(Entry) + offsetof(Table, entries));
    replacement.table->count = 0;
    replacement.table->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i)
        replacement.table->entries[i].next = -2;

    if (table) {
        unsigned mask = table->mask;
        for (unsigned i = 0; i <= mask; ++i) {
            Entry* entry = &table->entries[i];
            if (entry->next != -2) {
                KeyValue* pair = &entry->data;
                GStringData* key = pair->key;
                unsigned length = key->length & 0x7fffffff;
                const unsigned char* __restrict text = key->text;
                unsigned hash = FUN_0090F100(text, length, 0x1505);
                replacement.FUN_00927E00(pair, hash);

                if (pair->value)
                    Release(pair->value);
                key = pair->key;
                if (InterlockedExchangeAdd(&key->refCount, -1) - 1 == 0)
                    GMemory::Free(key);
                entry->next = -2;
            }
        }
        GMemory::Free(table);
    }
    table = replacement.table;
    replacement.table = 0;
    FUN_00926310(&replacement.table);
}
