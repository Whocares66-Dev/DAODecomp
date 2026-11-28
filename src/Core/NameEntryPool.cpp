#include "NameEntryPool.h"

// FUNCTION: 0x004E79D0
void NameEntryPool::ReleaseAllEntries()
{
    unsigned int i = 0;
    if (inUse > 0)
    {
        do
        {
            ReleaseEntry(&slots[i]);
            ++i;
        } while (i < inUse);
    }
    inUse = 0;
}
