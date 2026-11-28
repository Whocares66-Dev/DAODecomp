#include "gfx/GMemory.h"
#include <math.h>
struct Object;
struct Dispatch
{
    void *unk0;
    void(__fastcall *release)(Object *, int);
};
struct Object
{
    int unk0, unk4;
    Dispatch *unk8;
};
struct State
{
    Object *unk0;
    Object *unk4;
    unsigned char unk8;
};
void __fastcall FUN_00980BF0(State *);
struct RefObj
{
    void *unk0;
    void *unk4;
    RefObj *unk8;
    int unkC;
    unsigned unk10;
    void FUN_009802B0();
};
struct FUN_0097B320_t
{
    int refs;
    int unk4;
    RefObj *second;
    RefObj *first;
    void ReleasePair();
};
struct Source
{
    RefObj *ref;
    Object *target;
    FUN_0097B320_t *pair;
    State state;
};
struct Entry
{
    int key;
    Source source;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
};
struct Hash
{
    Table *table;
    void FUN_00955BD0();
    void FUN_00957D40(Source *, unsigned);
    void FUN_009563F0(unsigned);
};
// Resizes the hash table and transfers its occupied entries.
// FUNCTION: 0x009563F0
void Hash::FUN_009563F0(unsigned n)
{
    unsigned i = 0;
    if (n <= i)
    {
        FUN_00955BD0();
        return;
    }
    unsigned size;
    if (n < 8)
        size = 8;
    else
    {
        float f = (float)log((float)(n - 1));
        f = (float)(f / 0.6931471824645996);
        f = (float)(f + 1.0);
        size = 1 << (unsigned)f;
    }
    Hash tmp;
    tmp.table = 0;
    tmp.table = (Table *)GMemory::Alloc(size * 28 + 8);
    tmp.table->count = 0;
    tmp.table->mask = size - 1;
    for (unsigned i = 0; i < size; ++i)
        tmp.table->entries[i].key = -2;
    if (table)
    {
        unsigned count = table->mask + 1;

        do
        {
            Entry *e = &table->entries[i];
            if (e->key != -2)
            {
                Source *src = &e->source;
                tmp.FUN_00957D40(src, src->ref->unk10);
                FUN_00980BF0(&src->state);
                FUN_0097B320_t *pair = src->pair;
                if (pair && --pair->refs <= 0)
                {
                    pair->ReleasePair();
                    GMemory::Free(pair);
                }
                Object *target = src->target;
                if (target)
                    target->unk8->release(target, 0);
                RefObj *ref = src->ref;
                if (--ref->unkC == 0)
                    ref->FUN_009802B0();
                e->key = -2;
            }
            ++i;
        } while (--count);
        GMemory::Free(table);
    }
    table = tmp.table;
    tmp.table = 0;
    tmp.FUN_00955BD0();
}
