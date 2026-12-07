#pragma once
// Physics::VariableSetPool<T>: the pool PhysicsScene's pending actor/cloth
// changes are taken from (the library's names are per instantiation:
// <PhysicsNxActorVariableSet<NxMat34>>, <...<NxQuat>>, <...<NxVec3>>,
// <PhysicsNxActorVariableSet_Unknown16>, <PhysicsNxClothVariableSet<float>>;
// the statics PhysicsScene::s_nx*VariableSetPool and ReleaseVariableSet's local
// s_nxUnknown16VariableSetPool). 0x44 bytes: the statics are 0x48 apart and
// s_nxQuatVariableSetPool 0x00C39A08 is 0x44 bytes before the next static.
// - constructor (<NxMat34> 0x0082BE50, <NxQuat> 0x0082BF30, <NxVec3>
// 0x0082BFE0, <Unknown16> 0x0082C090, <cloth>
//   0x0082C120): both arrays with the count constructor (0), the count 0, the
//   mutex (false, 0), then Grow(capacity) when the capacity is not 0;
// - Grow (<NxMat34> 0x00827C50 ...): one block of max(count, 1) sets from
// operator new, its address appended to
//   +0x00, the array at +0x10 resized and filled with the new sets' addresses
//   (out-of-range slots read
//   ECDynArray<PhysicsNxActorVariableSet<NxMat34>*>::s_default 0x00C39A5C);
// - Allocate (<NxMat34> 0x00827D10) under the mutex: the set at index count,
// count + 1, growing when all are in use;
// - Release (<NxMat34> 0x00823460) under the mutex: IndexOf in +0x10; a set
// below count is destroyed, swapped with
//   the last one in use, count - 1;
// - ReleaseAll (<NxMat34> 0x00823B90): Release on each of the first count
// slots, then count = 0;
// - destructor (<NxMat34> 0x008240A0): ReleaseAll, then operator delete on each
// block of +0x00 (out-of-range slots
//   read ECDynArray<void*>::s_default).
#include "ECBase/ECDynArray.h"
#include "Multithreading/Mutex.h"
#include "Multithreading/ScopedLock.h"
#include "ECBase/ECDynArrayOps.h"
#include <new>
#include <stddef.h>

namespace Physics
{
template <class T> class VariableSetPool
{
  public:
    explicit VariableSetPool(unsigned int capacity); // 0x0082BE50, 0x0082BF30, 0x0082BFE0, 0x0082C090,
                                                     // 0x0082C120
    ~VariableSetPool();                              // 0x008240A0, 0x00824150, 0x00824200, 0x008242B0,
                                                     // 0x00824360
    bool Grow(unsigned int count);                   // 0x00827C50, 0x00827E00, 0x00827FB0,
                                                     // 0x00828150, 0x00828200
    T *Allocate();                                   // 0x00827D10, 0x00827EC0, 0x00828060, 0x008282B0
    // <NxMat34> 0x0082BEE0, <NxVec3> 0x0082C070,
    // <PhysicsNxClothVariableSet<float>> 0x0082C1B0 (library names): Allocate,
    // then T's constructor in what it returned; PhysicsScene's
    // SetActorGlobal*/MoveActorGlobalPose/SetClothParameter call it on the static
    // pools
    T *Acquire();           // 0x0082BEE0, 0x0082C070, 0x0082C1B0
    void Release(T **item); // 0x00823460, 0x00823580, 0x008236A0, 0x008237C0, 0x008238E0
    void ReleaseAll();      // 0x00823B90, 0x00823BE0, 0x00823C30, 0x00823C80, 0x00823CD0

    ECBase::ECDynArray<void *> blocks; // +0x00: the blocks Grow allocated
    ECBase::ECDynArray<T *> items;     // +0x10: every set; the first `count` are in use
    unsigned int count;                // +0x20
    Multithreading::Mutex mutex;       // +0x24
};

template <class T> void VariableSetPool<T>::Release(T **item)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int index = items.IndexOf(*item);
    if (index == 0xffffffff)
        return;
    if (index >= count)
        return;
    (*item)->~T();
    --count;
    items[index] = items[count];
    items[count] = *item;
    *item = 0;
}

template <class T> void VariableSetPool<T>::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            T **item = i < items.InlineSize() ? items.RawFirst() + i : &ECBase::ECDynArray<T *>::s_default;
            Release(item);
            ++i;
        } while (i < count);
    }
    count = 0;
}

template <class T> VariableSetPool<T>::~VariableSetPool()
{
    ReleaseAll();
    for (unsigned int i = 0; i < blocks.size(); ++i)
    {
        ::operator delete(blocks[i]);
    }
}

template <class T> bool VariableSetPool<T>::Grow(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1)
    {
        n = 1;
    }
    T *p = static_cast<T *>(::operator new(n * sizeof(T)));
    if (p == 0)
    {
        return false;
    }
    blocks.push_back(p);
    unsigned int used = items.InlineSize();
    items.resize(used + n);
    for (unsigned int i = 0; i < n; ++i)
    {
        items[used + i] = &p[i];
    }
    return true;
}

template <class T> T *VariableSetPool<T>::Allocate()
{
    T *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int size = items.InlineSize();
        unsigned int idx = count;
        if (idx < size)
        {
            count = idx + 1;
            result = items[idx];
        }
        else
        {
            if (size <= 1)
            {
                size = 1;
            }
            if (Grow(size))
            {
                idx = count;
                count = idx + 1;
                result = *static_cast<T **>(items.At(idx));
            }
        }
        lock.Unlock();
    }
    return result;
}

template <class T> T *VariableSetPool<T>::Acquire()
{
    T *p = Allocate();
    if (p != 0)
    {
        new (p) T();
    }
    return p;
}

template <class T>
VariableSetPool<T>::VariableSetPool(unsigned int capacity) : blocks(0), items(0), count(0), mutex(false, 0)
{
    if (capacity > 0)
    {
        Grow(capacity);
    }
}
} // namespace Physics
