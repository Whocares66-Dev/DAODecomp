#include "ECResMan/TaskPool.h"
#include "Multithreading/ScopedLock.h"

template <> ECBase::ECDynArray<void *>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
template <> inline ECBase::ECDynArray<void *>::~ECDynArray()
{
}
template <> inline ECBase::ECDynArray<unsigned int>::~ECDynArray()
{
}
template <> unsigned int &ECBase::ECDynArray<unsigned int>::operator[](unsigned int);

template <> void std::vector<void *>::_Tidy() throw();
template <> void std::vector<unsigned int>::_Tidy() throw();
template <> std::vector<void *>::size_type std::vector<void *>::size() const;
template <> void std::vector<void *>::push_back(void *const &);
template <> void std::vector<unsigned int>::resize(size_type);

static __forceinline unsigned int *InlineAt(ECBase::ECDynArray<unsigned int> &arr, unsigned int n)
{
    if (n < arr.InlineSize())
    {
        return &arr.CheckedAt(n);
    }
    return &ECBase::ECDynArray<unsigned int>::s_default;
}

namespace ECResMan
{
struct Slot
{
    ReadRequestTask *volatile p;
};

struct TaskGuard
{
    ReadRequestTask *q;
    TaskGuard(ReadRequestTask *x)
    {
        *(ReadRequestTask *volatile *)&q = x;
    }
    ~TaskGuard()
    {
        q = 0;
    }
};
} // namespace ECResMan

// From src/Resources/0x004E9CB0_ECResMan_TaskPool_Release.cpp
// FUNCTION: 0x004E9CB0
void ECResMan::TaskPool::Release(unsigned int *taskRef)
{
    Multithreading::ScopedLock lock(&mutex24, false);
    lock.Lock(-1);
    unsigned int idx = (unsigned int)taskSlots.IndexOf(*taskRef);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= activeTaskCount)
    {
        return;
    }
    ((ReadRequestTask *)*taskRef)->~ReadRequestTask();
    activeTaskCount = activeTaskCount - 1;
    *InlineAt(taskSlots, idx) = *InlineAt(taskSlots, activeTaskCount);
    *InlineAt(taskSlots, activeTaskCount) = *taskRef;
    *taskRef = 0;
}

// From src/Resources/0x004E9DD0_ECResMan_TaskPool_ReleaseAll.cpp
namespace ECResMan
{
// FUNCTION: 0x004E9DD0
void TaskPool::ReleaseAll()
{
    unsigned int i = 0;
    if (activeTaskCount > 0)
    {
        do
        {
            unsigned int *ref;
            if (i < taskSlots.InlineSize())
            {
                ref = taskSlots.RawFirst() + i;
            }
            else
            {
                ref = &ECBase::ECDynArray<unsigned int>::s_default;
            }
            Release(ref);
            ++i;
        } while (i < activeTaskCount);
    }
    activeTaskCount = 0;
}

} // namespace ECResMan

// From src/Resources/0x004E9FD0_ECResMan_TaskPool_TaskPool.cpp
// FUNCTION: 0x004E9FD0
ECResMan::TaskPool::~TaskPool()
{
    ReleaseAll();
    unsigned i = 0;
    if (allocationBlocks.size() > 0)
    {
        do
        {
            ::operator delete(allocationBlocks[i]);
            ++i;
        } while (i < allocationBlocks.size());
    }
}

// From src/Resources/0x004EA080_ECResMan_TaskPool_Grow.cpp
// FUNCTION: 0x004EA080
bool ECResMan::TaskPool::Grow(unsigned int count)
{
    unsigned int n = count;
    if (count <= 1)
    {
        n = 1;
    }
    unsigned char *block = (unsigned char *)::operator new(n * 0x48);
    if (block == 0)
    {
        return false;
    }
    reinterpret_cast<void *&>(count) = (void *)block;
    allocationBlocks.push_back(reinterpret_cast<void *&>(count));
    ECBase::ECDynArray<unsigned int> &list = taskSlots;
    unsigned int idx = list.InlineSize();
    list.resize(idx + n);
    if (n > 0)
    {
        count = idx * 4;
        do
        {
            unsigned int *slot;
            if (list.RawFirst() == 0 || idx >= list.InlineSize())
            {
                slot = &ECBase::ECDynArray<unsigned int>::s_default;
            }
            else
            {
                slot = list.RawFirst();
                _ReadWriteBarrier();
                (char *&)slot += count;
            }
            _ReadWriteBarrier();
            count += 4;
            *slot = (unsigned int)block;
            ++idx;
            block += 0x48;
            --n;
        } while (n != 0);
    }
    return true;
}

// From src/Resources/0x004EA130_ECResMan_TaskPool_Acquire.cpp
// FUNCTION: 0x004EA130
void *ECResMan::TaskPool::Acquire()
{
    void *result = 0;
    Multithreading::ScopedLock lock(&mutex24, false);
    if (lock.Lock(-1))
    {
        unsigned int count = taskSlots.InlineSize();
        unsigned int idx = activeTaskCount;
        if (idx < count)
        {
            activeTaskCount = idx + 1;
            result = (void *)*InlineAt(taskSlots, idx);
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = activeTaskCount;
                activeTaskCount = idx + 1;
                result = (void *)taskSlots[idx];
            }
        }
        lock.Unlock();
    }
    return result;
}

// From src/Resources/0x004EA220_ECResMan_TaskPool_TaskPool.cpp
// FUNCTION: 0x004EA220
ECResMan::TaskPool::TaskPool(unsigned int count)
    : allocationBlocks(0), taskSlots(0), activeTaskCount(0), mutex24(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

// From src/Resources/0x004EA2B0_ECResMan_TaskPool_NewReadRequestTask.cpp
namespace ECResMan
{
// FUNCTION: 0x004EA2B0
ReadRequestTask *TaskPool::NewReadRequestTask()
{
    ReadRequestTask *r = (ReadRequestTask *)Acquire();
    Slot s;
    s.p = r;
    if (r != 0)
    {
        TaskGuard g(r);
        r->ReadRequestTask::ReadRequestTask();
    }
    return r;
}

} // namespace ECResMan
