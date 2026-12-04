#include "NameEntryPool.h"
#include <new>
#include "ECBase/ECString.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"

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

template __declspec(noinline) void std::vector<ScriptVariableNames::Entry *>::resize(size_type); // 0x0063D330

// Allocates a block of entries and appends its slots.
// FUNCTION: 0x004E8060
unsigned char NameEntryPool::Grow(unsigned int n)
{
    unsigned int count = n;
    if (count <= 1)
        count = 1;
    ScriptVariableNames::Entry *block =
        (ScriptVariableNames::Entry *)::operator new(count * sizeof(ScriptVariableNames::Entry));
    if (!block)
        return 0;
    blocks.push_back(block);
    unsigned int index = slots.InlineSize();
    slots.resize(index + count);
    for (unsigned int i = 0; i < count; ++i)
        slots[index + i] = block + i;
    return 1;
}

// FUNCTION: 0x004E8110
void *NameEntryPool::Allocate()
{
    ScriptVariableNames::Entry *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int capacity = slots.InlineSize();
        unsigned int used = inUse;
        if (used < capacity)
        {
            inUse = used + 1;
            result = slots[used];
        }
        else
        {
            if (capacity <= 1)
                capacity = 1;
            if (Grow(capacity))
            {
                used = inUse;
                inUse = used + 1;
                result = *(ScriptVariableNames::Entry **)slots.At(used);
            }
        }
        lock.Unlock();
    }
    return result;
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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
