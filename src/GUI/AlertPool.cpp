#include <AlertPool.h>
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)
#include "Multithreading/ScopedLock.h" // verified class header (tools/adopt.py)

// Called out of line in the exe, as for SubActionPool.
template <> void std::vector<void *>::push_back(void *const &value);
template <> void std::vector<Alert *>::resize(size_type n);
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;

// the element's slot at a byte offset, or the static default (inline in the
// exe's pool growth)
static __forceinline void SlotAtOffset(ECBase::ECDynArray<Alert *> &a, unsigned int idx,
                                       const volatile unsigned int &off, Alert **&result)
{
    if (idx < a.size())
    {
        result = a.RawFirst();
        _ReadWriteBarrier();
        result = (Alert **)((char *)result + off);
    }
    else
    {
        result = &ECBase::ECDynArray<Alert *>::s_default;
    }
}

struct Core
{
    template <class T> int VectorIndexOf(T *value);
};

// From src/GUI/0x00628650_AlertPool_Release.cpp
// FUNCTION: 0x00628650
void AlertPool::Release(void **alert)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)((Core *)&freeList)->VectorIndexOf((unsigned int *)alert);
    if (idx == 0xffffffff)
        return;
    if (idx >= count)
        return;
    ((Alert *)*alert)->~Alert();
    count = count - 1;
    *freeList.GetOrDefault(idx) = *freeList.GetOrDefault(count);
    *freeList.GetOrDefault(count) = (Alert *)*alert;
    *alert = 0;
}

// From src/GUI/0x00628770_AlertPool_ReleaseAll.cpp
// FUNCTION: 0x00628770
void AlertPool::ReleaseAll()
{
    unsigned int i = 0;
    if (count > 0)
    {
        do
        {
            void **ref;
            if (i < freeList.Count())
            {
                ref = (void **)(freeList.RawFirst() + i);
            }
            else
            {
                ref = (void **)&ECBase::ECDynArray<Alert *>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < count);
    }
    count = 0;
}

// From src/GUI/0x006289E0_AlertPool_AlertPool.cpp
// FUNCTION: 0x006289E0
AlertPool::~AlertPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (((std::vector<unsigned int> *)this)->size() > 0)
    {
        do
        {
            ::operator delete(items[i]);
            ++i;
        } while (i < ((std::vector<unsigned int> *)this)->size());
    }
}

// From src/GUI/0x00628B10_AlertPool_Grow.cpp
// FUNCTION: 0x00628B10
bool AlertPool::Grow(unsigned int n)
{
    unsigned int cnt = n;
    if (cnt <= 1)
    {
        cnt = 1;
    }
    void *p = ::operator new(cnt * 0x180);
    if (p == 0)
    {
        return false;
    }
    n = (unsigned int)p;
    ((std::vector<unsigned int> *)&items)->push_back(n);
    unsigned int idx = freeList.size();
    freeList.resize(idx + cnt);
    if (cnt > 0)
    {
        n = idx * 4;
        do
        {
            Alert **slot;
            SlotAtOffset(freeList, idx, n, slot);
            _ReadWriteBarrier();
            n = n + 4;
            *slot = (Alert *)p;
            idx = idx + 1;
            p = (char *)p + 0x180;
            cnt = cnt - 1;
        } while (cnt != 0);
    }
    return true;
}

// From src/GUI/0x00628BC0_AlertPool_Acquire.cpp
// FUNCTION: 0x00628BC0
Alert *AlertPool::Acquire()
{
    Alert *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int cap = freeList.size();
        unsigned int idx = count;
        if (idx < cap)
        {
            count = idx + 1;
            result = *freeList.GetOrDefault(idx);
        }
        else
        {
            if (cap <= 1)
            {
                cap = 1;
            }
            if (Grow(cap))
            {
                idx = count;
                count = idx + 1;
                result = *(Alert **)freeList.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/GUI/0x00629430_AlertPool_AlertPool.cpp
// FUNCTION: 0x00629430
AlertPool::AlertPool(unsigned int initialCount) : items(0), freeList(0), count(0), mutex(false, 0)
{
    if (initialCount > 0)
    {
        Grow(initialCount);
    }
}

// From src/GUI/0x006294C0_AlertPool_NewAlert.cpp
// FUNCTION: 0x006294C0
Alert *AlertPool::NewAlert()
{
    Alert *p = Acquire();
    if (p)
    {
        new (p) Alert();
    }
    return p;
}
