#include "CommandPool.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CSCommandHandler.h"
template __declspec(noinline) void std::vector<Command *>::resize(size_type n); // 0x0063D330
// ~ChunkPool<Command> reads the blocks' count through the unsigned vector's size
// 0x0067D390 (one body for every element type).
template __declspec(noinline) std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

extern CClientExoApp *g_clientExoApp;

struct ListQueue
{
    int unk0;
    int unk4;
    int count;
    unsigned int PopFront();
};

// From src/Game/0x0066DE30_CommandPool_Release.cpp
// FUNCTION: 0x0066DE30
template <> void ChunkPool<Command>::Release(Command **param_1)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*param_1);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= usedCount)
    {
        return;
    }
    (*param_1)->FreeData();
    usedCount = usedCount - 1;
    *records.GetOrDefault(idx) = *records.GetOrDefault(usedCount);
    *records.GetOrDefault(usedCount) = *param_1;
    *param_1 = 0;
}

// From src/Game/0x006744E0_CommandPool_AddBlock.cpp
// FUNCTION: 0x006744E0
template <> bool ChunkPool<Command>::Grow(unsigned int count)
{
    unsigned int n = count;
    if (n <= 1)
    {
        n = 1;
    }
    Command *block = static_cast<Command *>(::operator new(n * sizeof(Command)));
    if (block == 0)
    {
        return false;
    }
    chunks.push_back(static_cast<void *>(block));
    ECBase::ECDynArray<Command *> *list = &records;
    int used = list->size();
    list->resize(used + n);
    for (unsigned int i = 0; i < n; ++i)
    {
        *list->GetOrDefault(used + i) = block + i;
    }
    return true;
}

// From src/Game/0x006749A0_CommandPool_TakeFreeCommand.cpp
// FUNCTION: 0x006749A0
template <> Command *ChunkPool<Command>::Acquire()
{
    Command *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = *records.GetOrDefault(idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = *(Command **)records.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Game/0x00674A90_CommandPool_AllocateCommand.cpp
// FUNCTION: 0x00674A90
Command *CommandPool::AllocateCommand()
{
    Command *c = Acquire();
    if (c != 0)
    {
        new (c) Command();
    }
    return c;
}

// From src/Game/0x00698420_CommandPool_ReleaseQueue.cpp
// FUNCTION: 0x00698420
void CommandPool::ReleaseQueue(void *listQueue)
{
    ListQueue *q = (ListQueue *)listQueue;
    while (q->count != 0)
    {
        unsigned int item = q->PopFront();
        Release(reinterpret_cast<Command **>(&item));
    }
}

// From src/Game/0x00745A90_CommandPool_ReleaseAll.cpp
// FUNCTION: 0x00745A90
template <> void ChunkPool<Command>::ReleaseAll()
{
    unsigned int i = 0;
    if (usedCount > 0)
    {
        do
        {
            Command **ref;
            if (i < records.Count())
            {
                ref = records.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<Command *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < usedCount);
    }
    usedCount = 0;
}

// From src/Game/0x00745BA0_CommandPool_CommandPool.cpp
// FUNCTION: 0x00745BA0
template <> ChunkPool<Command>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int> *)this)->size() > 0)
    {
        do
        {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < ((std::vector<unsigned int> *)this)->size());
    }
}

// From src/Game/0x00746490_CommandPool_CommandPool.cpp
// FUNCTION: 0x00746490
template <>
ChunkPool<Command>::ChunkPool(unsigned int initialBlocks) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (initialBlocks > 0)
    {
        Grow(initialBlocks);
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
