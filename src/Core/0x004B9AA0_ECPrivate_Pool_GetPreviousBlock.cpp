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
    void* GetPreviousBlock(void* block);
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
    int pad1[8];
};
}

// FUNCTION: 0x004B9AA0
void* ECPrivate::Pool::GetPreviousBlock(void* block)
{
    if (block == 0) {
        unsigned int* ftr = (unsigned int*)((char*)firstBlock + (usableSize - 8));
        if (ContainsAddress(ftr)) {
            void* p = (char*)firstBlock + (usableSize - *ftr);
            if (ContainsAddress(p)) {
                return p;
            }
        }
    } else {
        unsigned int* ftr = (unsigned int*)((char*)block - 8);
        if (ContainsAddress(ftr)) {
            void* p = (char*)block - *ftr;
            if (ContainsAddress(p)) {
                return p;
            }
        }
    }
    return 0;
}
