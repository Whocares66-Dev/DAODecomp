// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR- /DEASTL_USER_DEFINED_ALLOCATOR
#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/AllocatorImpl.h"
#include "Fesl/FeslAlloc.h"
#include <EASTL/string.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// FUNCTION: 0x00421550
void *Fesl::CharBuffer::FUN_00421550(size_t size)
{
    if (DAT_00C1D9E0 == 0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0 != 0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}

// FUNCTION: 0x00425940
void Fesl::CharBuffer::FUN_00425940()
{
    char *p = first;
    if (end - p > 1 && p)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(p, 0);
        else
            free(p);
    }
}

static __forceinline const size_t &MaxCapacity(const size_t &first, const size_t &second)
{
    return first < second ? second : first;
}

static __forceinline char *CopyRange(const char *first, const char *last, char *out)
{
    memmove(out, first, last - first);
    return out + (last - first);
}

// FUNCTION: 0x00425AB0
Fesl::CharBuffer *Fesl::CharBuffer::FUN_00425AB0(const char *begin, const char *finish)
{
    if (begin != finish)
    {
        size_t count = finish - begin;
        size_t length = last - first;
        size_t capacity = end - first - 1;
        if (length + count > capacity)
        {
            size_t needed = length + count;
            size_t grown = capacity > 8 ? capacity * 2 : 8;
            size_t size = MaxCapacity(grown, needed) + 1;
            char *buffer = static_cast<char *>(FUN_00421550(size));
            char *newEnd = CopyRange(first, last, buffer);
            newEnd = CopyRange(begin, finish, newEnd);
            *newEnd = 0;
            FUN_00425940();
            first = buffer;
            end = buffer + size;
            last = newEnd;
        }
        else
        {
            CopyRange(begin + 1, finish, last + 1);
            last[count] = 0;
            *last = *begin;
            last += count;
        }
    }
    return this;
}

__forceinline void Fesl::CharBuffer::Erase(char *dest, char *begin, char *finish)
{
    if (dest != begin)
    {
        memmove(dest, begin, finish - begin + 1);
        last += dest - begin;
    }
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
        reinterpret_cast<Fesl::CharBuffer *>(this)->FUN_00425AB0(begin + (mpEnd - mpBegin), finish);
    }
    return *this;
}
