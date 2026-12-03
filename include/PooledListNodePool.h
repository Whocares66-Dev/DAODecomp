#pragma once
#include "Multithreading/Mutex.h"
#include <Multithreading/ScopedLock.h>
#include <ECBase/ECDynArray.h>

struct PooledListNode
{
    void *unk0;
    void *unk4;
    void *owner;
};

// Out of line in the exe (one folded body each); the pool's own element access
// stays inline.
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> std::vector<void *>::size_type std::vector<void *>::size() const;
template <> void std::vector<PooledListNode *>::resize(size_type);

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
    ECBase::ECDynArray<void *> nodes;
    ECBase::ECDynArray<PooledListNode *> freeList;
    unsigned int unk20;
    Multithreading::Mutex lock;
};
