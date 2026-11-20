#include <stdlib.h>
struct Entry { int a,b,c,d; };
struct BufferOwner { Entry* data; int count; int capacity; void FUN_008DA110(int); };
// Resizes the allocation and copies its existing entries.
// FUNCTION: 0x008DA110
void BufferOwner::FUN_008DA110(int n) {
    capacity = n;
    Entry* oldData = data;
    data = (Entry*)malloc(n * sizeof(Entry));
    for (int i = 0; i < count; ++i)
        data[i] = oldData[i];
    if (oldData) free(oldData);
}
