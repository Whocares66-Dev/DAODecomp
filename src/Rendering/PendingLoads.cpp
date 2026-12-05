#include "TexManager/PendingLoads.h"
#include "TexManager/TextureManager.h"
#include "ECBase/ECString.h"
#include "ECBase/ECStringHashParams.h"
#include "Multithreading/ThreadManager.h"

namespace Multithreading
{
void Yield();
}

template __declspec(noinline) TexManager::TextureLoadTask *&stdext::hash_map<
    ECBase::ECString, TexManager::TextureLoadTask *>::operator[](const ECBase::ECString &);

// From src/Rendering/0x0084AA60_TexManager_PendingLoads_PendingLoads.cpp
// FUNCTION: 0x0084AA60
TexManager::PendingLoads::PendingLoads() : StringMap<TextureLoadTask *, ECBase::ECString>(0), pool(0x400)
{
}

// From src/Rendering/0x0084AAC0_TexManager_PendingLoads_PendingLoads.cpp
// FUNCTION: 0x0084AAC0
TexManager::PendingLoads::~PendingLoads()
{
    Cursor cursor = First();
    while (cursor.second)
    {
        TextureLoadTask *task = GetValue(cursor);
        pool.Release(&task);
        Next(cursor);
    }
    map.clear();
}

// FUNCTION: 0x0084ABB0
void TexManager::PendingLoads::WaitAndClear()
{
    Cursor cursor = First();
    while (cursor.second)
    {
        TextureLoadTask *task = GetValue(cursor);
        TextureLoadTask *__restrict rt = task;
        TextureLoadTask *p = task;
        if (!rt->done)
        {
            do
            {
                Multithreading::Yield();
            } while (!task->done);
        }
        pool.Release(&p);
        Next(cursor);
    }
    map.clear();
}
