#include "gfx/GMemory.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
struct Data
{
    void **items;
    unsigned size;
    unsigned capacity;
    void FUN_00985E80(unsigned);
};

__forceinline void ClearBuffer(Data *self, unsigned n, unsigned value)
{
    unsigned flags = value >> 30;
    if (flags)
    {
        if ((unsigned char)(flags >> 1) & 1)
        {
            if (n < (value & 0x3fffffff))
                return;
        }
        if ((flags & 1) && !n)
            return;
    }
    self->capacity = (value & 0xc0000000) | n;
    _ReadWriteBarrier();
    if (self->items)
        GMemory::Free(self->items);
    self->items = 0;
}

// Resizes the array, freeing discarded entries and initializing new ones.
// FUNCTION: 0x00936DD0
void __fastcall FUN_00936DD0(Data *self, void *, unsigned n)
{
    unsigned initial = self->size;
    volatile unsigned old = initial;
    self->size = n;
    unsigned i = n;
    if (i < initial)
        do
        {
            int **slot = (int **)&self->items[i];
            int *p = *slot;
            if (p)
            {
                int count = p[1];
                for (unsigned j = 0; j <= (unsigned)count; ++j)
                {
                    int *q = (int *)((char *)*slot + j * 16 + 8);
                    if (*q != -2)
                        *q = -2;
                }
                GMemory::Free(*slot);
                *slot = 0;
            }
        } while (++i < (unsigned &)old);
    unsigned cap = self->capacity;
    unsigned c = cap & 0x3fffffff;
    if (!n)
    {
        ClearBuffer(self, 0, cap);
    }
    else if (self->size > c || self->size <= (c >> 1))
    {
        self->FUN_00985E80((self->size >> 2) + self->size);
    }
    for (unsigned j = old; j < n; ++j)
    {
        void **p = self->items + j;
        if (p)
            *p = 0;
    }
}
