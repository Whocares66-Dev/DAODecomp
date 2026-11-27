#include "Fesl/FeslUnknown_00434E40.h"
#include <string.h>

// FUNCTION: 0x00434E40
void Fesl::FeslUnknown_00434E40::FUN_00434E40(unsigned count)
{
    int* old = first;
    if (count > static_cast<unsigned>(end - old)) {
        int* oldLast = last;
        int* storage = count ? static_cast<int*>(allocator.FUN_0041CE80(count * sizeof(int), 0)) : 0;
        memmove(storage, old, reinterpret_cast<char*>(oldLast) - reinterpret_cast<char*>(old));
        if (first)
            allocator.FUN_0041CEC0(first, (end - first) * sizeof(int));
        int size = last - first;
        first = storage;
        last = storage + size;
        end = storage + count;
    }
}
