namespace ECMemory {
void SetPoolFallback(bool enabled);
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
    void* GetNextBlock(void* block);
};
}

namespace ECPrivate {
class StringPool : public ECPrivate::Pool {
public:
    virtual ~StringPool();
    virtual bool FormatArena();
    virtual void* Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    virtual void* Reallocate(void* ptr, unsigned int newSize);
    virtual void Free(void* ptr);
    virtual void DebugReport(unsigned int command, unsigned int arg1, unsigned int arg2, unsigned int arg3);
    virtual float GetFragmentation();
    unsigned int freeLists[20];
    int pad1a[(0xE0 - 0x54) / 4];
    unsigned int arenaSize;
    int pad1b[(0xE8 - 0xE4) / 4];
    unsigned int shiftE8;
    int pad2a[(0xF0 - 0xEC) / 4];
    unsigned int field_F0;
    int pad2b[(0xFC - 0xF4) / 4];
    unsigned char flagFC;
    unsigned char pad2c[3];
    int mutexPad[8];
    unsigned int smallMax;
    unsigned int mediumMax;
    int smallList;
    int mediumList;
};
}

// FUNCTION: 0x004BAD50
bool ECPrivate::StringPool::FormatArena() {
    if (Pool::FormatArena()) {
        flagFC = 0;
        void* p = Pool::Allocate(smallMax, 0x7fffffff, 0x7fffffff, shiftE8);
        unsigned int* hdr = (unsigned int*)((char*)p - 0x10);
        unsigned int n = (arenaSize * 8 / 10) / *hdr;
        do {
            p = Pool::Allocate(smallMax, 0x7fffffff, 0x7fffffff, shiftE8);
            if (p == 0) goto LAB;
            n = n - 1;
        } while (n != 0);
        do {
            p = Pool::Allocate(mediumMax, 0x7fffffff, 0x7fffffff, shiftE8);
        } while (p != 0);
    LAB:
        ECMemory::SetPoolFallback(false);
        for (p = GetNextBlock(0); p != 0; p = GetNextBlock(p)) {
            if (((unsigned char*)p)[7] != 0) {
                this->AddFreeBlock(p);
            } else {
                this->RemoveFreeBlock(p);
            }
        }
        field_F0 = 0;
        flagFC = 1;
        ECMemory::SetPoolFallback(true);
        return true;
    }
    return false;
}
