#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad0[2];
};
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
    char pad0[0xD8 - 4];
    void* arena;
    char pad1[0x100 - 0xDC];
    Multithreading::Mutex mutex;
};

class BlockPool : public Pool {
public:
    void* Reallocate(void* ptr, unsigned int newSize);
    int subPoolCount;
    Pool* subPools;
};
}

// FUNCTION: 0x004BBA90
void* ECPrivate::BlockPool::Reallocate(void* ptr, unsigned int newSize)
{
    if (ptr && subPools) {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        for (int i = 0; i < subPoolCount; ++i) {
            if (0 != subPools[i].arena) {
                bool present = subPools[i].ContainsAddress(ptr);
                if (present & present) {
                    return subPools[i].Reallocate(ptr, newSize);
                }
            }
        }
    }
    return 0;
}
