// The original translation unit of 0x00849C50..0x0084ACC0: ChunkPool<TextureLoadTask>, TextureLoadTask,
// TextureLoadTaskPool, and PendingLoads.

#include "PCH/GraphicsPCH.h"
#include "TexManager/TextureLoadTask.h"
#include "TexManager/TextureLoadTaskPool.h"
#include "TexManager/PendingLoads.h"
#include "TexManager/TextureManager.h"
#include "ChunkPool.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECDynArrayOps.h"
#include "ECBase/ECStringHashParams.h"
#include "Graphics/Texture.h"
#include "Multithreading/ScopedLock.h"
#include "Multithreading/SynchSafePointer.h"
#include "Multithreading/ThreadManager.h"
#include "Resource.h"
#include "SmartData/Attribute.h"
#include "dao_vc8_intrin.h"
#include <new>

namespace Multithreading
{
void Yield();
}

typedef stdext::_Hmap_traits<ECBase::ECString, TexManager::TextureLoadTask *,
                             stdext::hash_compare<ECBase::ECString, std::less<ECBase::ECString> >,
                             std::allocator<std::pair<const ECBase::ECString, TexManager::TextureLoadTask *> >, false>
    PendingLoadMapTraits;
template <> __forceinline PendingLoadMapTraits::_Hmap_traits(const key_compare &) : comp()
{
}

template __declspec(noinline) TexManager::TextureLoadTask *&stdext::hash_map<
    ECBase::ECString, TexManager::TextureLoadTask *>::operator[](const ECBase::ECString &);

template <> void std::vector<void *>::push_back(void *const &);

template __declspec(noinline) void std::vector<TexManager::TextureLoadTask *>::resize(unsigned int);

namespace std
{
template <> void vector<void *>::_Tidy() throw();
} // namespace std

template <> inline ECBase::ECDynArray<void *>::~ECDynArray()
{
}

// FUNCTION: 0x00849C50 ECBase::ECDynArray<TexManager::TextureLoadTask *>::At

// FUNCTION: 0x00849C80 ChunkPool<TexManager::TextureLoadTask>::Release

// FUNCTION: 0x00849DA0 ChunkPool<TexManager::TextureLoadTask>::ReleaseAll

// FUNCTION: 0x00849DF0 ChunkPool<TexManager::TextureLoadTask>::~ChunkPool

// FUNCTION: 0x0084A4D0 ChunkPool<TexManager::TextureLoadTask>::Grow

// FUNCTION: 0x0084A580 ChunkPool<TexManager::TextureLoadTask>::Acquire

// FUNCTION: 0x0084A740 ChunkPool<TexManager::TextureLoadTask>::ChunkPool

// PendingLoads' base constructor, folded with the other pointer-sized maps' constructors.
// FUNCTION: 0x0084A7D0
template <>
inline __declspec(noinline) StringMap<TexManager::TextureLoadTask *, ECBase::ECString>::StringMap(
    TexManager::TextureLoadTask *value)
    : defaultValue(value)
{
}

// FUNCTION: 0x0084A840
TexManager::TextureLoadTask::TextureLoadTask() : Multithreading::Task(5), texture(0), done(false)
{
}

// FUNCTION: 0x0084A8C0
TexManager::TextureLoadTask::~TextureLoadTask()
{
}

// FUNCTION: 0x0084A930
int TexManager::TextureLoadTask::Execute(float unused)
{
    if (res.State() == 1)
    {
        return 2;
    }
    if (res.State() == 2)
    {
        TexManager::TextureManager *tm = TexManager::TextureManager::Get();
        Multithreading::SynchSafePointer<Graphics::Texture> local = tm->LoadTextureResource(name, &res, 0, flag);
        if (local.target != 0)
        {
            local.Get()->ownsNative = false;
            texture.Get()->LockMutex();
            int v = ((SmartData::Attribute<int> *)local.Get())->Get();
            texture.Get()->SetNativeTexture(reinterpret_cast<Graphics::TextureInternal *>(v));
            texture.Get()->ownsNative = true;
            texture.Get()->UnlockMutex();
        }
    }
    done = true;
    return 3;
}

// FUNCTION: 0x0084AA60
TexManager::PendingLoads::PendingLoads() : StringMap<TextureLoadTask *, ECBase::ECString>(0), pool(0x400)
{
}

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

// FUNCTION: 0x0084AC60
TexManager::TextureLoadTask *TexManager::TextureLoadTaskPool::AllocateTask()
{
    TextureLoadTask *t = Acquire();
    if (t)
    {
        new (t) TextureLoadTask();
    }
    return t;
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
