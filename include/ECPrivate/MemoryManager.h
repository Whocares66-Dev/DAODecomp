#pragma once
#include "Multithreading/Mutex.h"

namespace ECPrivate
{
class Pool
{
  public:
    Pool();
    virtual ~Pool();
    virtual bool FormatArena();
    virtual void Reset();
    virtual void WalkBlocks();
    virtual void *Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void *Reallocate(void *ptr, unsigned int newSize);
    virtual void Free(void *ptr);
    virtual void *TakeFreeBlock(int size);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual void AddFreeBlock(void *block);
    virtual void RemoveFreeBlock(void *block);
    virtual unsigned int GetLargestFreeBlock();
    virtual float GetFragmentation();
    virtual unsigned int GetUsedBytes();
    virtual unsigned int GetFreeBytes();
    virtual bool ContainsAddress(void *ptr);
    virtual void vf40(int);
    virtual void AccumulateUsedByTag(unsigned int *totals);
    virtual bool SetSubPoolGranule(unsigned int size);
    virtual int CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void *name); // 0x004B9810
    virtual void DestroySubPool(unsigned int id);
    unsigned int freeLists[20];
    wchar_t name[64];
    int id;
    void *arena;
    void *firstBlock;
    unsigned int arenaSize;
    unsigned int usableSize;
    unsigned int alignShift;
    unsigned int granule;
    int unkF0;
    unsigned int allocationFallbackPolicy;
    int unkF8;
    unsigned char unkFC;
    unsigned char unkFD;
    char pad1[2];
    Multithreading::Mutex mutex;

    bool Initialize(int id, const wchar_t *name, void *a, unsigned int size, unsigned int c,
                    unsigned int allocationFallbackPolicy);
    void *FindFit(void *block, unsigned int size,
                  unsigned int align);                               // 0x004B9770
    bool ExtractPrintableText(void *block, void *out, int maxChars); // 0x004B9C80
    unsigned int GetBlockSize(void *ptr);
    void *FindFreeBlock(int size, unsigned int align);
    void *GetNextBlock(void *block);
    void *GetPreviousBlock(void *block);
    unsigned int GetRequestedSize(void *ptr);
    void GrowBlock(void *block, int delta);
    void InitBlock(void *block, unsigned int size, unsigned char alignShift, unsigned int requested, unsigned char used,
                   int unused1, int unused2);
    void PrintBlock(void *block, void *label);
    void *AlignBlock(void *block, unsigned int shift);
    void *SplitBlock(void *block, unsigned int newSize);
    unsigned int AlignedBlockSize(unsigned int address, unsigned int shift);
};

class StringPool : public Pool
{
  public:
    StringPool();
    virtual ~StringPool();
    virtual bool FormatArena();
    virtual void *Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void *Reallocate(void *ptr, unsigned int newSize);
    virtual void Free(void *ptr);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual float GetFragmentation() // fldz; ret: Stub::ReturnZeroFloat 0x0083A430
    {
        return 0.0f;
    }
    int smallStringMaxBytes;
    int largeStringMaxBytes;
    int smallStringFreeListIndex;
    int largeStringFreeListIndex;
};

class BlockPool : public Pool
{
  public:
    BlockPool();
    virtual bool FormatArena();
    virtual void *Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void *Reallocate(void *ptr, unsigned int newSize);
    virtual void Free(void *ptr);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual bool SetSubPoolGranule(unsigned int size);                                              // 0x004BB600
    virtual int CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, void *name); // 0x004BB630
    virtual void DestroySubPool(unsigned int id);
    int subPoolCount;
    Pool *subPools;
};

class MemoryManager
{
  public:
    MemoryManager();
    Pool *FindPoolContaining(void *ptr); // 0x004B8B90
    Pool *FindPoolById(int id);          // 0x004B9100
    Multithreading::Mutex mutex;         // +0x0
    ECPrivate::Pool pool;                // +0x20
    ECPrivate::StringPool stringPool;    // +0x140
    ECPrivate::BlockPool blockPoolA;     // +0x270
    ECPrivate::BlockPool blockPoolB;     // +0x398
    ECPrivate::Pool *poolSlots[4];       // +0x4C0
    unsigned currentPoolIndex;           // +0x4D0
};
} // namespace ECPrivate
