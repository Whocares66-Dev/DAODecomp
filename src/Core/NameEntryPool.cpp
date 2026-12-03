#include "NameEntryPool.h"
#include <new>
#include "ECBase/ECString.h"
#include "Multithreading/ScopedLock.h"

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

// FUNCTION: 0x004E78B0
void NameEntryPool::ReleaseEntry(ScriptVariableNames::Entry **p)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = slots.IndexOf(*p);
    if (idx == 0xffffffff)
        return;
    if (idx >= inUse)
        return;
    (*p)->~Entry();
    --inUse;
    slots[idx] = slots[inUse];
    slots[inUse] = *p;
    *p = 0;
}

// FUNCTION: 0x004E7A20
NameEntryPool::~NameEntryPool()
{
    ReleaseAllEntries();
    for (unsigned int i = 0; i < blocks.size(); ++i)
        ::operator delete(blocks[i]);
}

// FUNCTION: 0x004E8350
NameEntryPool::NameEntryPool(unsigned int count) : blocks(0), slots(0), inUse(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

// FUNCTION: 0x004E83E0
ScriptVariableNames::Entry *NameEntryPool::AllocateEntry()
{
    ScriptVariableNames::Entry *entry = (ScriptVariableNames::Entry *)Allocate();
    if (entry)
    {
        new (entry) ScriptVariableNames::Entry;
    }
    return entry;
}
