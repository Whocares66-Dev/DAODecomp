namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
};
}

namespace ECMemory {
unsigned int __cdecl GetCurrentPoolId();
}

namespace ECPrivate {
class Pool {
public:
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
    char pad0[0xD4];
    void* arena;
    char pad1[0x24];
    char mutex[0x20];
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

// FUNCTION: 0x004BB9A0
void* ECPrivate::BlockPool::Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift)
{
    Multithreading::ScopedLock lock(mutex, false);
    lock.Lock(-1);
    int id = (int)ECMemory::GetCurrentPoolId() >> 16;
    if (id < subPoolCount && subPools != 0 && subPools[id].arena != 0) {
        return subPools[id].Allocate(size, tagB, tagA, alignShift);
    }
    return 0;
}
