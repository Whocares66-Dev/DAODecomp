namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
};
}

namespace ECPrivate {
class Pool {
public:
    Pool();
    virtual ~Pool();
    virtual bool FormatArena();
    virtual void Reset();
    virtual void WalkBlocks();
    virtual void* Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void* Reallocate(void* ptr, unsigned int newSize);
    virtual void Free(void* ptr);
    virtual void* TakeFreeBlock(int size);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual void AddFreeBlock(void* block);
    virtual void RemoveFreeBlock(void* block);
    virtual unsigned int GetLargestFreeBlock();
    virtual float GetFragmentation();
    virtual unsigned int GetUsedBytes();
    virtual unsigned int GetFreeBytes();
    virtual bool ContainsAddress(void* ptr);
    virtual void vf40();
    virtual void AccumulateUsedByTag(unsigned int* totals);
    virtual bool SetSubPoolGranule(unsigned int size);
    virtual int CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void* name);
    virtual void DestroySubPool(unsigned int id);
    char pad0[0xD8 - 4];
    void* arena;
    char pad1[0x100 - 0xDC];
    int mutexPad[8];
};
}

namespace ECPrivate {
class BlockPool : public Pool {
public:
    BlockPool();
    virtual bool FormatArena();
    virtual void* Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void* Reallocate(void* ptr, unsigned int newSize);
    virtual void Free(void* ptr);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual bool SetSubPoolGranule(unsigned int size);
    virtual int CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void* name);
    virtual void DestroySubPool(unsigned int id);
    int subPoolCount;
    Pool* subPools;
};
}

// FUNCTION: 0x004BB7E0
void ECPrivate::BlockPool::DestroySubPool(unsigned int id)
{
    Multithreading::ScopedLock lock(&mutexPad, false);
    lock.Lock(-1);
    unsigned int idx = id >> 16;
    if ((int)idx < subPoolCount) {
        if (subPools[idx].GetUsedBytes() > 0) {
            subPools[idx].DebugReport(2, 0, 0x7fffffff, 0x7fffffff);
        }
        void* arena = subPools[idx].arena;
        Pool::Free(arena);
        subPools[idx].Reset();
    }
}
