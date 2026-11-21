#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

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

// FUNCTION: 0x004B9B60
void ECPrivate::Pool::RemoveFreeBlock(void* block)
{
    if (block != 0) {
        if (((unsigned int*)block)[3] != 0) {
            ((unsigned int*)((unsigned int*)block)[3])[2] = ((unsigned int*)block)[2];
        }
        if (((unsigned int*)block)[2] != 0) {
            ((unsigned int*)((unsigned int*)block)[2])[3] = ((unsigned int*)block)[3];
        }
        int size = (int)((unsigned int*)block)[0];
        int idx = 0;
        if (size > 0) {
            do {
                size = size >> 1;
                idx = idx + 1;
            } while (size > 0);
            idx = idx < 0x14 ? idx : 0x13;
        }
        if (block == (void*)freeLists[idx]) {
            freeLists[idx] = ((unsigned int*)block)[2];
        }
        ((unsigned int*)block)[2] = 0;
        ((unsigned int*)block)[3] = 0;
    }
}
