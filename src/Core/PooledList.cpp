// The original translation unit of the object 0x00A37E40..0x00A38550 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "PooledList.h"
#include "GUI/FloatyPool.h"
#include "PooledListNodePool.h"
#include "ECBase/ECDynArrayOps.h"

// Called out of line in the exe (dev/compiler_tips.md, "Template members called out of line").
template __declspec(noinline) std::vector<void *>::size_type std::vector<void *>::size() const;

extern "C" void __cdecl _invalid_parameter_noinfo();

// From src/Core/0x00A37E40_PooledList_GetNodeValue.cpp
// FUNCTION: 0x00A37E40
void *PooledList::GetNodeValue(void *node)
{
    if (node == 0)
    {
        return 0;
    }
    return ((Node *)node)->value;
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
    void *next = ((Node *)node)->next;
    if (next == 0)
    {
        *iterator = next;
        return 0;
    }
    *iterator = next;
    return ((Node *)next)->value;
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

// FUNCTION: 0x00A37EB0 ECBase::ECDynArray<PooledListNode *>::At
template void *ECBase::ECDynArray<PooledListNode *>::At(unsigned int);

// From src/Core/0x00A37EE0_PooledListNodePool_FreeNode.cpp
// FUNCTION: 0x00A37EE0
void PooledListNodePool::FreeNode(void **node)
{
    Multithreading::ScopedLock sl(&lock, false);
    sl.Lock(-1);
    unsigned int idx = freeList.IndexOf(*reinterpret_cast<PooledListNode **>(node));
    if (idx == 0xffffffff)
        return;
    if (idx >= unk20)
        return;
    PooledListNode *n = (PooledListNode *)*node;
    n->owner = 0;
    --unk20;
    freeList[idx] = freeList[unk20];
    freeList[unk20] = static_cast<PooledListNode *>(*node);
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
            FreeNode(reinterpret_cast<void **>(&freeList[i]));
            ++i;
        } while (i < unk20);
    }
    unk20 = 0;
}

// From src/Core/0x00A38050_PooledList_Clear.cpp
// FUNCTION: 0x00A38050
void PooledList::Clear()
{
    void *p = head;
    while (p != 0)
    {
        void *node = p;
        p = ((Node *)node)->next;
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
    void *next = ((Node *)node)->next;
    void *result = ((Node *)node)->value;
    void *removed = node;
    if (prev != 0)
    {
        ((Node *)prev)->next = (Node *)next;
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
        head = ((Node *)node)->next;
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

// From src/Core/0x00A38130_PooledListNodePool_PooledListNodePool.cpp
// FUNCTION: 0x00A38130
PooledListNodePool::~PooledListNodePool()
{
    FreeAll();
    unsigned int i = 0;
    if (nodes.size() > 0)
    {
        do
        {
            ::operator delete(nodes[i]);
            ++i;
        } while (i < nodes.size());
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
    nodes.push_back(static_cast<void *>(block));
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
void *PooledListNodePool::AllocateSlot()
{
    void *result = 0;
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
                result = *static_cast<PooledListNode **>(freeList.At(idx));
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
void *PooledListNodePool::AllocateNode()
{
    int *p = (int *)AllocateSlot();
    if (p != 0)
    {
        p[2] = 0;
        p[1] = 0;
        p[0] = 0;
    }
    return p;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

template __declspec(noinline) void std::vector<PooledListNode *>::resize(size_type);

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
        ((Node *)unk4)->next = (Node *)n;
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

PooledListNodePool PooledList::s_nodePool(32);
