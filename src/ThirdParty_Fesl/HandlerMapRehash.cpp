// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/HandlerMap.h"
#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void *__stdcall FUN_004214A0(unsigned);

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

// FUNCTION: 0x00425990
Fesl::FeslHandlerNode *Fesl::HandlerMap::FUN_00425990(const InsertValue &value)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    FeslHandlerNode *node =
        DAT_00C1D9E0 ? static_cast<FeslHandlerNode *>(DAT_00C1D9E0->vf07_Allocate(sizeof(FeslHandlerNode), 0))
                     : static_cast<FeslHandlerNode *>(malloc(sizeof(FeslHandlerNode)));
    if (node)
    {
        node->key = value.key;
        node->value = value.handler;
    }
    node->next = 0;
    return node;
}

// FUNCTION: 0x004259F0
void Fesl::HandlerMap::FUN_004259F0(unsigned size)
{
    FeslHandlerNode **newBuckets = static_cast<FeslHandlerNode **>(FUN_004214A0(size));
    for (unsigned i = 0; i < bucketCount; ++i)
    {
        while (FeslHandlerNode *node = buckets[i])
        {
            unsigned index = node->key % size;
            buckets[i] = node->next;
            node->next = newBuckets[index];
            newBuckets[index] = node;
        }
    }
    FeslHandlerNode **old = buckets;
    if (bucketCount > 1)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(old, 0);
        else
            free(old);
    }
    bucketCount = size;
    buckets = newBuckets;
}

// FUNCTION: 0x00425AB0
Fesl::CharBuffer *Fesl::CharBuffer::Append(const char *begin, const char *finish)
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
            char *buffer = static_cast<char *>(Allocate(size));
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
