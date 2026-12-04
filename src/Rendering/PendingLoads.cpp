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

// FUNCTION: 0x0084ACC0
Multithreading::SynchSafePointer<Graphics::Texture> TexManager::PendingLoads::QueueLoad(ECBase::ECString *name,
                                                                                        int flag,
                                                                                        const Resources &resource)
{
    Graphics::Texture *tex = 0;
    ECBase::ECString lowered = ((ECBase::ECString *)name)->ToLowerAscii();
    tex = new Graphics::Texture();
    if (tex == 0)
    {
        return Multithreading::SynchSafePointer<Graphics::Texture>(0);
    }
    TexManager::TextureManager *tm = TexManager::TextureManager::Get();
    tex->SetNativeTexture(tm->submitResource);
    tex->ownsNative = false;
    Multithreading::SynchSafePointer<Graphics::Texture> texture(tex);
    if (map.size() >= 0x400)
        WaitAndClear();
    TextureLoadTask *task = static_cast<TextureLoadTaskPool *>(&pool)->AllocateTask();
    if (task != 0)
    {
        task->name = *name;
        if (task->name.find(L'.', 0) == -1)
            task->name.append(L".dds");
        task->texture = texture;
        task->flag = flag;
        task->res = resource;
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
        map[lowered] = task;
    }
    return texture;
}
