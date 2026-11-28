#pragma once

#include "dao_vc8_intrin.h"
#include <xutility>

#include "PooledListNodePool.h"

class PooledList
{
  public:
    void Clear();
    ~PooledList();
    void *GetNodeValue(void *node);
    void *StepForward(void **iterator);
    void *StepBack(void **iterator);
    static PooledListNodePool s_nodePool;
    void *RemoveNode(void *node);
    void *PopFront();
    void PushFront(void *value);
    void PushBack(void *value);
    void *InsertAfter(void *value, void *afterNode);
    void *InsertBefore(void *value, void *beforeNode);
    union {
        void *head;
        void *unk0;
        PooledList *list;
    };
    union {
        void *tail;
        void *unk4;
    };
    union {
        int count;
        int unk8;
    };
};
