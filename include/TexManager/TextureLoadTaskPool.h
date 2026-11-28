#pragma once
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "TexManager/TextureLoadTask.h"

// The exe calls vector::_Tidy itself from the pool's destructor and unwinding
// code.
namespace std
{
template <> void vector<void *>::_Tidy() throw();
} // namespace std
namespace TexManager
{
class TextureLoadTask;
}
namespace std
{
template <> void vector<TexManager::TextureLoadTask *>::_Tidy() throw();
}
template <> inline ECBase::ECDynArray<void *>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<TexManager::TextureLoadTask *>::~ECDynArray()
{
}

namespace TexManager
{
// The pool PendingLoads::QueueLoad takes its TextureLoadTasks (0x48 bytes each)
// from: blocks of tasks, and a free list holding every task's address, the
// first unk20 of them in use (0x44 bytes; constructor 0x0084A740).
class TextureLoadTaskPool
{
  public:
    TextureLoadTaskPool(unsigned int initialCount);
    ~TextureLoadTaskPool();
    bool AddBlock(unsigned int count);
    void Free(void **ptr);
    void FreeAll();
    void *Alloc();
    TextureLoadTask *AllocateTask();
    ECBase::ECDynArray<void *> blocks;              // +0x00 each block allocation
    ECBase::ECDynArray<TextureLoadTask *> freeList; // +0x10 every task's address, the used ones first (<void*>: its
                                                    // out-of-range default is 0x00C39ED0, the one <void*>
                                                    // s_default; the count constructor 0x0040D610 is a 4-byte fold)
    int unk20;                                      // +0x20 the number in use
    Multithreading::Mutex mutex;                    // +0x24
};
} // namespace TexManager
