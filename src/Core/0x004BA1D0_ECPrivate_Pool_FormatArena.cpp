void* __cdecl memset(void* dst, int value, unsigned int count);

namespace Multithreading {
class Mutex {
public:
    Mutex(bool a, int b);
    ~Mutex();
    int pad0[8];
};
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
    void InitBlock(void* block, unsigned int size, unsigned char alignShift, unsigned int requested, unsigned char used, int unused1, int unused2);
    unsigned int freeLists[20];
    wchar_t name[64];
    int id;
    void* arena;
    void* firstBlock;
    unsigned int arenaSize;
    unsigned int usableSize;
    unsigned int alignShift;
    unsigned int granule;
    int unkF0;
    int unkF4;
    int unkF8;
    Multithreading::Mutex mutex;
};
}

// FUNCTION: 0x004BA1D0
bool ECPrivate::Pool::FormatArena()
{
    bool result = false;
    memset(freeLists, 0, 0x50);
    unsigned int a = (unsigned int)arena;
    unsigned int block = ((a + 0x1000f) & 0xffff0000) - 0x10;
    unsigned int off = block - a;
    usableSize = 0;
    firstBlock = 0;
    unkF8 = 1;
    if (off < arenaSize) {
        unsigned int size = (arenaSize - block) + a;
        usableSize = size;
        if (size >= granule) {
            firstBlock = (void*)block;
            InitBlock((void*)block, size, 8, 0, 0, 0, -1);
            AddFreeBlock(firstBlock);
            result = true;
        } else {
            usableSize = 0;
        }
    }
    return result;
}
