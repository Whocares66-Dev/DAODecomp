#include "gfx/GMemory.h"
#include <math.h>
struct RefObj
{
    int unk0[3];
    int refs;
    unsigned hash;
    void FUN_009802B0();
};
struct State
{
    void *unk0;
    void *unk4;
    unsigned char unk8;
    char pad[3];
};
struct Value
{
    unsigned char type;
    char pad[15];
    void FUN_00983360();
};
struct Entry
{
    int next;
    RefObj *ref;
    State state;
    Value value;
};
struct Table
{
    unsigned count, mask;
    Entry entries[1];
    void FUN_0099C470(RefObj **, unsigned);
};
void __fastcall FUN_00926390(Table **);
void __fastcall FUN_00980BF0(State *);

// Resizes a hash table and transfers its occupied entries.
// FUNCTION: 0x0099BFB0
void __fastcall FUN_0099BFB0(Table **self, void *, unsigned size)
{
    if (size <= 0)
    {
        FUN_00926390(self);
        return;
    }
    unsigned n;
    if (size < 8)
        n = 8;
    else
    {
        float v = (float)log((float)(size - 1));
        v = (float)(v / 0.6931471824645996);
        v = (float)(v + 1.0);
        n = 1 << (unsigned)v;
    }
    Table *t = 0;
    t = (Table *)GMemory::Alloc(n * 36 + 8);
    t->count = 0;
    t->mask = n - 1;
    for (unsigned i = 0; i < n; ++i)
        t->entries[i].next = -2;
    if (*self)
    {
        unsigned count = (*self)->mask + 1;
        unsigned i = 0;
        do
        {
            Entry *e = (*self)->entries + i;
            if (-2 != e->next)
            {
                RefObj **refSlot = &e->ref;
                ((Table *)&t)->FUN_0099C470(refSlot, (*refSlot)->hash);
                State *state = (State *)(refSlot + 1);
                Value *value = (Value *)((char *)state + 12);
                if (value->type >= 5)
                    value->FUN_00983360();
                FUN_00980BF0(state);
                RefObj *ref = *refSlot;
                if (--ref->refs == 0)
                    ref->FUN_009802B0();
                e->next = -2;
            }
            ++i;
        } while (--count);
        GMemory::Free(*self);
    }
    *self = t;
    t = 0;
    FUN_00926390(&t);
}
