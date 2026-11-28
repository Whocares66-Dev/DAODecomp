#include "PooledList.h"

namespace ECMemory
{
}

// From src/Core/0x00A2CDA0_PooledList_PooledList.cpp
// FUNCTION: 0x00A2CDA0
PooledList::~PooledList()
{
    PooledList *p = list;
    if (p != 0)
    {
        p->Clear();
        ::operator delete(p);
    }
}

// From src/Core/0x00A37E40_PooledList_GetNodeValue.cpp
// FUNCTION: 0x00A37E40
void *PooledList::GetNodeValue(void *node)
{
    if (node == 0)
    {
        return 0;
    }
    return *(void **)((char *)node + 8);
}

// From src/Core/0x00A37E60_PooledList_StepForward.cpp
// FUNCTION: 0x00A37E60
void *PooledList::StepForward(void **iterator)
{
    void *node = *iterator;
    if (node == 0)
    {
        return 0;
    }
    void *next = *(void **)((char *)node + 4);
    if (next == 0)
    {
        *iterator = next;
        return 0;
    }
    *iterator = next;
    return *(void **)((char *)next + 8);
}

// From src/Core/0x00A37E80_PooledList_StepBack.cpp
// FUNCTION: 0x00A37E80
void *PooledList::StepBack(void **iterator)
{
    if (*iterator != 0)
    {
        if (**(int **)iterator == 0)
        {
            *iterator = 0;
            return 0;
        }
        *iterator = (void *)**(int **)iterator;
        return (void *)((*(int **)iterator)[2]);
    }
    return 0;
}

// From src/Core/0x00A38050_PooledList_Clear.cpp
// FUNCTION: 0x00A38050
void PooledList::Clear()
{
    void *p = head;
    while (p != 0)
    {
        void *node = p;
        p = *(void **)((char *)node + 4);
        s_nodePool.FreeNode(&node);
    }
}

// From src/Core/0x00A38080_PooledList_RemoveNode.cpp
// FUNCTION: 0x00A38080
void *PooledList::RemoveNode(void *node)
{
    if (node == 0)
    {
        return 0;
    }
    void *prev = *(void **)node;
    void *next = *(void **)((char *)node + 4);
    void *result = *(void **)((char *)node + 8);
    void *removed = node;
    if (prev != 0)
    {
        *(void **)((char *)prev + 4) = next;
    }
    if (next != 0)
    {
        *(void **)next = prev;
    }
    if (tail == node)
    {
        tail = *(void **)node;
    }
    if (head == node)
    {
        head = *(void **)((char *)node + 4);
    }
    s_nodePool.FreeNode(&removed);
    count = count - 1;
    return result;
}

// From src/Core/0x00A380E0_PooledList_PopFront.cpp
// FUNCTION: 0x00A380E0
void *PooledList::PopFront()
{
    void *node = head;
    if (node == 0)
    {
        return 0;
    }
    void *value = ((void **)node)[2];
    void *freed = node;
    void *next = ((void **)node)[1];
    head = next;
    if (next == 0)
    {
        tail = 0;
    }
    else
    {
        ((void **)next)[0] = 0;
    }
    s_nodePool.FreeNode(&freed);
    count = count - 1;
    return value;
}

// From src/Core/0x00A38430_PooledList_PushFront.cpp
// FUNCTION: 0x00A38430
void PooledList::PushFront(void *value)
{
    int *node = (int *)s_nodePool.AllocateNode();
    node[1] = (int)head;
    node[0] = 0;
    if (head != 0)
    {
        *(int *)head = (int)node;
    }
    head = (PooledList *)node;
    node[2] = (int)value;
    if (tail == 0)
    {
        tail = (PooledList *)node;
    }
    _ReadWriteBarrier();
    count++;
}

// From src/Core/0x00A38470_PooledList_PushBack.cpp
// FUNCTION: 0x00A38470
void PooledList::PushBack(void *value)
{
    char *n = (char *)s_nodePool.AllocateNode();
    *(void **)n = unk4;
    *(void **)(n + 4) = 0;
    if (unk4 != 0)
    {
        *(void **)((char *)unk4 + 4) = n;
    }
    unk4 = n;
    *(void **)(n + 8) = value;
    if (unk0 == 0)
    {
        unk0 = n;
    }
    (*(volatile int *)&unk8)++;
}

// From src/Core/0x00A384B0_PooledList_InsertAfter.cpp
// FUNCTION: 0x00A384B0
void *PooledList::InsertAfter(void *value, void *afterNode)
{
    if (afterNode == 0)
    {
        return 0;
    }
    void **node = (void **)s_nodePool.AllocateNode();
    node[1] = ((void **)afterNode)[1];
    if (((void **)afterNode)[1] != 0)
    {
        ((void **)((void **)afterNode)[1])[0] = node;
    }
    ((void **)afterNode)[1] = node;
    node[0] = afterNode;
    node[2] = value;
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

// From src/Core/0x00A38500_PooledList_InsertBefore.cpp
// FUNCTION: 0x00A38500
void *PooledList::InsertBefore(void *value, void *beforeNode)
{
    if (beforeNode == 0)
    {
        return 0;
    }
    void **node = (void **)PooledList::s_nodePool.AllocateNode();
    node[1] = beforeNode;
    node[0] = ((void **)beforeNode)[0];
    if (((void **)beforeNode)[0] != 0)
    {
        ((void **)((void **)beforeNode)[0])[1] = node;
    }
    ((void **)beforeNode)[0] = node;
    node[2] = value;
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
