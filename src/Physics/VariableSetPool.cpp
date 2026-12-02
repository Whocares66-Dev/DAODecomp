#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../foundation/include/NxMat34.h")
#include <NxPhysics.h>

#include "Multithreading/ScopedLock.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Physics/VariableSetPool.h"

namespace Physics
{
class PhysicsNxActorVariableSet_Unknown16;
}

// The executable calls these container operations out of line.
template <> ECBase::ECDynArray<void *>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34> *>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat> *>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3> *>::ECDynArray(unsigned int count);
template <> ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float> *>::ECDynArray(unsigned int count);
template <> void std::vector<Physics::PhysicsNxActorVariableSet_Unknown16 *>::resize(size_type);
template <> void std::vector<void *>::push_back(void *const &value);
template <> void std::vector<Physics::PhysicsNxActorVariableSet<NxMat34> *>::resize(size_type);
template <> void std::vector<Physics::PhysicsNxActorVariableSet<NxQuat> *>::resize(size_type);
template <> void std::vector<Physics::PhysicsNxActorVariableSet<NxVec3> *>::resize(size_type);
template <> void std::vector<Physics::PhysicsNxClothVariableSet<float> *>::resize(size_type);
template <> std::vector<void *>::size_type std::vector<void *>::size() const;
template <> __declspec(nothrow) void std::vector<void *>::_Tidy();
template <> __declspec(nothrow) void std::vector<Physics::PhysicsNxActorVariableSet<NxMat34> *>::_Tidy();
template <> __declspec(nothrow) void std::vector<Physics::PhysicsNxActorVariableSet<NxQuat> *>::_Tidy();
template <> __declspec(nothrow) void std::vector<Physics::PhysicsNxActorVariableSet<NxVec3> *>::_Tidy();
template <> __declspec(nothrow) void std::vector<Physics::PhysicsNxActorVariableSet_Unknown16 *>::_Tidy();
template <> __declspec(nothrow) void std::vector<Physics::PhysicsNxClothVariableSet<float> *>::_Tidy();

// Inline the empty engine destructors so the pool calls the vector cleanup
// directly.
template <> __forceinline ECBase::ECDynArray<void *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxMat34> *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxQuat> *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet<NxVec3> *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<Physics::PhysicsNxActorVariableSet_Unknown16 *>::~ECDynArray()
{
}
template <> __forceinline ECBase::ECDynArray<Physics::PhysicsNxClothVariableSet<float> *>::~ECDynArray()
{
}

namespace Physics
{

template <>
void VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::Release(PhysicsNxActorVariableSet_Unknown16 **item);
template <> void VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::ReleaseAll();
template <> void VariableSetPool<PhysicsNxClothVariableSet<float> >::ReleaseAll();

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
    unsigned int i = 0;
    if (blocks.size() > 0)
    {
        do
        {
            ::operator delete(blocks[i]);
            ++i;
        } while (i < blocks.size());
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

// FUNCTION: 0x00823460 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxMat34>>::Release
template void VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Release(PhysicsNxActorVariableSet<NxMat34> **item);

// FUNCTION: 0x00823580 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxQuat>>::Release
template void VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::Release(PhysicsNxActorVariableSet<NxQuat> **item);

// FUNCTION: 0x008236A0 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxVec3>>::Release
template void VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::Release(PhysicsNxActorVariableSet<NxVec3> **item);

// FUNCTION: 0x008237C0
template <>
void VariableSetPool<Physics::PhysicsNxActorVariableSet_Unknown16>::Release(PhysicsNxActorVariableSet_Unknown16 **item)
{
    unsigned int idx;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    idx = items.IndexOf(*item);
    if (idx == 0xffffffff)
        return;
    if (idx >= count)
        return;
    // The pooled actor set shares the IPhysicsVariableSet virtual destructor
    // slot.
    reinterpret_cast<IPhysicsVariableSet *>(*item)->~IPhysicsVariableSet();
    count = count - 1;
    items[idx] = items[count];
    items[count] = *item;
    *item = 0;
}

// FUNCTION: 0x008238E0 Physics::VariableSetPool<PhysicsNxClothVariableSet<float>>::Release
template void VariableSetPool<PhysicsNxClothVariableSet<float> >::Release(PhysicsNxClothVariableSet<float> **item);

// FUNCTION: 0x00823B90 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxMat34>>::ReleaseAll
template void VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::ReleaseAll();

// FUNCTION: 0x00823BE0 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxQuat>>::ReleaseAll
template void VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::ReleaseAll();

// FUNCTION: 0x00823C30
template <> void VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            Release(i < items.InlineSize() ? items.RawFirst() + i
                                           : &ECBase::ECDynArray<PhysicsNxActorVariableSet<NxVec3> *>::s_default);
            ++i;
        } while (i < count);
    }
    count = 0;
}

// FUNCTION: 0x00823C80 Physics::VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::ReleaseAll
template void VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::ReleaseAll();

// FUNCTION: 0x00823CD0
template <> void VariableSetPool<PhysicsNxClothVariableSet<float> >::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            Release(i < items.InlineSize() ? items.RawFirst() + i
                                           : &ECBase::ECDynArray<PhysicsNxClothVariableSet<float> *>::s_default);
            ++i;
        } while (i < count);
    }
    count = 0;
}

// FUNCTION: 0x008240A0 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxMat34>>::~VariableSetPool
template VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::~VariableSetPool();

// FUNCTION: 0x00824150 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxQuat>>::~VariableSetPool
template VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::~VariableSetPool();

// FUNCTION: 0x00824200 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxVec3>>::~VariableSetPool
template VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::~VariableSetPool();

// FUNCTION: 0x008242B0 Physics::VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::~VariableSetPool
template VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::~VariableSetPool();

// FUNCTION: 0x00824360 Physics::VariableSetPool<PhysicsNxClothVariableSet<float>>::~VariableSetPool
template VariableSetPool<PhysicsNxClothVariableSet<float> >::~VariableSetPool();

// FUNCTION: 0x00827C50 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxMat34>>::Grow
template bool VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Grow(unsigned int count);

// FUNCTION: 0x00827D10 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxMat34>>::Allocate
template PhysicsNxActorVariableSet<NxMat34> *VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Allocate();

// FUNCTION: 0x00827E00 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxQuat>>::Grow
template bool VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::Grow(unsigned int count);

// FUNCTION: 0x00827EC0 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxQuat>>::Allocate
template PhysicsNxActorVariableSet<NxQuat> *VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::Allocate();

// FUNCTION: 0x00827FB0 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxVec3>>::Grow
template bool VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::Grow(unsigned int count);

// FUNCTION: 0x00828060 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxVec3>>::Allocate
template PhysicsNxActorVariableSet<NxVec3> *VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::Allocate();

// FUNCTION: 0x00828150
template <> bool VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::Grow(unsigned int count)
{
    if (count <= 1)
    {
        count = 1;
    }
    PhysicsNxActorVariableSet_Unknown16 *p = (PhysicsNxActorVariableSet_Unknown16 *)::operator new(count << 4);
    if (p == 0)
    {
        return false;
    }
    blocks.push_back(p);
    unsigned int used = items.InlineSize();
    items.resize(used + count);
    for (unsigned int i = 0; i < count; i++, p = (PhysicsNxActorVariableSet_Unknown16 *)((char *)p + 0x10))
    {
        items[used + i] = p;
    }
    return true;
}

// FUNCTION: 0x00828200 Physics::VariableSetPool<PhysicsNxClothVariableSet<float>>::Grow
template bool VariableSetPool<PhysicsNxClothVariableSet<float> >::Grow(unsigned int count);

// FUNCTION: 0x008282B0 Physics::VariableSetPool<PhysicsNxClothVariableSet<float>>::Allocate
template PhysicsNxClothVariableSet<float> *VariableSetPool<PhysicsNxClothVariableSet<float> >::Allocate();

// FUNCTION: 0x0082BE50 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxMat34>>::VariableSetPool
template VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::VariableSetPool(unsigned int capacity);

// FUNCTION: 0x0082BEE0 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxMat34>>::Acquire
template PhysicsNxActorVariableSet<NxMat34> *VariableSetPool<PhysicsNxActorVariableSet<NxMat34> >::Acquire();

// FUNCTION: 0x0082BF30 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxQuat>>::VariableSetPool
template VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::VariableSetPool(unsigned int capacity);

// FUNCTION: 0x0082BFC0 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxQuat>>::Acquire
template PhysicsNxActorVariableSet<NxQuat> *VariableSetPool<PhysicsNxActorVariableSet<NxQuat> >::Acquire();

// FUNCTION: 0x0082BFE0 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxVec3>>::VariableSetPool
template VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::VariableSetPool(unsigned int capacity);

// From src/Physics/TemplateInstantiations.cpp (0x0082C070 lies between its neighbours here)
// FUNCTION: 0x0082C070 Physics::VariableSetPool<PhysicsNxActorVariableSet<NxVec3>>::Acquire
template PhysicsNxActorVariableSet<NxVec3> *VariableSetPool<PhysicsNxActorVariableSet<NxVec3> >::Acquire();

// FUNCTION: 0x0082C090
template <>
VariableSetPool<PhysicsNxActorVariableSet_Unknown16>::VariableSetPool(unsigned int capacity)
    : blocks(0), items(0), count(0), mutex(false, 0)
{
    if (capacity > 0)
    {
        Grow(capacity);
    }
}

// FUNCTION: 0x0082C120 Physics::VariableSetPool<PhysicsNxClothVariableSet<float>>::VariableSetPool
template VariableSetPool<PhysicsNxClothVariableSet<float> >::VariableSetPool(unsigned int capacity);

// FUNCTION: 0x0082C1B0 Physics::VariableSetPool<PhysicsNxClothVariableSet<float>>::Acquire
template PhysicsNxClothVariableSet<float> *VariableSetPool<PhysicsNxClothVariableSet<float> >::Acquire();
} // namespace Physics
