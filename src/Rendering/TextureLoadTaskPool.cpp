#include "TexManager/TextureLoadTaskPool.h"
#include "Multithreading/ScopedLock.h"
#include <new>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// Out of line in the exe (0x0067D390, one folded body for every 4-byte-element vector): the destructor's loop calls it
// for the blocks. Declared for an element type nothing else here uses, so the other vectors' size() stays inline.
template<> std::vector<int>::size_type std::vector<int>::size() const;
// Out of line (0x006F1340, the pointer vectors' push_back): the call keeps the argument's slot in memory.
template<> void std::vector<void*>::push_back(void* const&);
static inline unsigned int OutOfLineSize(const ECBase::ECDynArray<void*>& v)
{
    return reinterpret_cast<const std::vector<int>&>(v).size();
}

// From src/Rendering/0x00849C80_TexManager_TextureLoadTaskPool_Free.cpp
// FUNCTION: 0x00849C80
void TexManager::TextureLoadTaskPool::Free(void **ptr)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = freeList.IndexOf(*(unsigned int*)ptr);
    if (idx == 0xffffffff) {
        return;
    }
    if (idx >= (unsigned int)unk20) {
        return;
    }
    ((TextureLoadTask*)*ptr)->~TextureLoadTask();
    unk20 = unk20 - 1;
    freeList[idx] = freeList[unk20];
    freeList[unk20] = (unsigned int)*ptr;
    *ptr = 0;
    return;
}

// From src/Rendering/0x00849DA0_TexManager_TextureLoadTaskPool_FreeAll.cpp
// FUNCTION: 0x00849DA0
void TexManager::TextureLoadTaskPool::FreeAll()
{
    for (unsigned int i = 0; i < (unsigned int)unk20; ++i) {
        void** ptr = (void**)freeList.GetOrDefault(i);
        Free(ptr);
    }
    unk20 = 0;
}

// From src/Rendering/0x00849DF0_TexManager_TextureLoadTaskPool_TextureLoadTaskPool.cpp
// FUNCTION: 0x00849DF0
TexManager::TextureLoadTaskPool::~TextureLoadTaskPool()
{
    FreeAll();
    unsigned int i = 0;
    if (OutOfLineSize(blocks) > 0) {
        do {
            ::operator delete(*blocks.GetOrDefault(i));
            ++i;
        } while (i < OutOfLineSize(blocks));
    }
}

// From src/Rendering/0x0084A4D0_TexManager_TextureLoadTaskPool_AddBlock.cpp
// FUNCTION: 0x0084A4D0
bool TexManager::TextureLoadTaskPool::AddBlock(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1) {
        n = 1;
    }
    unsigned char* block = (unsigned char*)::operator new(n * 0x48);
    if (block == 0) {
        return false;
    }
    reinterpret_cast<void*&>(count) = (void*)block;
    blocks.push_back(reinterpret_cast<void*&>(count));
    ECBase::ECDynArray<unsigned int>& list = freeList;
    unsigned int idx = list.size();
    list.Resize(idx + n);
    if (n > 0) {
        count = idx * 4;
        do {
            unsigned int* slot;
            unsigned int* first = list.RawFirst();
            if (first == 0 || idx >= (unsigned int)(list.RawLast() - first)) {
                slot = &ECBase::ECDynArray<unsigned int>::s_default;
            } else {
                slot = first;
                _ReadWriteBarrier();
                (char*&)slot += count;
            }
            _ReadWriteBarrier();
            count += 4;
            *slot = (unsigned int)block;
            ++idx;
            block += 0x48;
            --n;
        } while (n != 0);
    }
    return true;
}

// From src/Rendering/0x0084A580_TexManager_TextureLoadTaskPool_Alloc.cpp
// FUNCTION: 0x0084A580
void* TexManager::TextureLoadTaskPool::Alloc()
{
    void* result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1)) {
        unsigned int count = freeList.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = (void*)freeList[idx];
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (AddBlock(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = (void*)*(unsigned int*)freeList.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Rendering/0x0084A740_TexManager_TextureLoadTaskPool_TextureLoadTaskPool.cpp
// FUNCTION: 0x0084A740
TexManager::TextureLoadTaskPool::TextureLoadTaskPool(unsigned int initialCount) : unk20(0), mutex(false, 0)
{
    if (initialCount > 0) {
        AddBlock(initialCount);
    }
}

// From src/Rendering/0x0084AC60_TexManager_TextureLoadTaskPool_AllocateTask.cpp
// FUNCTION: 0x0084AC60
TexManager::TextureLoadTask* TexManager::TextureLoadTaskPool::AllocateTask()
{
    TextureLoadTask* t = (TextureLoadTask*)Alloc();
    if (t) {
        new (t) TextureLoadTask();
    }
    return t;
}



