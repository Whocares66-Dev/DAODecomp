// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/HandlerMap.h"
#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/AllocatorImpl.h"
#include <EASTL/string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// FUNCTION: 0x0042A150
void Fesl::HandlerMap::FUN_0042A150()
{
    FUN_00421420(buckets, bucketCount);
    FeslHandlerNode **buffer = buckets;
    count = 0;
    if (bucketCount > 1)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(buffer, 0);
        else
            free(buffer);
    }
}

// FUNCTION: 0x0042A1B0
Fesl::HandlerMap::Iterator Fesl::HandlerMap::Find(const unsigned &key)
{
    unsigned k = key;
    unsigned count = bucketCount;
    FeslHandlerNode **array = buckets;
    FeslHandlerNode **slot = &array[k % count];
    FeslHandlerNode *entry = *slot;
    while (entry)
    {
        if (k == entry->key)
            break;
        entry = entry->next;
    }
    return entry ? Iterator(entry, slot) : Iterator(array[count], &array[count]);
}

// FUNCTION: 0x0042A210
unsigned int *LowerBoundU32(unsigned int *first, unsigned int *last, const unsigned int &val)
{
    int count = last - first;
    while (count > 0)
    {
        int half = count >> 1;
        unsigned int *mid = first + half;
        if (*mid < val)
        {
            first = mid + 1;
            count = count - half - 1;
        }
        else
        {
            count = half;
        }
    }
    return first;
}

// FUNCTION: 0x0042A250 eastl::basic_string<char,eastl::allocator>::assign
template <> eastl::string &eastl::string::assign(const char *begin, const char *finish)
{
    unsigned count = finish - begin;
    if (count <= static_cast<unsigned>(mpEnd - mpBegin))
    {
        memmove(mpBegin, begin, count);
        char *oldEnd = mpEnd;
        char *dest = mpBegin + count;
        if (dest != oldEnd)
        {
            memmove(dest, oldEnd, mpEnd - oldEnd + 1);
            mpEnd += dest - oldEnd;
        }
    }
    else
    {
        memmove(mpBegin, begin, mpEnd - mpBegin);
        reinterpret_cast<Fesl::CharBuffer *>(this)->Append(begin + (mpEnd - mpBegin), finish);
    }
    return *this;
}
