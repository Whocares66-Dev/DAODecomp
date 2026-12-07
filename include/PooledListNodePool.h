#pragma once
#include "Multithreading/Mutex.h"
#include <Multithreading/ScopedLock.h>
#include <ECBase/ECDynArray.h>

struct PooledListNode
{
    void *prev;
    void *next;
    void *value;
};

class PooledListNodePool
{
  public:
    void FreeNode(void **node);
    ~PooledListNodePool();
    void FreeAll();
    PooledListNode *AllocateSlot();
    void *AllocateNode();
    bool Grow(unsigned int nodeCount);
    PooledListNodePool(unsigned int initialNodes);
    ECBase::ECDynArray<void *> nodes;
    ECBase::ECDynArray<PooledListNode *> freeList;
    unsigned int unk20;
    Multithreading::Mutex lock;
};
