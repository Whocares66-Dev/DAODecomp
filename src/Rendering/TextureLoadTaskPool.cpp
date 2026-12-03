#include "TexManager/TextureLoadTaskPool.h"
#include "Multithreading/ScopedLock.h"
#include <new>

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
void TexManager::TextureLoadTaskPool::Free(void **ptr)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = freeList.IndexOf(*(TextureLoadTask **)ptr);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= (unsigned int)unk20)
    {
        return;
    }
    ((TextureLoadTask *)*ptr)->~TextureLoadTask();
    unk20 = unk20 - 1;
    freeList[idx] = freeList[unk20];
    freeList[unk20] = *(TextureLoadTask **)ptr;
    *ptr = 0;
}

// From src/Rendering/0x00849DA0_TexManager_TextureLoadTaskPool_FreeAll.cpp
// FUNCTION: 0x00849DA0
void TexManager::TextureLoadTaskPool::FreeAll()
{
    for (unsigned int i = 0; i < (unsigned int)unk20; ++i)
    {
        void **ptr = (void **)freeList.GetOrDefault(i);
        Free(ptr);
    }
    unk20 = 0;
}

// From
// src/Rendering/0x00849DF0_TexManager_TextureLoadTaskPool_TextureLoadTaskPool.cpp
// FUNCTION: 0x00849DF0
TexManager::TextureLoadTaskPool::~TextureLoadTaskPool()
{
    FreeAll();
    unsigned int i = 0;
    if (OutOfLineSize(blocks) > 0)
    {
        do
        {
            ::operator delete(*blocks.GetOrDefault(i));
            ++i;
        } while (i < OutOfLineSize(blocks));
    }
}

// From src/Rendering/0x0084A580_TexManager_TextureLoadTaskPool_Alloc.cpp
// FUNCTION: 0x0084A580
void *TexManager::TextureLoadTaskPool::Alloc()
{
    void *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = freeList.size();
        unsigned int idx = unk20;
        if (idx < count)
        {
            unk20 = idx + 1;
            result = freeList[idx];
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (AddBlock(count))
            {
                idx = unk20;
                unk20 = idx + 1;
                const ECBase::ECDynArray<TextureLoadTask *> &tasks = freeList;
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
TexManager::TextureLoadTaskPool::TextureLoadTaskPool(unsigned int initialCount) : unk20(0), mutex(false, 0)
{
    if (initialCount > 0)
    {
        AddBlock(initialCount);
    }
}

// From src/Rendering/0x0084AC60_TexManager_TextureLoadTaskPool_AllocateTask.cpp
// FUNCTION: 0x0084AC60
TexManager::TextureLoadTask *TexManager::TextureLoadTaskPool::AllocateTask()
{
    TextureLoadTask *t = (TextureLoadTask *)Alloc();
    if (t)
    {
        new (t) TextureLoadTask();
    }
    return t;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
#include "ECBase/ECDynArrayOps.h"
