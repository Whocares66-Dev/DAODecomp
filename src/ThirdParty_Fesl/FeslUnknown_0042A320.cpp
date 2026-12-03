// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0042A320.h"
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// FUNCTION: 0x0042A320
int *Fesl::IntVector::FUN_0042A320(int count)
{
    if (count != 0)
    {
        unsigned int size = count * sizeof(int);
        if (DAT_00C1D9E0 == 0)
        {
            printf("no FESL allocator defined\n");
        }
        if (DAT_00C1D9E0 != 0)
            return static_cast<int *>(DAT_00C1D9E0->vf07_Allocate(size, 0));
        return static_cast<int *>(malloc(size));
    }
    return 0;
}

// FUNCTION: 0x0042FD90
void Fesl::IntVector::FUN_0042FD90(int *position, const int &value)
{
    if (last != end)
    {
        const int *source = &value;
        if (&value >= position && &value < last)
            source = &value + 1;
        if (last)
            *last = last[-1];

        int *previous = last - 1;
        int count = previous - position;
        memmove(last - count, position, (char *)previous - (char *)position);
        *position = *source;
        ++last;
    }
    else
    {
        int capacity = last - first;
        if (capacity)
            capacity *= 2;
        else
            capacity = 1;

        int *storage = FUN_0042A320(capacity);
        int bytes = (char *)position - (char *)first;
        int *dest = (int *)memmove(storage, first, bytes) + (bytes >> 2);
        if (dest)
            *dest = value;
        bytes = (char *)last - (char *)position;
        dest = (int *)memmove(dest + 1, position, bytes) + (bytes >> 2);

        FUN_004215A0(first, end - first);
        last = dest;
        first = storage;
        end = storage + capacity;
    }
}

void Fesl::IntVector::FUN_004215A0(int *storage, int capacity)
{
    if (storage)
        allocator.deallocate(storage, capacity * sizeof(int));
}
