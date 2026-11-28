#include "gfx/GMemory.h"
#include <windows.h>
#include <math.h>
struct Ref
{
    unsigned unk0;
    int unk4;
    LONG unk8;
    unsigned char text[1];
};
struct Entry
{
    int unk0;
    Ref *unk4;
    int unk8;
    int unkC;
};
struct TableData
{
    unsigned unk0;
    unsigned unk4;
    Entry entries[1];
};
struct Table
{
    TableData *unk0;
    void FUN_009BB700(Ref **, unsigned);
};
unsigned __stdcall FUN_0090F100(const unsigned char *, unsigned, unsigned);
void __fastcall FUN_009AEAE0(TableData **);

struct HashInput
{
    const unsigned char *text;
    unsigned length;
};
__forceinline HashInput GetInput(Ref *r)
{
    HashInput result;
    result.length = r->unk0 & 0x7fffffff;
    result.text = r->text;
    return result;
}
// Resizes a table and rehashes occupied entries.
// FUNCTION: 0x009BB290
void __fastcall FUN_009BB290(TableData **self, void *, unsigned size)
{
    if (size <= 0)
    {
        FUN_009AEAE0(self);
        return;
    }
    unsigned capacity;
    if (size < 8)
        capacity = 8;
    else
    {
        float value = (float)log((float)(size - 1));
        value = (float)(value / 0.6931471824645996);
        value = (float)(value + 1.0);
        capacity = 1u << (unsigned)value;
    }
    TableData *table = 0;
    table = (TableData *)GMemory::Alloc(capacity * 16 + 8);
    table->unk0 = 0;
    table->unk4 = capacity - 1;
    for (unsigned i = 0; i < capacity; ++i)
        table->entries[i].unk0 = -2;
    if (*self)
    {
        unsigned count = (*self)->unk4 + 1;
        unsigned offset = 0;
        do
        {
            Entry *entry = (Entry *)((char *)(*self)->entries + offset);
            if (entry->unk0 != -2)
            {
                Ref **ref = &entry->unk4;
                Ref *current = *ref;
                HashInput input = GetInput(current);
                unsigned hash = FUN_0090F100(input.text, input.length, 0x1505);
                ((Table *)&table)->FUN_009BB700(ref, hash);
                Ref *p = *ref;
                if (InterlockedExchangeAdd(&p->unk8, -1) - 1 == 0)
                    GMemory::Free(p);
                entry->unk0 = -2;
            }
            offset += 16;
        } while (--count);
        GMemory::Free(*self);
    }
    *self = table;
    table = 0;
    FUN_009AEAE0(&table);
}
