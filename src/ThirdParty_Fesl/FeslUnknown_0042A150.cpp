// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_0042A150.h"

// FUNCTION: 0x00421420
void Fesl::FeslUnknown_0042A150::FUN_00421420(FeslHandlerNode** table, unsigned count)
{
    for (unsigned i = 0; i < count; ++i) {
        FeslHandlerNode* node = table[i];
        while (node) {
            FeslHandlerNode* current = node;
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

// FUNCTION: 0x0042A150
void Fesl::FeslUnknown_0042A150::FUN_0042A150()
{
    FUN_00421420(buckets, bucketCount);
    FeslHandlerNode** buffer = buckets;
    count = 0;
    if (bucketCount > 1) {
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
Fesl::FeslUnknown_0042A150::Iterator Fesl::FeslUnknown_0042A150::FUN_0042A1B0(const unsigned& key)
{
    unsigned k = key;
    unsigned count = bucketCount;
    FeslHandlerNode** array = buckets;
    FeslHandlerNode** slot = &array[k % count];
    FeslHandlerNode* entry = *slot;
    while (entry) {
        if (k == entry->key)
            break;
        entry = entry->next;
    }
    return entry ? Iterator(entry, slot) : Iterator(array[count], &array[count]);
}
