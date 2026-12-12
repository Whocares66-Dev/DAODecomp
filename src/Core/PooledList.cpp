#include "PCH/CorePCH.h"
#include "PooledList.h"
#include "ChunkPool.h"

template __declspec(noinline) void std::vector<PooledListNode *>::resize(size_type);

// FUNCTION: 0x00A37E40
void *PooledList::GetNodeValue(Node *node)
{
    if (node == 0)
    {
        return 0;
    }
    return node->value;
}

// FUNCTION: 0x00A37E60
void *PooledList::StepForward(Node **iterator)
{
    Node *node = *iterator;
    if (node == 0)
    {
        return 0;
    }
    Node *next = node->next;
    if (next == 0)
    {
        *iterator = next;
        return 0;
    }
    *iterator = next;
    return next->value;
}

// FUNCTION: 0x00A37E80
void *PooledList::StepBack(Node **iterator)
{
    if (*iterator != 0)
    {
        if ((*iterator)->prev == 0)
        {
            *iterator = 0;
            return 0;
        }
        *iterator = (*iterator)->prev;
        return (*iterator)->value;
    }
    return 0;
}

// FUNCTION: 0x00A37EB0 ECBase::ECDynArray<PooledListNode *>::At

// FUNCTION: 0x00A37EE0 ChunkPool<PooledListNode>::Release

// FUNCTION: 0x00A38000 ChunkPool<PooledListNode>::ReleaseAll

// FUNCTION: 0x00A38050
void PooledList::Clear()
{
    Node *p = head;
    while (p != 0)
    {
        Node *node = p;
        p = node->next;
        s_nodePool.Release(&node);
    }
}

// FUNCTION: 0x00A38080
void *PooledList::RemoveNode(Node *node)
{
    if (node == 0)
    {
        return 0;
    }
    Node *prev = node->prev;
    Node *next = node->next;
    void *result = node->value;
    Node *removed = node;
    if (prev != 0)
    {
        prev->next = next;
    }
    if (next != 0)
    {
        next->prev = prev;
    }
    if (tail == node)
    {
        tail = node->prev;
    }
    if (head == node)
    {
        head = node->next;
    }
    s_nodePool.Release(&removed);
    count = count - 1;
    return result;
}

// FUNCTION: 0x00A380E0
void *PooledList::PopFront()
{
    Node *node = head;
    if (node == 0)
    {
        return 0;
    }
    void *value = node->value;
    Node *freed = node;
    Node *next = node->next;
    head = next;
    if (next == 0)
    {
        tail = 0;
    }
    else
    {
        next->prev = 0;
    }
    s_nodePool.Release(&freed);
    count = count - 1;
    return value;
}

// FUNCTION: 0x00A38130 ChunkPool<PooledListNode>::~ChunkPool

// FUNCTION: 0x00A381E0 ChunkPool<PooledListNode>::Grow

// FUNCTION: 0x00A38290 ChunkPool<PooledListNode>::Acquire

// FUNCTION: 0x00A38380 ChunkPool<PooledListNode>::ChunkPool

// FUNCTION: 0x00A38410 ChunkPool<PooledListNode>::AcquireAndInit

// FUNCTION: 0x00A38430
void PooledList::PushFront(void *value)
{
    Node *node = s_nodePool.AcquireAndInit();
    node->next = head;
    node->prev = 0;
    if (head != 0)
    {
        head->prev = node;
    }
    head = node;
    node->value = value;
    if (tail == 0)
    {
        tail = node;
    }
    count++;
}

// FUNCTION: 0x00A38470
void PooledList::PushBack(void *value)
{
    Node *n = s_nodePool.AcquireAndInit();
    n->prev = tail;
    n->next = 0;
    if (tail != 0)
    {
        tail->next = n;
    }
    tail = n;
    n->value = value;
    if (head == 0)
    {
        head = n;
    }
    count++;
}

// FUNCTION: 0x00A384B0
PooledList::Node *PooledList::InsertAfter(void *value, Node *afterNode)
{
    if (afterNode == 0)
    {
        return 0;
    }
    Node *node = s_nodePool.AcquireAndInit();
    node->next = afterNode->next;
    if (afterNode->next != 0)
    {
        afterNode->next->prev = node;
    }
    afterNode->next = node;
    node->prev = afterNode;
    node->value = value;
    if (tail == afterNode)
    {
        tail = node;
    }
    if (head == 0)
    {
        head = node;
    }
    count = count + 1;
    return node;
}

// FUNCTION: 0x00A38500
PooledList::Node *PooledList::InsertBefore(void *value, Node *beforeNode)
{
    if (beforeNode == 0)
    {
        return 0;
    }
    Node *node = PooledList::s_nodePool.AcquireAndInit();
    node->next = beforeNode;
    node->prev = beforeNode->prev;
    if (beforeNode->prev != 0)
    {
        beforeNode->prev->next = node;
    }
    beforeNode->prev = node;
    node->value = value;
    if (tail == 0)
    {
        tail = node;
    }
    if (head == beforeNode)
    {
        head = node;
    }
    count = count + 1;
    return node;
}

// FUNCTION: 0x00AD4860 `dynamic initializer for 'PooledList::s_nodePool''
// FUNCTION: 0x00AD9370 `dynamic atexit destructor for 'PooledList::s_nodePool''
ChunkPool<PooledListNode> PooledList::s_nodePool(32);
