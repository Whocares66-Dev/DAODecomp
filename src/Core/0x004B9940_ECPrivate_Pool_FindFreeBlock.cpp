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
    void* FindFit(void* block, int size, unsigned int align);
    void* FindFreeBlock(int size, unsigned int align);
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

// FUNCTION: 0x004B9940
void* ECPrivate::Pool::FindFreeBlock(int size, unsigned int align)
{
    void* result = 0;
    int idx = 0;
    int t = size;
    if (size > 0) {
        do {
            t >>= 1;
            idx++;
        } while (t > 0);
        if (idx >= 0x14) {
            idx = 0x13;
        }
    }
    int i = idx;
    unsigned int* p = &freeLists[i];
    while (i < 0x14) {
        unsigned int head = *p;
        if (head != 0) {
            result = FindFit((void*)head, size, align);
        }
        i++;
        p++;
        if (result == 0) {
            continue;
        }
        break;
    }
    return result;
}
