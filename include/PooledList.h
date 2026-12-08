#pragma once

#include "dao_vc8_intrin.h"
#include <xutility>

#include "PooledListNodePool.h"

class PooledList
{
  public:
    // A list node (PooledListNodePool's 0xC-byte element)
    typedef PooledListNode Node;
    void Clear();
    void *GetNodeValue(Node *node);
    void *StepForward(Node **iterator);
    void *StepBack(Node **iterator);
    static PooledListNodePool s_nodePool;
    void *RemoveNode(Node *node);
    void *PopFront();
    void PushFront(void *value);
    void PushBack(void *value);
    Node *InsertAfter(void *value, Node *afterNode);
    Node *InsertBefore(void *value, Node *beforeNode);
    PooledList()
    {
        tail = 0;
        head = 0;
        count = 0;
    }
    union {
        Node *head;
        Node *unk0;
    };
    union {
        Node *tail;
        Node *unk4;
    };
    union {
        volatile int count; // every access in the exe is a memory operation, never cached or moved
        int unk8;
    };
};
