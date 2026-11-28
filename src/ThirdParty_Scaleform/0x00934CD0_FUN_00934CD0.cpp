#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"

class FreeListOwner;
struct RefObj
{
    void *unk0;
    FreeListOwner *unk4;
    RefObj *unk8;
    int unkC;
    unsigned unk10;
    unsigned unk14;
    void FUN_009802B0();
};

struct Entry
{
    int value;
    RefObj *obj;
};

struct ArrayData
{
    Entry *data;
    unsigned size;
    unsigned capacity;
    Entry initial;
    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned mode = capacity >> 30;
        if (mode)
        {
            if ((unsigned char)(mode >> 1) & 1)
            {
                if (requested < (capacity & 0x3fffffff))
                    return;
            }
            if (mode & 1)
                return;
        }
        static_cast<volatile unsigned &>(capacity) = capacity & 0xc0000000;
        Entry *ptr = static_cast<Entry *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
    void FUN_00934CD0(unsigned);
    void FUN_00933B10(unsigned);
};

// Resizes the array, releasing removed references and copying the default entry
// into new slots.
// FUNCTION: 0x00934CD0
void ArrayData::FUN_00934CD0(unsigned n)
{
    unsigned old = size;
    size = n;
    for (unsigned i = n; i < old; ++i)
    {
        RefObj *p = data[i].obj;
        if (--p->unkC == 0)
            p->FUN_009802B0();
    }

    unsigned c = capacity & 0x3fffffff;
    if (!n)
    {
        ReserveZero(n);
    }
    else if (size > c || size <= (c >> 1))
    {
        FUN_00933B10((size >> 2) + size);
    }

    for (unsigned i = old; i < n; ++i)
    {
        Entry *p = &data[i];
        if (p)
        {
            p->value = initial.value;
            p->obj = initial.obj;
            ++p->obj->unkC;
        }
    }
}
