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
};
}

struct FreeBlockHdr {
    int size;
    unsigned char b4, b5, b6, used;
    FreeBlockHdr* next;
    FreeBlockHdr* prev;
};

// FUNCTION: 0x004B9B20
void ECPrivate::Pool::AddFreeBlock(void* block)
{
    if (block != 0) {
        FreeBlockHdr* b = (FreeBlockHdr*)block;
        int size = b->size;
        int idx = 0;
        if (size > 0) {
            do {
                size = size >> 1;
                idx = idx + 1;
            } while (size > 0);
            if (idx >= 0x14) {
                idx = 0x13;
            }
        }
        b->used = 0;
        FreeBlockHdr* head = (FreeBlockHdr*)freeLists[idx];
        freeLists[idx] = (unsigned int)b;
        if (head != 0) {
            head->prev = b;
            b->next = head;
        }
    }
}
