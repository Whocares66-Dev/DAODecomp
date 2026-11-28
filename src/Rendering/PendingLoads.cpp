#include "TexManager/PendingLoads.h"
#include "TexManager/TextureManager.h"
#include "ECBase/ECString.h"
#include "Multithreading/ThreadManager.h"
#include "Stub.h"

template <>
StringMap<TexManager::TextureLoadTask *, ECBase::ECString>::StringMap(TexManager::TextureLoadTask *defaultValue);

typedef TexManager::PendingLoads::Map PendingLoadMap;

template <> void std::list<PendingLoadMap::value_type>::clear();

template <>
void std::vector<PendingLoadMap::_Myvec_value_type>::_Assign_n(size_type, const PendingLoadMap::_Myvec_value_type &);

namespace Multithreading
{
void Yield();
}

template <> void std::list<TexManager::PendingLoads::Map::value_type>::clear();

template <>
void std::vector<TexManager::PendingLoads::Map::_Myvec_value_type>::_Assign_n(
    size_type, const TexManager::PendingLoads::Map::_Myvec_value_type &);

template <>
TexManager::TextureLoadTask *&stdext::hash_map<ECBase::ECString, TexManager::TextureLoadTask *>::operator[](
    const ECBase::ECString &);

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
        pool.Free((void **)&task);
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
        void *p = task;
        if (!rt->done)
        {
            do
            {
                Multithreading::Yield();
            } while (!task->done);
        }
        pool.Free(&p);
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
    ((Stub *)tex)->SetDword_0xC(tm->submitResource);
    tex->ownsNative = false;
    Multithreading::SynchSafePointer<Graphics::Texture> texture(tex);
    if (map.size() >= 0x400)
        WaitAndClear();
    TextureLoadTask *task = pool.AllocateTask();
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
