// The original translation unit of the object 0x00A37E40..0x00A38550 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "PooledList.h"
#include "GUI/FloatyPool.h"
#include "PooledListNodePool.h"
#include "ECBase/ECDynArrayOps.h"
#include "Gff4/FlatFile.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x00A37E40_PooledList_GetNodeValue.cpp
// FUNCTION: 0x00A37E40
void *PooledList::GetNodeValue(Node *node)
{
    if (node == 0)
    {
        return 0;
    }
    return node->value;
}

// From src/Core/0x00A37E60_PooledList_StepForward.cpp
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

// From src/Core/0x00A37E80_PooledList_StepBack.cpp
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
template PooledListNode **ECBase::ECDynArray<PooledListNode *>::At(unsigned int);

// From src/Core/0x00A37EE0_PooledListNodePool_FreeNode.cpp
// FUNCTION: 0x00A37EE0
void PooledListNodePool::FreeNode(PooledListNode **node)
{
    Multithreading::ScopedLock sl(&lock, false);
    sl.Lock(-1);
    unsigned int idx = freeList.IndexOf(*node);
    if (idx == 0xffffffff)
        return;
    if (idx >= unk20)
        return;
    PooledListNode *n = *node;
    n->value = 0;
    --unk20;
    freeList[idx] = freeList[unk20];
    freeList[unk20] = *node;
    *node = 0;
}

// FUNCTION: 0x00A38000
void PooledListNodePool::FreeAll()
{
    unsigned int i = 0;
    if (unk20 > 0)
    {
        do
        {
            FreeNode(&freeList[i]);
            ++i;
        } while (i < unk20);
    }
    unk20 = 0;
}

// From src/Core/0x00A38050_PooledList_Clear.cpp
// FUNCTION: 0x00A38050
void PooledList::Clear()
{
    Node *p = head;
    while (p != 0)
    {
        Node *node = p;
        p = node->next;
        s_nodePool.FreeNode(&node);
    }
}

// From src/Core/0x00A38080_PooledList_RemoveNode.cpp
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
    s_nodePool.FreeNode(&removed);
    count = count - 1;
    return result;
}

// From src/Core/0x00A380E0_PooledList_PopFront.cpp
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
    s_nodePool.FreeNode(&freed);
    count = count - 1;
    return value;
}

// From src/Core/0x00A38130_PooledListNodePool_PooledListNodePool.cpp
// FUNCTION: 0x00A38130
PooledListNodePool::~PooledListNodePool()
{
    FreeAll();
    for (unsigned int i = 0; i < nodes.size(); ++i)
    {
        ::operator delete(nodes[i]);
    }
}

// From src/Core/0x00A381E0_PooledListNodePool_Grow.cpp
// FUNCTION: 0x00A381E0
bool PooledListNodePool::Grow(unsigned int nodeCount)
{
    unsigned int count = nodeCount;
    if (count <= 1)
    {
        count = 1;
    }
    PooledListNode *block = (PooledListNode *)::operator new(count * sizeof(PooledListNode));
    if (block == 0)
    {
        return false;
    }
    nodes.push_back((block));
    unsigned int used = freeList.size();
    freeList.resize(used + count);
    for (unsigned int i = 0; i < count; ++i)
    {
        freeList[used + i] = block + i;
    }
    return true;
}

// From src/Core/0x00A38290_PooledListNodePool_AllocateSlot.cpp
// FUNCTION: 0x00A38290
PooledListNode *PooledListNodePool::AllocateSlot()
{
    PooledListNode *result = 0;
    Multithreading::ScopedLock sl(&lock, false);
    if (sl.Lock(-1))
    {
        unsigned int count = freeList.size();
        unsigned int idx = unk20;
        if (idx < count)
        {
            unk20 = idx + 1;
            result = freeList[idx];
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = unk20;
                unk20 = idx + 1;
                result = *freeList.At(idx);
            }
        }
        sl.Unlock();
    }
    return result;
}

// From src/Core/0x00A38380_PooledListNodePool_PooledListNodePool.cpp
// FUNCTION: 0x00A38380
PooledListNodePool::PooledListNodePool(unsigned int initialNodes) : nodes(0), freeList(0), unk20(0), lock(false, 0)
{
    if (initialNodes > 0)
    {
        Grow(initialNodes);
    }
}

// From src/Core/0x00A38410_PooledListNodePool_AllocateNode.cpp
// FUNCTION: 0x00A38410
PooledListNode *PooledListNodePool::AllocateNode()
{
    PooledListNode *p = AllocateSlot();
    if (p != 0)
    {
        p->value = 0;
        p->next = 0;
        p->prev = 0;
    }
    return p;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

template __declspec(noinline) void std::vector<PooledListNode *>::resize(size_type);

// From src/Core/0x00A38430_PooledList_PushFront.cpp
// FUNCTION: 0x00A38430
void PooledList::PushFront(void *value)
{
    Node *node = s_nodePool.AllocateNode();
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
    // HACK(0x00A38430): the count alias keeps the increment after the if (on the member it is hoisted above the branch)
    int &c = count;
    c++;
}

// From src/Core/0x00A38470_PooledList_PushBack.cpp
// FUNCTION: 0x00A38470
void PooledList::PushBack(void *value)
{
    Node *n = s_nodePool.AllocateNode();
    n->prev = unk4;
    n->next = 0;
    if (unk4 != 0)
    {
        unk4->next = n;
    }
    unk4 = n;
    n->value = value;
    if (unk0 == 0)
    {
        unk0 = n;
    }
    // HACK(0x00A38470): the count alias keeps the increment after the if (on the member it is hoisted above the branch)
    int &c = count;
    c++;
}

// From src/Core/0x00A384B0_PooledList_InsertAfter.cpp
// FUNCTION: 0x00A384B0
PooledList::Node *PooledList::InsertAfter(void *value, Node *afterNode)
{
    if (afterNode == 0)
    {
        return 0;
    }
    Node *node = s_nodePool.AllocateNode();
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

// From src/Core/0x00A38500_PooledList_InsertBefore.cpp
// FUNCTION: 0x00A38500
PooledList::Node *PooledList::InsertBefore(void *value, Node *beforeNode)
{
    if (beforeNode == 0)
    {
        return 0;
    }
    Node *node = PooledList::s_nodePool.AllocateNode();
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

PooledListNodePool PooledList::s_nodePool(32);
