#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace ECPrivate {
void LogPrintf(const wchar_t* fmt, ...);
extern const char DAT_00AEC7B4[];

struct Block {
    unsigned int GetFooterTag(void* block);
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
    void* GetNextBlock(void* block);
    unsigned int GetRequestedSize(void* ptr);
    unsigned int GetBlockSize(void* ptr);
    static bool __stdcall ExtractPrintableText(void* block, void* out, int maxChars);
    void PrintBlock(void* block, void* label);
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

// FUNCTION: 0x004BA0F0
void ECPrivate::Pool::PrintBlock(void* block, void* label)
{
    char text[512];
    bool bVar1 = ExtractPrintableText(block, text, 0xfe);
    if (*((char*)block + 7) == 0) {
        LogPrintf(L"%ls, %p, size %d, FREE\n", label, block, GetBlockSize(block));
    }
    else if (bVar1) {
        LogPrintf(L"%ls, %p, requested %d, size %d, %ls, %ls, %s, File:%ls[%d] (%d), Text: \"%ls\"\n",
                  label, block, ((Block*)this)->GetFooterTag(block), *(unsigned int*)block, name, (void*)0, (void*)0,
                  DAT_00AEC7B4, -1, -1, text);
    }
    else {
        LogPrintf(L"%ls, %p, requested %d, size %d, %ls, %ls, %s, File:%ls[%d] (%d)\n",
                  label, block, ((Block*)this)->GetFooterTag(block), *(unsigned int*)block, name, (void*)0, (void*)0,
                  DAT_00AEC7B4, -1, -1);
    }
}
