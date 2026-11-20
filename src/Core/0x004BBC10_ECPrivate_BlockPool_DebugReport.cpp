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
void LogPrintf(const wchar_t* fmt, ...);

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
    int unkD8;
    char pad1[0x120 - 0xDC];
};

class BlockPool : public Pool {
public:
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    int subPoolCount;
    Pool* subPools;
};
}

// FUNCTION: 0x004BBC10
void ECPrivate::BlockPool::DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    Multithreading::ScopedLock lock((void*)((char*)this + 0x100), false);
    lock.Lock(-1);
    char* name = (char*)this + 0x54;
    ECPrivate::LogPrintf(L"\n-----------------------------------------------\n", name);
    ECPrivate::LogPrintf(L"\nBlockPool: %ls\n\n", name);
    Pool::DebugReport(command, arg1, arg2, arg3);
    ECPrivate::LogPrintf(L"\n\n-%ls SubPools:-----------------------------\n\n", name);
    if (subPools != 0)
    {
        for (int i = 0; i < subPoolCount; ++i)
        {
            if (subPools[i].unkD8 != 0)
                subPools[i].DebugReport(command, arg1, arg2, arg3);
        }
    }
    ECPrivate::LogPrintf(L"\n\n-----------------------------------------------\n\n", name);
}
