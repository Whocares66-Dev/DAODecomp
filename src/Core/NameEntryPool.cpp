#include "NameEntryPool.h"
#include <new>
#include "ECBase/ECString.h"
#include "Multithreading/ScopedLock.h"

template __declspec(noinline) void std::vector<ScriptVariableNames::Entry *>::resize(size_type);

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

// NONMATCHING: 66 bytes differ; VC8 register colouring (this in edi, the new block in ebx; the exe has them the other way round) and the slot address kept as an index scaled each time instead of the exe's separate byte-offset counter
// FUNCTION: 0x004E8060
unsigned char NameEntryPool::Grow(unsigned int n)
{
    if (n <= 1)
        n = 1;
    char *block = (char *)::operator new(n * sizeof(ScriptVariableNames::Entry));
    if (!block)
        return 0;
    blocks.push_back(block);
    unsigned int index = slots.size();
    slots.resize(index + n);
    for (; n > 0; --n)
    {
        *slots.GetOrDefault(index) = (ScriptVariableNames::Entry *)block;
        ++index;
        block += sizeof(ScriptVariableNames::Entry);
    }
    return 1;
}

// FUNCTION: 0x004E8110
void *NameEntryPool::Allocate()
{
    ScriptVariableNames::Entry *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = slots.size();
        unsigned int index = inUse;
        if (index < count)
        {
            inUse = index + 1;
            result = *slots.GetOrDefault(index);
        }
        else
        {
            if (count <= 1)
                count = 1;
            if (Grow(count))
            {
                index = inUse;
                inUse = index + 1;
                result = *(ScriptVariableNames::Entry **)slots.At(index);
            }
        }
        lock.Unlock();
    }
    return result;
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
