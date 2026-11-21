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

// FUNCTION: 0x004B99A0
void* ECPrivate::Pool::TakeFreeBlock(int size)
{
    void* block = 0;
    int idx = 0;
    if (0 < size) {
        do {
            size = size >> 1;
            idx = idx + 1;
        } while (0 < size);
        if (idx >= 0x14) {
            idx = 0x13;
        }
    }
    unsigned int* p = &freeLists[idx];
    while (*p == 0) {
        if (idx >= 0x14) {
            break;
        }
        p = p + 1;
        idx = idx + 1;
    }
    if (idx < 0x14) {
        block = (void*)freeLists[idx];
        if (block != 0) {
            RemoveFreeBlock(block);
        }
    }
    return block;
}
