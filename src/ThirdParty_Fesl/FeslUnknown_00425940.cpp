#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/Allocator.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern Fesl::Allocator* DAT_00C1D9E0;

// FUNCTION: 0x00425940
void Fesl::FeslUnknown_00425940::FUN_00425940()
{
    char* p = first;
    if (end - p > 1 && p) {
        if (!DAT_00C1D9E0) printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0) DAT_00C1D9E0->vf08_Free(p, 0);
        else free(p);
    }
}

__forceinline void Fesl::FeslUnknown_00425940::Erase(char* dest, char* begin, char* finish)
{
    if (dest != begin) {
        memmove(dest, begin, finish - begin + 1);
        last += dest - begin;
    }
}

// FUNCTION: 0x0042A250
Fesl::FeslUnknown_00425940* Fesl::FeslUnknown_00425940::FUN_0042A250(const char* begin, const char* finish)
{
    unsigned count = finish - begin;
    if (count <= static_cast<unsigned>(last - first)) {
        memmove(first, begin, count);
        char* oldEnd = last;
        char* dest = first + count;
        Erase(dest, oldEnd, last);
    } else {
        memmove(first, begin, last - first);
        FUN_00425AB0(begin + (last - first), finish);
    }
    return this;
}
