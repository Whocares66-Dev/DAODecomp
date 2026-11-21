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
    virtual void vf40();
    virtual void AccumulateUsedByTag(unsigned int* totals);
    virtual bool SetSubPoolGranule(unsigned int size);
    virtual int CreateSubPool(int a, int b, int c, int d);
    virtual void DestroySubPool(unsigned int id);
    void* GetNextBlock(void* block);
    unsigned int GetRequestedSize(void* ptr);
    unsigned int GetBlockSize(void* ptr);
    unsigned int freeLists[20];
    wchar_t name[64];
    int id;
    void* arena;
    void* firstBlock;
    unsigned int arenaSize;
    unsigned int usableSize;
    unsigned int alignShift;
    unsigned int granule;
    int pad0[(0x100 - 0xF0) / 4];
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004B9F30
unsigned int ECPrivate::Pool::GetUsedBytes()
{
    void* block = GetNextBlock(0);
    unsigned int total = 0;
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    while (block != 0) {
        if (((char*)block)[7] != 0) {
            total += *(unsigned int*)block;
        }
        block = GetNextBlock(block);
    }
    return total;
}
