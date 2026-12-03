#include <windows.h>
#include "gfx/GMemory.h"
struct Ref
{
    unsigned *p;
    Ref(const Ref &r) : p(r.p)
    {
        InterlockedExchangeAdd((LONG *)(p + 2), 1);
    }
};
struct Handle
{
    int unk0;
    unsigned *unk4;
    unsigned unk8;
    Handle *FUN_009A90C0(int, Ref);
};
struct Entry
{
    int unk0;
    int unk4;
    int unk8;
    int value;
    int unk10;
};
struct Data
{
    int unk0;
    unsigned unk4;
    int unk8;
    Entry entries[1];
};
static struct
{
    Data *data;
    int FUN_009AA900(const Handle &, unsigned);
    // Looks up a value using a hashed reference.
    // From src/ThirdParty_Scaleform/0x009ABC60_FUN_009ABC60.cpp
    // FUNCTION: 0x009ABC60
    int FUN_009ABC60(int value, const Ref &ref)
    {
        Handle h;
        Handle *key = h.FUN_009A90C0(value, ref);
        int *result;
        if (data)
        {
            unsigned hash = data->unk4 & key->unk8;
            int index = FUN_009AA900(*key, hash);
            if (index >= 0)
            {
                Entry *e = &data->entries[index];
                if (e)
                {
                    result = &e->value;
                    goto done;
                }
            }
        }
        result = 0;
    done:
        unsigned *p = h.unk4;
        if (InterlockedExchangeAdd((LONG *)(p + 2), -1) - 1 == 0)
            GMemory::Free(p);
        return result ? *result : 0;
    }

} table;

int invoke(int value, const Ref &ref)
{
    return table.FUN_009ABC60(value, ref);
}

struct Point
{
    float x, y;
};
struct ArrayData
{
    unsigned size, capacity, unk8;
    Point **pages;
    void FUN_00947070(unsigned);
};
struct Context
{
    char pad[4];
    int count;
};
struct Object
{
    char pad[8];
    ArrayData points;
    char pad18[0x18];
    Context *context;
    void FUN_009D6150(float, float, float, float, float, float);
};
__forceinline void append(ArrayData *a, Point p)
{
    unsigned page = *(volatile unsigned *)&a->size >> 8;
    if (page >= a->capacity)
        a->FUN_00947070(page);
    a->pages[page][a->size & 255] = p;
    ++a->size;
}
__forceinline float magnitude(float v)
{
    return v < 0.0f ? -v : v;
}
