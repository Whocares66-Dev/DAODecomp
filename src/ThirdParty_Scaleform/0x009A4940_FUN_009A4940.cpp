#include "gfx/GMemory.h"

struct Item;
struct RefObject
{
    void *unk0;
    void(__fastcall *Release)(Item *, int);
};

struct Item
{
    char pad0[8];
    RefObject *ref;
};

struct Entry
{
    Item *first;
    Item *second;
};

struct ArrayData
{
    Entry *data;
    unsigned size;
    unsigned packedCapacity;

    void FUN_00933B10(unsigned requested);
    void FUN_009A4940(unsigned count);

    __forceinline void ReserveZero(unsigned requested)
    {
        unsigned flags = packedCapacity >> 30;
        if (flags)
        {
            if ((unsigned char)(flags >> 1) & 1)
            {
                if (requested < (packedCapacity & 0x3fffffff))
                    return;
            }
            if (flags & 1)
                return;
        }

        static_cast<volatile unsigned &>(packedCapacity) = packedCapacity & 0xc0000000;
        Entry *ptr = static_cast<Entry *volatile &>(data);
        if (ptr)
            GMemory::Free(ptr);
        data = 0;
    }
};

// Resizes an array of paired references, releasing removed entries.
// FUNCTION: 0x009A4940
void ArrayData::FUN_009A4940(unsigned count)
{
    unsigned oldSize = size;
    size = count;

    for (unsigned i = count; i < oldSize; ++i)
    {
        Entry *e = data + i;
        Item *second = e->second;
        if (second)
            second->ref->Release(second, 0);
        if (e->first)
            e->first->ref->Release(e->first, 0);
    }

    unsigned packed = packedCapacity;
    unsigned capacity = packed & 0x3fffffff;
    if (!count)
    {
        ReserveZero(count);
    }
    else if (size > capacity || size <= (capacity >> 1))
    {
        FUN_00933B10((size >> 2) + size);
    }

    for (unsigned j = oldSize; j < count; ++j)
    {
        Entry *e = data + j;
        if (e)
        {
            e->first = 0;
            e->second = 0;
        }
    }
}
