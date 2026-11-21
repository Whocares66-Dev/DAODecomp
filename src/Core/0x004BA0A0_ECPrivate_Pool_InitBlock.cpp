#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECPrivate {
class Block {
public:
    void SetFooter(void* block, unsigned int size, unsigned int tag);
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
    void InitBlock(void* block, unsigned int size, unsigned char alignShift, unsigned int requested, unsigned char used, int unused1, int unused2);
};
}

struct BlockHeader {
    unsigned int size;
    unsigned char flag4;
    unsigned char flag5;
    unsigned char align6;
    unsigned char used7;
    unsigned int link8;
    unsigned int linkC;
};

// FUNCTION: 0x004BA0A0
void ECPrivate::Pool::InitBlock(void* block, unsigned int size, unsigned char alignShift, unsigned int requested, unsigned char used, int unused1, int unused2)
{
    if (!block) {
        return;
    }
    BlockHeader* h = (BlockHeader*)block;
    h->size = size;
    h->used7 = used;
    h->align6 = alignShift;
    h->flag4 = 0;
    h->link8 = 0;
    h->linkC = 0;
    h->flag5 = 0xff;
    ((ECPrivate::Block*)this)->SetFooter(block, size, requested);
}
