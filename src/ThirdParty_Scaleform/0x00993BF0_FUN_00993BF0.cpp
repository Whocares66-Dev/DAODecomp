#include <windows.h>
#include <math.h>
#include "GFxResource.h"  // verified class header (tools/adopt.py)

class GMemory {
public:
    static void* __stdcall Alloc(unsigned int size);
    static void __stdcall Free(void* ptr);
};



struct ScaleformWrapper {
    void FUN_0099ED30(int value);
};

struct RefTarget {
    int unk0;
    int unk4;
    long refCount;
};

struct Node {
    int refCount;
    ScaleformWrapper* unk04;
    int unk08;
    RefTarget* unk0C;
    int unk10;
    GFxResource* unk14;
    GFxResource* unk18;

    inline void Release() {
        if (--refCount == 0) {
            if (unk04)
                unk04->FUN_0099ED30((int)this);
            if (unk18)
                unk18->Release();
            if (unk14)
                unk14->Release();
            RefTarget* p = unk0C;
            if (InterlockedExchangeAdd(&p->refCount, -1) - 1 == 0)
                GMemory::Free(p);
            GMemory::Free(this);
        }
    }
};

struct Value {
    unsigned key;
    Node* ptr;
};

struct Entry {
    unsigned next;
    Value value;
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

void __fastcall FUN_00993AD0(Table** owner);

struct HashTable {
    Table* table;

    void FUN_00993BF0(unsigned capacity);
    int* FUN_009942A0(const Value& value, volatile unsigned hash);
};

// Resizes the hash table to at least the requested capacity and rehashes existing entries.
// FUNCTION: 0x00993BF0
void HashTable::FUN_00993BF0(unsigned capacity) {
    if (capacity <= 0) {
        FUN_00993AD0(&table);
    } else {
        unsigned newSize;
        if (capacity < 8) {
            newSize = 8;
        } else {
            float f = logf((float)(capacity - 1));
            float g = (float)(f / 0.6931471824645996);
            unsigned shift = (unsigned)(float)(g + 1.0);
            newSize = 1 << shift;
        }

        HashTable newTable;
        newTable.table = 0;
        newTable.table = (Table*)GMemory::Alloc(newSize * sizeof(Entry) + 8);
        newTable.table->count = 0;
        newTable.table->mask = newSize - 1;
        for (unsigned i = 0; i < newSize; ++i) {
            newTable.table->entries[i].next = 0xfffffffe;
        }

        if (table) {
            unsigned oldSize = table->mask + 1;
            unsigned i = 0;
            do {
                Entry* entry = &table->entries[i];
                if (entry->next != 0xfffffffe) {
                    newTable.FUN_009942A0(entry->value, entry->value.key);
                    if (entry->value.ptr)
                        entry->value.ptr->Release();
                    entry->next = 0xfffffffe;
                }
                ++i;
            } while (--oldSize);
            GMemory::Free(table);
        }

        table = newTable.table;
        newTable.table = 0;
        FUN_00993AD0(&newTable.table);
    }
}
