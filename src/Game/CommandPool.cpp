#include "PCH/GamePCH.h"
#include "CommandPool.h"
#include "AIMaster.h"
#include "CClientExoApp.h"
#include "CSCommandHandler.h"
#include "Core/ListQueue.h"
#include "ECBase/ECDynArrayOps.h"
template __declspec(noinline) void std::vector<Command *>::resize(size_type n); // 0x0063D330

extern CClientExoApp *g_clientExoApp;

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
