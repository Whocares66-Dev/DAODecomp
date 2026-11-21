#include "../../include/TexManager/TextureLoadTaskPool.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
bool Unlock();
};
}

class Core {
public:
    template<class T> unsigned int VectorIndexOf(T* value);
};

class VirtualTask {
public:
    virtual void Release(int flags);
};

void operator_delete(void* p);

void* __cdecl operator_new(unsigned int size);

// From src/Rendering/0x00849C80_TexManager_TextureLoadTaskPool_Free.cpp
// FUNCTION: 0x00849C80
void TexManager::TextureLoadTaskPool::Free(void **ptr)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = ((Core*)&freeList)->VectorIndexOf<unsigned int>((unsigned int*)ptr);
    if (idx == 0xffffffff) {
        return;
    }
    if (idx >= (unsigned int)unk20) {
        return;
    }
    ((VirtualTask*)*ptr)->Release(0);
    unk20 = unk20 - 1;
    freeList[idx] = freeList[unk20];
    freeList[unk20] = *ptr;
    *ptr = 0;
    return;
}

// From src/Rendering/0x00849DA0_TexManager_TextureLoadTaskPool_FreeAll.cpp
// FUNCTION: 0x00849DA0
void TexManager::TextureLoadTaskPool::FreeAll()
{
    for (unsigned int i = 0; i < (unsigned int)unk20; ++i) {
        void** ptr;
        if (i < freeList.size()) {
            ptr = (void**)(freeList.first + i);
        } else {
            ptr = &std::vector<void*>::s_default;
        }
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
    if (blocks.size() > 0) {
        do {
            operator_delete((void*)blocks.At(i));
            ++i;
        } while (i < blocks.size());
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
    unsigned char* block = (unsigned char*)operator_new(n * 0x48);
    if (block == 0) {
        return false;
    }
    reinterpret_cast<void*&>(count) = (void*)block;
    ((std::vector<void*>&)blocks).push_back(reinterpret_cast<void*&>(count));
    std::vector<unsigned int>& list = (std::vector<unsigned int>&)freeList;
    unsigned int idx = ((const std::vector<unsigned int>&)list).size();
    list.resize(idx + n);
    if (n > 0) {
    count = idx * 4;
    do {
        void** slot;
        if (list.first == 0 || idx >= ((const std::vector<unsigned int>&)list).size()) {
            slot = &std::vector<void*>::s_default;
        } else {
            slot = (void**)list.first;
            _ReadWriteBarrier();
            (char*&)slot += count;
        }
        _ReadWriteBarrier();
        count += 4;
        *slot = (void*)block;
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
            result = freeList[idx];
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (AddBlock(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = freeList[idx];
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
void* TexManager::TextureLoadTaskPool::AllocateTask()
{
    TextureLoadTask* t = (TextureLoadTask*)Alloc();
    if (t) {
        new (t) TextureLoadTask();
    }
    return t;
}



