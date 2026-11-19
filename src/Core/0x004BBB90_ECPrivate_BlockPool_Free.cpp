namespace ECPrivate {
class Pool {
public:
    virtual void vf00();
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
    char pad0[0xD8 - 4];
    int unkD8;
    char pad1[0x120 - 0xDC];
};

class BlockPool : public Pool {
public:
    void Free(void* ptr);
    int subPoolCount;
    Pool* subPools;
};
}

// FUNCTION: 0x004BBB90
void ECPrivate::BlockPool::Free(void* ptr)
{
    if (ptr != 0 && subPools != 0) {
        int i = 0;
        if (0 < subPoolCount) {
            do {
                if (subPools[i].unkD8 != 0 && subPools[i].ContainsAddress(ptr)) {
                    subPools[i].Free(ptr);
                }
                ++i;
            } while (i < subPoolCount);
        }
    }
}
