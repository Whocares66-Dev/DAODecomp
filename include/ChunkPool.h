#pragma once
#include <Multithreading/Mutex.h>
#include <Multithreading/ScopedLock.h>
#include <ECBase/ECDynArray.h>
#include <new>

namespace Core
{
template <class T> class ListQueue;
}

struct ChunkRecord8
{
    unsigned int a;
    unsigned int b;
};

template <class T> class ChunkPool
{
  public:
    ChunkPool(unsigned int count);
    ~ChunkPool();
    bool Grow(unsigned int count);
    __declspec(noalias) void Release(T **value);
    void ReleaseQueue(Core::ListQueue<T *> *queue);
    void ReleaseAll();
    T *Acquire();
    T *AcquireAndInit();

    ECBase::ECDynArray<void *> chunks; // +0x00
    ECBase::ECDynArray<T *> records;   // +0x10
    unsigned int usedCount;            // +0x20
    Multithreading::Mutex mutex;       // +0x24, sizeof = 0x44
};

template <class T> ChunkPool<T>::ChunkPool(unsigned int count) : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0)
    {
        Grow(count);
    }
}

template <class T> ChunkPool<T>::~ChunkPool()
{
    ReleaseAll();
    for (unsigned int i = 0; i < chunks.size(); ++i)
    {
        ::operator delete(chunks[i]);
    }
}

template <class T> bool ChunkPool<T>::Grow(unsigned int count)
{
    unsigned int n = count;
    if (n <= 1)
    {
        n = 1;
    }
    T *block = static_cast<T *>(::operator new(n * sizeof(T)));
    if (block == 0)
    {
        return false;
    }
    chunks.push_back(block);
    unsigned int used = records.size();
    // the array's own Resize, out of line (0x0063D330, one body for every pointer element type)
    records.Resize(used + n);
    for (unsigned int i = 0; i < n; ++i)
    {
        records[used + i] = block + i;
    }
    return true;
}

template <class T> T *ChunkPool<T>::Acquire()
{
    T *result = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    if (lock.Lock(-1))
    {
        unsigned int count = records.size();
        unsigned int idx = usedCount;
        if (idx < count)
        {
            usedCount = idx + 1;
            result = records[idx];
        }
        else
        {
            if (count <= 1)
            {
                count = 1;
            }
            if (Grow(count))
            {
                idx = usedCount;
                usedCount = idx + 1;
                result = *records.At(idx);
            }
        }
        lock.Unlock();
    }
    return result;
}

template <class T> T *ChunkPool<T>::AcquireAndInit()
{
    T *result = Acquire();
    if (result)
    {
        new (result) T();
    }
    return result;
}

template <class T> void ChunkPool<T>::Release(T **value)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    unsigned int idx = records.IndexOf(*value);
    if (idx == 0xffffffff)
    {
        return;
    }
    if (idx >= usedCount)
    {
        return;
    }
    (*value)->~T();
    usedCount = usedCount - 1;
    records[idx] = records[usedCount];
    records[usedCount] = *value;
    *value = 0;
}

template <class T> void ChunkPool<T>::ReleaseQueue(Core::ListQueue<T *> *queue)
{
    while (queue->size() != 0)
    {
        T *item = queue->PopFront();
        Release(&item);
    }
}

template <class T> void ChunkPool<T>::ReleaseAll()
{
    for (unsigned int i = 0; i < usedCount; ++i)
    {
        Release(&records[i]);
    }
    usedCount = 0;
}
