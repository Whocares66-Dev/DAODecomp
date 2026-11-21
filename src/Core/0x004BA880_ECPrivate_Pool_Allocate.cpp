#include "Multithreading/ScopedLock.h"
namespace ECPrivate {
class Block {
public:
    void* GetFooter(void* block);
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

    void* FindFreeBlock(int size, unsigned int align);
    void* AlignBlock(void* block, unsigned int shift);
    void* SplitBlock(void* block, unsigned int newSize);
};
}

void* ECPrivate::Block::GetFooter(void* block)
{
    if (block) return (char*)block + *(int*)block - 8;
    return 0;
}

__forceinline void* AlignAddress(void* p, unsigned int shift)
{
    __int64 mask = (int)((1 << shift) - 1);
    return (void*)(((unsigned int)p + (unsigned int)mask) & ~(unsigned int)mask);
}
// FUNCTION: 0x004BA880
void* ECPrivate::Pool::Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift)
{
    Multithreading::ScopedLock lock(&mutex, false);
    lock.Lock(-1);
    if (alignShift == -1) {
        alignShift = this->alignShift;
    }
    unsigned int rounded = (size + 3) & 0xfffffffc;
    unsigned char* block = (unsigned char*)FindFreeBlock(rounded, alignShift);
    if (block != 0) {
        RemoveFreeBlock(block);
        
        unsigned int b = (unsigned int)block;
        unsigned int minSize = granule;
        unsigned char* end = (unsigned char*)AlignAddress(block + 0x10, alignShift);
        unsigned int need = end - block + rounded + 8;
        if (minSize > need) {
            need = minSize;
        }
        if (*(unsigned int*)block > minSize + need) {
            void* rest = SplitBlock(block, need);
            AddFreeBlock(rest);
        }
        block[6] = (unsigned char)alignShift;
        block[7] = 1;
        unsigned char* aligned = (unsigned char*)AlignBlock(block, alignShift);
        unsigned char* footer = (unsigned char*)((Block*)this)->GetFooter(aligned);
        *(unsigned int*)(footer + 4) = size;
        return AlignAddress(aligned + 0x10, alignShift);
    }
    return 0;
}
