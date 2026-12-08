#pragma once
#include "Multithreading/Mutex.h"
#include <Multithreading/ScopedLock.h>
#include <ECBase/ECDynArray.h>

struct PooledListNode
{
    PooledListNode *prev;
    PooledListNode *next;
    void *value;
};

class PooledListNodePool
{
  public:
    void FreeNode(PooledListNode **node);
    ~PooledListNodePool();
    void FreeAll();
    PooledListNode *AllocateSlot();
    PooledListNode *AllocateNode();
    bool Grow(unsigned int nodeCount);
    PooledListNodePool(unsigned int initialNodes);
    ECBase::ECDynArray<void *> nodes;
    ECBase::ECDynArray<PooledListNode *> freeList;
    unsigned int unk20;
    Multithreading::Mutex lock;
};
