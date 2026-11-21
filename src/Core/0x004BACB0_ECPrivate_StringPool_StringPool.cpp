#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std { template<class K, class V> struct map { V& operator[](const K&); }; }

namespace Multithreading {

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
    virtual int CreateSubPool(int a, int b, int c, int d);
    virtual void DestroySubPool(unsigned int id);
};
}

namespace ECPrivate {
class StringPool : public ECPrivate::Pool {
public:
    StringPool();
    virtual ~StringPool();
    virtual bool FormatArena();
    virtual void* Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void* Reallocate(void* ptr, unsigned int newSize);
    virtual void Free(void* ptr);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual float GetFragmentation();
    int pad[0x11c / 4];
    unsigned int smallMax;
    unsigned int mediumMax;
    int smallList;
    int mediumList;
};
}

// FUNCTION: 0x004BACB0
ECPrivate::StringPool::StringPool() : ECPrivate::Pool() {
    smallMax = 0x60;
    mediumMax = 0x600;
    int n = 0;
    int v = 0x78;
    do {
        v >>= 1;
        n = n + 1;
    } while (v > 0);
    if (n >= 0x14) n = 0x13;
    smallList = n;
    int m = 0;
    int w = 0x618;
    do {
        w >>= 1;
        m = m + 1;
    } while (w > 0);
    if (m >= 0x14) m = 0x13;
    mediumList = m;
}
