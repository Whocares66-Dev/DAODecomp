#include <math.h>

namespace GMemory {
    void* __stdcall Alloc(unsigned size);
    void __stdcall Free(void* ptr);
}

struct Key {
    void* unk0;
    unsigned short unk4;
    unsigned char unk6, unk7;
    unsigned char unk8, unk9;
    unsigned char unkA;
    signed char unkB;
};

struct Entry {
    int state;
    Key key;
    int value;
};

struct Table {
    unsigned count, mask;
    Entry entries[1];
};

struct Holder {
    Table* table;
    void FUN_009DD3C0(unsigned n);
    void FUN_009DED20(const Key* key, unsigned hash);
};

void __fastcall FUN_009D78F0(Holder* holder);

__forceinline unsigned Hash(const Key* p) {
    unsigned k = (unsigned)p->unk0;
    return (p->unk9 * 2) ^ (p->unkB & 0xff) ^ p->unkA ^ p->unk8 ^ p->unk7 ^ p->unk6
        ^ p->unk4 ^ (k >> 6) ^ k;
}

// Resizes and rehashes the table entries.
// FUNCTION: 0x009DD3C0
void Holder::FUN_009DD3C0(unsigned n) {
    unsigned i = 0;
    if (n <= 0) {
        FUN_009D78F0(this);
        return;
    }

    unsigned size;
    if (n < 8) {
        size = 8;
    } else {
        float x = (float)log((float)(n - 1));
        x = (float)(x / 0.6931471824645996);
        x = (float)(x + 1.0);
        size = 1 << (unsigned)x;
    }

    Holder t;
    t.table = 0;
    t.table = (Table*)GMemory::Alloc(size * 20 + 8);
    t.table->count = 0;
    t.table->mask = size - 1;
    for (unsigned j = 0; j < size; ++j)
        t.table->entries[j].state = -2;

    if (table) {
        unsigned last = table->mask;
        for (unsigned j = 0; j <= last; ++j) {
            Entry* e = &table->entries[i];
            if (e->state != -2) {
                unsigned hash = Hash(&e->key);
                t.FUN_009DED20(&e->key, hash);
                e->state = -2;
            }
            ++i;
        }
        GMemory::Free(table);
    }
    table = t.table;
}
