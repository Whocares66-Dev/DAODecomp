#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace std { template<class K, class V> struct map { V& operator[](const K&); }; }

namespace Multithreading {


class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
};
}

void* __cdecl memcpy(void* dst, const void* src, unsigned int count);

namespace ECPrivate {
class Block {
public:
    void* __thiscall GetFooter(void* block);
};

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

// FUNCTION: 0x004BAF80
void* ECPrivate::StringPool::Reallocate(void* ptr, unsigned int newSize) {
    void* dst;
    unsigned int* footer;
    if (ptr != 0) {
        Multithreading::ScopedLock lock((char*)this + 0x100, false);
        lock.Lock(-1);
        unsigned char* blk = (unsigned char*)ptr - 0x10;
        footer = (unsigned int*)((ECPrivate::Block*)this)->GetFooter(blk);
        if (*(unsigned int*)blk < newSize) {
            int align = blk[6];
            unsigned int tagA = blk[4];
            unsigned int tagB = blk[5];
            dst = this->Allocate(newSize, tagB, tagA, align);
            if (dst != 0) {
                memcpy(dst, ptr, footer[1]);
                this->Free(ptr);
            }
        } else {
            dst = ptr;
            footer[1] = newSize;
        }
        return dst;
    }
    return 0;
}
