#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
struct Target
{
    int unk0;
    int unk4;
};
struct Entry
{
    int key;
    int value;
    Target *target;
};
struct Table
{
    int unk0;
    unsigned mask;
    Entry entries[1];
};
struct Object
{
    int pad0[4];
    Table *table;
};
struct Iterator
{
    Table **owner;
    unsigned index;
    __forceinline Iterator(Table **p, unsigned i) : owner(p), index(i)
    {
    }
    __forceinline bool IsFinished() const
    {
        return !owner || !*owner || index > (*owner)->mask;
    }
    __forceinline void Next()
    {
        unsigned mask = (*owner)->mask;
        Table *t = *owner;
        if (index <= mask)
        {
            ++index;
            while (index <= mask)
            {
                if (t->entries[index].key != -2)
                    break;
                ++index;
            }
        }
    }
};
__forceinline Iterator Begin(Table **p)
{
    if (!*p)
        return Iterator(0, 0);
    unsigned mask = (*p)->mask;
    unsigned i = 0;
    Entry *e = (*p)->entries;
    do
    {
        if (e->key != -2)
            break;
        ++i;
        ++e;
    } while (i <= mask);
    return Iterator(p, i);
}
// Clears references in the table and frees its storage.
// FUNCTION: 0x0099ED50
void __fastcall FUN_0099ED50(Object *object)
{
    Table **p = &object->table;
    Iterator it = Begin(p);
    while (!it.IsFinished())
    {
        (*it.owner)->entries[it.index].target->unk4 = 0;
        it.Next();
    }
    if (*p)
    {
        unsigned mask = (*p)->mask;
        _ReadWriteBarrier();
        unsigned i = 0;
        unsigned n = mask + 1;
        do
        {
            Entry *e = (Entry *)((char *)*p + i + 8);
            if (e->key != -2)
                e->key = -2;
            i += sizeof(Entry);
        } while (--n);
        GMemory::Free(*p);
        *p = 0;
    }
}
