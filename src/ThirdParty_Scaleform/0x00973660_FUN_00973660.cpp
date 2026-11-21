#include <math.h>
namespace GMemory { void* __stdcall Alloc(unsigned); void __stdcall Free(void*); }
struct Entry { int state; unsigned key; unsigned short word; unsigned char a, b; int rest; };
struct Table { unsigned count, mask; Entry entries[1]; };
struct Holder { Table* table; void FUN_00973660(unsigned); void FUN_00973C70(Entry*, unsigned); };
void __fastcall FUN_00933BA0(Holder*);

// Resizes the table and reinserts its occupied entries.
// FUNCTION: 0x00973660
void Holder::FUN_00973660(unsigned n) {
    if (n <= 0) { FUN_00933BA0(this); return; }
    unsigned size;
    if (n < 8) size = 8;
    else { float f = (float)log((float)(n - 1)); f = (float)(f / 0.6931471824645996); f = (float)(f + 1.0); size = 1 << (unsigned)f; }
    Table* p; *(Table* volatile*)&p = 0; p = (Table*)GMemory::Alloc(size * 16 + 8);
    p->count = 0; p->mask = size - 1;
    for (unsigned i = 0; i < size; ++i) p->entries[i].state = -2;
    if (table) {
        unsigned mask = table->mask; unsigned count = mask + 1; __assume(mask != 0xffffffff);
        unsigned i = 0; do {
            Entry* e = &table->entries[i];
            if (e->state != -2) {
                unsigned* key = &e->key; unsigned hash = ((unsigned char*)key)[6] ^ ((unsigned char*)key)[7] ^ *(unsigned short*)((char*)key + 4) ^ (*key >> 6) ^ *key;
                ((Holder*)&p)->FUN_00973C70((Entry*)key, hash);
                e->state = -2;
            }
        ++i; } while (--count);
        GMemory::Free(table);
    }
    table = p;
}




