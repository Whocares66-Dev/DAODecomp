#include <math.h>
struct GMemory { static void* __stdcall Alloc(unsigned); static void __stdcall Free(void*); };
struct RefObj { int pad[3]; int refs; unsigned hash; void FUN_009802B0(); };
struct Value { unsigned char type; char pad[15]; void FUN_00983360(); };
struct Pair { RefObj* key; Value value; };
struct Entry { int next; Pair pair; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Holder { Table* table; void FUN_00924F90(); };
struct HashTable { Table* table; void FUN_00936650(unsigned); };
void __fastcall FUN_009374A0(HashTable*, void*, const Pair*, unsigned);
// Resizes the hash table and reinserts its live entries.
// FUNCTION: 0x00936650
void HashTable::FUN_00936650(unsigned size) {
    unsigned i = 0;
    if (size <= i) { ((Holder*)this)->FUN_00924F90(); return; }
    unsigned capacity;
    if (size < 8) capacity = 8;
    else {
        float f = (float)(size - 1);
        f = (float)log(f);
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        capacity = 1 << (unsigned)f;
    }
    HashTable temp;
    temp.table = 0;
    temp.table = (Table*)GMemory::Alloc(capacity * 24 + 8);
    temp.table->count = 0;
    temp.table->mask = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i) temp.table->entries[i].next = -2;
    if (table) {
        unsigned n = table->mask;
        for (unsigned j=0; j<=n; ++j) {
            Entry* e = &table->entries[i];
            if (e->next != -2) {
                Pair* pair = &e->pair;
                ((void (__thiscall *)(HashTable*, const Pair*, unsigned))FUN_009374A0)(&temp, pair, e->pair.key->hash);
                if (pair->value.type >= 5) pair->value.FUN_00983360();
                RefObj* key = pair->key;
                if (--key->refs == 0) key->FUN_009802B0();
                e->next = -2;
            }
            ++i;
        }
        GMemory::Free(table);
    }
    table = temp.table;
    temp.table = 0;
    ((Holder*)&temp)->FUN_00924F90();
}



