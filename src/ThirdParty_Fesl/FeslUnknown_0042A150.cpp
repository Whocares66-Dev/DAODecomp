// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0042A150.h"

// FUNCTION: 0x00421420
void Fesl::FeslUnknown_0042A150::FUN_00421420(FeslHandlerNode **table, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
    {
        FeslHandlerNode *node = table[i];
        while (node)
        {
            FeslHandlerNode *current = node;
            node = node->next;
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(current, 0);
            else
                free(current);
        }
        table[i] = 0;
    }
}

void *__stdcall FUN_004214A0(unsigned);

// FUNCTION: 0x00425990
Fesl::FeslHandlerNode *Fesl::FeslUnknown_0042A150::FUN_00425990(const InsertValue &value)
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
void Fesl::FeslUnknown_0042A150::FUN_004259F0(unsigned size)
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

// FUNCTION: 0x0042A150
void Fesl::FeslUnknown_0042A150::FUN_0042A150()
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

// Scalar deleting destructor emitted for the callback dispatcher.

// FUNCTION: 0x0042A1B0
Fesl::FeslUnknown_0042A150::Iterator Fesl::FeslUnknown_0042A150::FUN_0042A1B0(const unsigned &key)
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

// FUNCTION: 0x0042E620
Fesl::FeslUnknown_0042A150::InsertResult Fesl::FeslUnknown_0042A150::FUN_0042E620(const InsertValue &value,
                                                                                  InsertHint insertHint)
{
    unsigned key = value.key;
    unsigned bucket = key % bucketCount;
    FeslHandlerNode **slot = &buckets[bucket];
    FeslHandlerNode *node = *slot;
    while (node)
    {
        if (key == node->key)
            return InsertResult(node, slot, false);
        node = node->next;
    }
    GrowthPolicy::Result resize;
    growth.FUN_0042E400(&resize, bucketCount, count, 1);
    node = FUN_00425990(value);
    if (resize.changed)
    {
        bucket = key % resize.count;
        FUN_004259F0(resize.count);
    }
    node->next = buckets[bucket];
    buckets[bucket] = node;
    ++count;
    return InsertResult(node, &buckets[bucket], true);
}
