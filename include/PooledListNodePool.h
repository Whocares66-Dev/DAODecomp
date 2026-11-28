#pragma once
#include "Multithreading/Mutex.h"
#include <Multithreading/ScopedLock.h>
#include <ECBase/ECDynArray.h>

// Out of line in the exe (one folded body each); the pool's own element access
// stays inline.
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::vector<void *>::resize(size_type);

class PooledListNodePool
{
  public:
    void FreeNode(void **node);
    ~PooledListNodePool();
    void FreeAll();
    void *AllocateSlot();
    void *AllocateNode();
    bool Grow(unsigned int nodeCount);
    PooledListNodePool(unsigned int initialNodes);
    ECBase::ECDynArray<unsigned int> nodes;
    ECBase::ECDynArray<void *> freeList;
    unsigned int unk20;
    Multithreading::Mutex lock;
};
