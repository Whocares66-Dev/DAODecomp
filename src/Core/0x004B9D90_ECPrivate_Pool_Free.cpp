#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {


class ScopedLock {
public:
    int pad0[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace ECPrivate {
class Block {
public:
    bool TryMerge(void* a, void* b);
};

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

    void* GetNextBlock(void* block);
    void* GetPreviousBlock(void* block);
};
}

// FUNCTION: 0x004B9D90
void ECPrivate::Pool::Free(void* ptr)
{
    if (ptr != 0) {
        Multithreading::ScopedLock lock(&mutex, false);
        lock.Lock(-1);
        char* block = (char*)ptr - 0x10;
        if (block[7] != 0) {
            block[7] = 0;
            char* next = (char*)GetNextBlock(block);
            if (next != 0 && next[7] == 0) {
                RemoveFreeBlock(next);
                ((ECPrivate::Block*)this)->TryMerge(block, next);
            }
            char* prev = (char*)GetPreviousBlock(block);
            if (prev != 0 && prev[7] == 0) {
                RemoveFreeBlock(prev);
                ((ECPrivate::Block*)this)->TryMerge(prev, block);
                block = prev;
            }
            AddFreeBlock(block);
        }
    }
}
