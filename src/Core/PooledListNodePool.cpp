#include "../../include/PooledListNodePool.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

struct PooledListNode {
    void* unk0;
    void* unk4;
    void* owner;

};

namespace GUI {
class StatsFloaty;
}

namespace GUI {
class StatsFloaty {
public:
    StatsFloaty();
};
}

namespace GUI {
template <class T>
class FloatyPool {
public:
    char pad0[0x14];
    ECBase::ECDynArray<StatsFloaty*> items;
    unsigned int count;
    void FreeNode(void* floatyRef);
    void FreeNodeAll();
};
}

void operator_delete(void* p);

extern int DAT_00C4BF28;

extern "C" void _invalid_parameter_noinfo();

void* operator_new(unsigned int size);

// From src/Core/0x00A37EE0_PooledListNodePool_FreeNode.cpp
// FUNCTION: 0x00A37EE0
void PooledListNodePool::FreeNode(void** node)
{
    Multithreading::ScopedLock sl(&lock, false);
    sl.Lock(-1);
    unsigned int idx = freeList.VectorIndexOf(node);
    if (idx == 0xffffffff)
        return;
    if (idx >= unk20)
        return;
    PooledListNode* n = (PooledListNode*)*node;
    n->owner = 0;
    --unk20;
    freeList.Peek(idx) = freeList.Peek(unk20);
    freeList.Peek(unk20) = *node;
    *node = 0;
}

// FUNCTION: 0x00A38000
void PooledListNodePool::FreeAll()
{
    unsigned int i = 0;
    if (unk20 > 0) {
        do {
            void** ref;
            if (i < freeList.size()) {
                ref = freeList.first + i;
            } else {
                ref = (void**)&DAT_00C4BF28;
            }
            FreeNode(ref);
            ++i;
        } while (i < unk20);
    }
    unk20 = 0;
}
// From src/Core/0x00A38130_PooledListNodePool_PooledListNodePool.cpp
// FUNCTION: 0x00A38130
PooledListNodePool::~PooledListNodePool()
{
    FreeAll();
    unsigned int i = 0;
    if (nodes.size() > 0) {
        do {
            operator_delete((void*)nodes.At(i));
            ++i;
        } while (i < nodes.size());
    }
}

// From src/Core/0x00A381E0_PooledListNodePool_Grow.cpp
// FUNCTION: 0x00A381E0
bool PooledListNodePool::Grow(unsigned int nodeCount)
{
    unsigned int count = nodeCount;
    if (count <= 1) {
        count = 1;
    }
    PooledListNode* block = (PooledListNode*)operator_new(count * sizeof(PooledListNode));
    if (block == 0) {
        return false;
    }
    nodes.push_back((void*)block);
    std::vector<int>* fl = (std::vector<int>*)&freeList;
    int used = fl->size();
    fl->resize(used + count);
    for (unsigned int i = 0; i < count; ++i) {
        *fl->GetAt(used + i) = (int)(block + i);
    }
    return true;
}

// From src/Core/0x00A38290_PooledListNodePool_AllocateSlot.cpp
// FUNCTION: 0x00A38290
void * PooledListNodePool::AllocateSlot()
{
    void* result = 0;
    Multithreading::ScopedLock sl(&lock, false);
    if (sl.Lock(-1)) {
        unsigned int count = freeList.size();
        unsigned int idx = unk20;
        if (idx < count) {
            unk20 = idx + 1;
            result = freeList.Peek(idx);
        } else {
            if (count <= 1) {
                count = 1;
            }
            if (Grow(count)) {
                idx = unk20;
                unk20 = idx + 1;
                result = *freeList.at(idx);
            }
        }
        sl.Unlock();
    }
    return result;
}

// From src/Core/0x00A38380_PooledListNodePool_PooledListNodePool.cpp
// FUNCTION: 0x00A38380
PooledListNodePool::PooledListNodePool(unsigned int initialNodes)
    : nodes(0), freeList(0), unk20(0), lock(false, 0)
{
    if (initialNodes > 0) {
        Grow(initialNodes);
    }
}

// From src/Core/0x00A38410_PooledListNodePool_AllocateNode.cpp
// FUNCTION: 0x00A38410
void * PooledListNodePool::AllocateNode()
{
    int *p = (int *)AllocateSlot();
    if (p != 0) {
        p[2] = 0;
        p[1] = 0;
        p[0] = 0;
    }
    return p;
}


