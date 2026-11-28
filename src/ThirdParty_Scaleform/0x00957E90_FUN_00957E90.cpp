#include <string.h>
#include "MovementPath.h" // verified class header (tools/adopt.py)
struct RefOps
{
    void(__fastcall *addref)(MovementPath *);
    void(__fastcall *release)(MovementPath *, int);
};
struct MovieOps
{
    void *slots[29];
    void(__thiscall *stop)(MovementPath *);
};
struct Entry
{
    int key;
    MovementPath *object;
};
struct ArrayData
{
    Entry *entries;
    unsigned count;
    unsigned capacity;
    void FUN_00951750(unsigned);
};
struct Array
{
    Entry *entries;
    unsigned count;
    unsigned capacity;
    void FUN_00955100(unsigned);
};
struct Data;
void __fastcall FUN_00956DF0(Data *);
__forceinline void ReleaseRef(MovementPath **p)
{
    if (*p)
        (*(RefOps **)((char *)*p + 8))->release(*p, 0);
}
__forceinline void Remove(Array *a, unsigned index)
{
    if (a->count == 1)
        ((ArrayData *)a)->FUN_00951750(0);
    else
    {
        ReleaseRef(&a->entries[index].object);
        memmove(a->entries + index, a->entries + index + 1, (a->count - index - 1) * sizeof(Entry));
        --a->count;
    }
}
class GFxMovieRoot
{
  public:
    char pad0[0x18];
    Array array;
    int unk24;
    char pad28[0xcc];
    float unkF4;
    char padF8[0x8d0];
    bool unk9C8;
    char pad9C9[0x2b];
    int unk9F4;
    void DoActions();
    bool FUN_00957E90(int key);
};
// Removes one or all entries and stops their associated objects.
// FUNCTION: 0x00957E90
bool GFxMovieRoot::FUN_00957E90(int key)
{
    unsigned zero = 0;
    if (key == zero)
    {
        unk9F4 = zero;
        FUN_00956DF0((Data *)this);
        while (array.count != zero)
        {
            MovementPath *p = array.entries[array.count - 1].object;
            (*(MovieOps **)p)->stop(p);
            DoActions();
            p->ClearWaypoints();
            unsigned index = array.count - 1;
            Remove(&array, index);
        }
        unk24 = zero;
        unkF4 = 0.0833333358168602f;
        unk9C8 = true;
        return true;
    }
    unsigned i = 0;
    if (i >= array.count)
        return false;
    Entry *entries = array.entries;
    Entry *cursor = entries;
    for (; i < array.count; ++i, ++cursor)
    {
        if (cursor->key == key)
        {
            MovementPath *q = entries[i].object;
            if (q)
                (*(RefOps **)((char *)q + 8))->addref(q);
            MovementPath *p = entries[i].object;
            (*(MovieOps **)p)->stop(p);
            DoActions();
            p->ClearWaypoints();
            array.FUN_00955100(i);
            unk9C8 = true;
            (*(RefOps **)((char *)p + 8))->release(p, 0);
            return true;
        }
    }
    return false;
}
