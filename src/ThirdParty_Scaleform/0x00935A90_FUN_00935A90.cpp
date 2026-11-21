#include <math.h>

class GMemory {
public:
    static void* __stdcall Alloc(unsigned size);
    static void __stdcall Free(void* ptr);
};

struct Entry {
    unsigned key;
    unsigned value;
    unsigned unk8;
    unsigned unkC;
};

struct Table {
    unsigned count;
    unsigned mask;
    Entry entries[1];
};

struct Holder {
    Table* table;
    void FUN_00935A90(unsigned n);
    void FUN_00936910(unsigned* value, unsigned hash);
};

void __fastcall FUN_00933BA0(Holder*);

// Resizes a hash table and reinserts its occupied entries.
// FUNCTION: 0x00935A90
void Holder::FUN_00935A90(unsigned n)
{
    if (n <= 0) {
        FUN_00933BA0(this);
        return;
    }

    unsigned size;
    if (n < 8) {
        size = 8;
    } else {
        n--;
        float f = (float)log((float)n);
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        size = 1 << (unsigned)f;
    }

    n = 0;
    Holder ref;
    ref.table = 0;
    ref.table = (Table*)GMemory::Alloc(size * 16 + 8);
    Table*& t = ref.table;
    t->count = 0;
    t->mask = size - 1;
    for (unsigned i = 0; i < size; ++i)
        t->entries[i].key = -2;

    if (table) {
        unsigned mask = table->mask;
        for (unsigned j = 0; j <= mask; ++j) {
            Entry* e = &table->entries[j];
            if (e->key != 0xfffffffe) {
                ref.FUN_00936910(&e->value, e->value);
                e->key = -2;
            }
        }
        GMemory::Free(table);
    }
    table = t;
}
