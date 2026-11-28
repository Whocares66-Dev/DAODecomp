#include "gfx/GMemory.h"
#include <new>

struct Data
{
    struct Item
    {
        struct RefOps
        {
            void *unk0;
            void(__fastcall *Release)(Item *, int);
        };

        int pad0[2];
        RefOps *unk8;
    };

    struct Element
    {
        Item *ptr;

        Element() : ptr(0)
        {
        }

        ~Element()
        {
            if (ptr)
                ptr->unk8->Release(ptr, 0);
        }
    };

    Element *elements;
    unsigned int size;
    unsigned int packedCapacity;

    __forceinline void ReserveZero(unsigned int requested)
    {
        unsigned int flags = packedCapacity >> 30;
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

        static_cast<volatile unsigned int &>(packedCapacity) = packedCapacity & 0xc0000000;
        Element *data = static_cast<Element *volatile &>(elements);
        if (data)
            GMemory::Free(data);
        elements = 0;
    }

    void FUN_00985E80(unsigned int capacity);
    void FUN_00951840(unsigned int newSize);
};

// Resizes the pointer array, releasing removed entries and clearing added
// entries.
// FUNCTION: 0x00951840
void Data::FUN_00951840(unsigned int newSize)
{
    unsigned int oldSize = size;
    size = newSize;
    for (unsigned int i = newSize; i < oldSize; ++i)
    {
        elements[i].~Element();
    }

    unsigned int value = packedCapacity;
    unsigned int capacity = value & 0x3fffffff;
    if (!newSize)
    {
        ReserveZero(newSize);
    }
    else if (size > capacity || size <= (capacity >> 1))
    {
        FUN_00985E80((size >> 2) + size);
    }

    for (unsigned int i = oldSize; i < newSize; ++i)
    {
        new (elements + i) Element;
    }
}
