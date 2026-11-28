#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier, _ReadBarrier)
#include <math.h>
struct Entry
{
    int unk0;
    unsigned key;
    int unk8;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct Holder
{
    Table *table;
    void FUN_00935940(unsigned);
    void FUN_009367C0(unsigned *, unsigned);
};
void __fastcall FUN_0099E960(Holder *);
// Resizes the table and reinserts occupied entries.
// FUNCTION: 0x00935940
void Holder::FUN_00935940(unsigned n)
{
    unsigned offset = 0;
    if (n <= offset)
    {
        FUN_0099E960(this);
        return;
    }
    unsigned size;
    if (n < 8)
        size = 8;
    else
    {
        float input = (float)(n - 1);
        float v = (float)log(input);
        v = (float)(v / 0.6931471824645996);
        v = (float)(v + 1.0);
        size = 1 << (unsigned)v;
    }
    Holder result;
    result.table = 0;
    result.table = (Table *)GMemory::Alloc(size * 12 + 8);
    result.table->count = 0;
    result.table->mask = size - 1;
    for (unsigned i = 0; i < size; ++i)
        result.table->entries[i].unk0 = -2;
    if (table)
    {
        unsigned mask = table->mask;
        _ReadWriteBarrier();
        unsigned count = mask + 1;

        do
        {
            Entry *entry = &table->entries[offset];
            if (entry->unk0 != -2)
            {
                unsigned char *p = (unsigned char *)&entry->key;
                unsigned j = 4;
                unsigned hash = 0x1505;
                do
                {
                    unsigned c = p[--j];
                    hash = hash * 0x1003f + c;
                } while (j > 0);
                result.FUN_009367C0(&entry->key, hash);
                entry->unk0 = -2;
            }
            ++offset;
        } while (--count);
        GMemory::Free(table);
    }
    table = result.table;
}
