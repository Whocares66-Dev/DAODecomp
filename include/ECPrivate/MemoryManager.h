#pragma once
#include "ECPrivate/Block.h"
#include "Multithreading/Mutex.h"

namespace ECPrivate
{
void __cdecl LogPrintf(const wchar_t *fmt, ...);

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
    virtual Block *TakeFreeBlock(int size);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual void AddFreeBlock(Block *block);
    virtual void RemoveFreeBlock(Block *block);
    virtual unsigned int GetLargestFreeBlock();
    virtual float GetFragmentation();
    virtual unsigned int GetUsedBytes();
    virtual unsigned int GetFreeBytes();
    virtual bool ContainsAddress(void *ptr);
    virtual void vf40(int);
    virtual void AccumulateUsedByTag(unsigned int *totals);
    virtual bool SetSubPoolGranule(unsigned int size);
    virtual int CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA,
                              const wchar_t *name); // 0x004B9810
    virtual void DestroySubPool(unsigned int id);
    enum
    {
        kFreeListCount = 20
    };

    static int FreeListIndex(int bytes)
    {
        int index = 0;
        int size = bytes;
        if (size > 0)
        {
            do
            {
                size >>= 1;
                ++index;
            } while (size > 0);
            if (index >= kFreeListCount)
                index = kFreeListCount - 1;
        }
        return index;
    }

    Block *freeLists[kFreeListCount];
    wchar_t name[64];
    int id;
    void *arena;
    Block *firstBlock;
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

    bool Initialize(int id, const wchar_t *name, void *memory, unsigned int size, unsigned int alignmentShift,
                    unsigned int allocationFallbackPolicy);
    Block *FindFit(Block *block, unsigned int size,
                  unsigned int align);                               // 0x004B9770
    bool ExtractPrintableText(Block *block, wchar_t *out, int maxChars); // 0x004B9C80
    unsigned int GetBlockSize(void *ptr);
    Block *FindFreeBlock(int size, unsigned int align);
    Block *GetNextBlock(Block *block);
    Block *GetPreviousBlock(Block *block);
    unsigned int GetRequestedSize(void *ptr);
    void GrowBlock(Block *block, int delta);
    void InitBlock(Block *block, unsigned int size, unsigned char alignShift, unsigned int requested, unsigned char used,
                   int unused1, int unused2);
    void PrintBlock(Block *block, const wchar_t *label);
    Block *AlignBlock(Block *block, unsigned int shift);
    Block *SplitBlock(Block *block, unsigned int newSize);
    // 0x004B9820 returns the aligned payload address, used by Reallocate to compute the header overhead.
    void *AlignedBlockSize(Block *block, unsigned int shift);
    Block::Footer *GetFooter(Block *block);                                // 0x004B97F0
    unsigned int GetFooterTag(Block *block);                               // 0x004B9880
    bool TryMerge(Block *a, Block *b);                                     // 0x004B9A00
    void SetFooter(Block *block, unsigned int size, unsigned int tag);     // 0x004B9A50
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
    virtual int CreateSubPool(unsigned int size, unsigned int tagB, unsigned int tagA, const wchar_t *name); // 0x004BB630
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
