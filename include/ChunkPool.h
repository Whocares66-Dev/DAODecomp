#pragma once
#include <Multithreading/Mutex.h>
#include <Multithreading/ScopedLock.h>
#include <ECBase/ECDynArray.h>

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
    void ReleaseAll();
    T *Acquire();
    T *AcquireAndInit();

    ECBase::ECDynArray<void *> chunks; // +0x00
    ECBase::ECDynArray<T *> records;   // +0x10
    unsigned int usedCount;            // +0x20
    Multithreading::Mutex mutex;       // +0x24, sizeof = 0x44
};
