#pragma once

template <class T> class ChunkPool;

struct PooledListNode
{
    PooledListNode *prev; // +0x0
    PooledListNode *next; // +0x4
    void *value;          // +0x8

    PooledListNode()
    {
        value = 0;
        next = 0;
        prev = 0;
    }
    ~PooledListNode()
    {
        value = 0;
    }
};

class PooledList
{
  public:
    typedef PooledListNode Node;
    void Clear();
    void *GetNodeValue(Node *node);
    void *StepForward(Node **iterator);
    void *StepBack(Node **iterator);
    static ChunkPool<Node> s_nodePool;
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
    Node *head;         // +0x0
    Node *tail;         // +0x4
    volatile int count; // +0x8, each update uses the stored count
};
