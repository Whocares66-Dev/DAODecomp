namespace Multithreading {
class ScopedLock {
public:
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
    int pad[2];
};
}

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
    int pad1[(0xE8 - 0x54) / 4];
    unsigned int shiftE8;
    int pad2[(0x100 - 0xEC) / 4];
    int mutexPad[8];
    unsigned int smallMax;
    unsigned int mediumMax;
    int smallList;
    int mediumList;
};
}

// FUNCTION: 0x004BAE70
void* ECPrivate::StringPool::Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift) {
    Multithreading::ScopedLock lock(mutexPad, false);
    lock.Lock(-1);
    void* block = 0;
    if ((size > smallMax || (block = (void*)freeLists[smallList]) == 0) &&
        (size >= mediumMax || (block = (void*)freeLists[mediumList]) == 0)) {
        return 0;
    }
    this->RemoveFreeBlock(block);
    ((unsigned char*)block)[7] = 1;
    void* footer = ((Block*)this)->GetFooter(block);
    ((unsigned int*)footer)[1] = size;
    int iVar2 = 1 << shiftE8;
    int m32 = iVar2;
    m32 = m32 - 1;
    __int64 uVar3 = m32;
    return (void*)((unsigned int)(uVar3 + (int)block + 0x10) & ~(unsigned int)uVar3);
}
