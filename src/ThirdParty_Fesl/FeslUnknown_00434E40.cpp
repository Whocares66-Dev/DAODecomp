// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00434E40.h"
#include "Fesl/CountryTable.h"
#include "Fesl/TextList.h"
#include <string.h>

// FUNCTION: 0x00434E40
void Fesl::PtrVector::Reserve(unsigned count)
{
    int *old = first;
    if (count > static_cast<unsigned>(end - old))
    {
        int *oldLast = last;
        int *storage = count ? static_cast<int *>(allocator.Allocate(count * sizeof(int), 0)) : 0;
        memmove(storage, old, reinterpret_cast<char *>(oldLast) - reinterpret_cast<char *>(old));
        if (first)
            allocator.Free(first, (end - first) * sizeof(int));
        int size = last - first;
        first = storage;
        last = storage + size;
        end = storage + count;
    }
}

static __forceinline int *CopyElements(const int *first, const int *last, int *dest)
{
    ptrdiff_t bytes = reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first);
    return static_cast<int *>(memmove(dest, first, bytes)) + (bytes >> 2);
}

static __forceinline void MoveElementsBackward(const int *first, const int *last, int *dest)
{
    ptrdiff_t count = last - first;
    memmove(dest - count, first, reinterpret_cast<const char *>(last) - reinterpret_cast<const char *>(first));
}

// FUNCTION: 0x00434ED0
void Fesl::PtrVector::Insert(int *position, const int &value)
{
    int *previousEnd = last;
    if (previousEnd != end)
    {
        const int *source = &value;
        if (source >= position && source < previousEnd)
            source = &value + 1;
        if (previousEnd)
            *previousEnd = previousEnd[-1];
        MoveElementsBackward(position, last - 1, last);
        *position = *source;
        ++last;
    }
    else
    {
        int capacity = previousEnd - first;
        capacity = capacity ? capacity * 2 : 1;
        int *storage = capacity ? static_cast<int *>(allocator.Allocate(capacity * sizeof(int), 0)) : 0;
        int *inserted = CopyElements(first, position, storage);
        if (inserted)
            *inserted = value;
        int *finish = CopyElements(position, last, inserted + 1);
        if (first)
            allocator.Free(first, (end - first) * sizeof(int));
        first = storage;
        last = finish;
        end = storage + capacity;
    }
}

// Folded pointer-vector reserve instantiations (0x00434E40).
template void Fesl::CountryStore::Entries::reserve(Fesl::CountryStore::Entries::size_type);
template void Fesl::TextStore::Strings::reserve(Fesl::TextStore::Strings::size_type);
