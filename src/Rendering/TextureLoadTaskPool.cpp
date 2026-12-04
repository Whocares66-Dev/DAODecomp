#include "TexManager/TextureLoadTaskPool.h"
#include "Multithreading/ScopedLock.h"
#include <new>
#include "ECBase/ECDynArrayOps.h"

namespace std
{
template <> void vector<void *>::_Tidy() throw();
} // namespace std
template __declspec(noinline) __declspec(nothrow) void std::vector<TexManager::TextureLoadTask *>::_Tidy();
template <> inline ECBase::ECDynArray<void *>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<TexManager::TextureLoadTask *>::~ECDynArray()
{
}

// Out of line in the exe (0x0067D390, one folded body for every 4-byte-element
// vector): the destructor's loop calls it for the blocks. Declared for an
// element type nothing else here uses, so the other vectors' size() stays
// inline.
template __declspec(noinline) std::vector<int>::size_type std::vector<int>::size() const;
static inline unsigned int OutOfLineSize(const ECBase::ECDynArray<void *> &v)
{
    return reinterpret_cast<const std::vector<int> &>(v).size();
}

// FUNCTION: 0x00849C50 ECBase::ECDynArray<TexManager::TextureLoadTask *>::operator[]
template __declspec(noinline) TexManager::TextureLoadTask *const &ECBase::ECDynArray<
    TexManager::TextureLoadTask *>::operator[](unsigned int) const;

// From src/Rendering/0x00849C80_TexManager_TextureLoadTaskPool_Free.cpp
// FUNCTION: 0x00849C80
template <> void ChunkPool<TexManager::TextureLoadTask>::Release(TexManager::TextureLoadTask **ptr)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*ptr);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= usedCount)
    {
        return;
    }
    (*ptr)->~TextureLoadTask();
    usedCount = usedCount - 1;
    records[idx] = records[usedCount];
    records[usedCount] = *ptr;
    *ptr = 0;
}

// From src/Rendering/0x00849DA0_TexManager_TextureLoadTaskPool_FreeAll.cpp
// FUNCTION: 0x00849DA0
template <> void ChunkPool<TexManager::TextureLoadTask>::ReleaseAll()
{
    for (unsigned int i = 0; i < usedCount; ++i)
    {
        TexManager::TextureLoadTask **ptr = records.GetOrDefault(i);
        Release(ptr);
    }
    usedCount = 0;
}

// From
// src/Rendering/0x00849DF0_TexManager_TextureLoadTaskPool_TextureLoadTaskPool.cpp
// FUNCTION: 0x00849DF0
template <> ChunkPool<TexManager::TextureLoadTask>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (OutOfLineSize(chunks) > 0)
    {
        do
        {
            ::operator delete(*chunks.GetOrDefault(i));
            ++i;
        } while (i < OutOfLineSize(chunks));
    }
}

// From src/Rendering/0x0084A580_TexManager_TextureLoadTaskPool_Alloc.cpp
// FUNCTION: 0x0084A580
template <> TexManager::TextureLoadTask *ChunkPool<TexManager::TextureLoadTask>::Acquire()
{
    TexManager::TextureLoadTask *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = records[idx];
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
                const ECBase::ECDynArray<TexManager::TextureLoadTask *> &tasks = records;
                result = tasks[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

// From
// src/Rendering/0x0084A740_TexManager_TextureLoadTaskPool_TextureLoadTaskPool.cpp
// FUNCTION: 0x0084A740
template <> ChunkPool<TexManager::TextureLoadTask>::ChunkPool(unsigned int initialCount) : usedCount(0), mutex(false, 0)
{
    if (initialCount > 0)
    {
        Grow(initialCount);
    }
}

// From src/Rendering/0x0084AC60_TexManager_TextureLoadTaskPool_AllocateTask.cpp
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

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
