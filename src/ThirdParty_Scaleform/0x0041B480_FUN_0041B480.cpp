struct GLock {
    void Lock();
    void Unlock();
};

struct GSysAlloc {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p);
};

struct GDebugTracker {
    void FUN_0041B280(void* block, int arg);
};

GSysAlloc* FUN_004191C0();

extern GDebugTracker* DAT_00C1D998;
extern GSysAlloc* DAT_00C1D99C;
extern GLock DAT_00C1D9A0;

struct GDebugAllocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(int a, int b, int c, int d, int e);
};

// FUNCTION: 0x0041B480
void GDebugAllocator::Free(int a, int b, int c, int d, int e)
{
    if (a) {
        char* blk = (char*)a - 8;
        DAT_00C1D9A0.Lock();
        if (DAT_00C1D998)
            DAT_00C1D998->FUN_0041B280(blk, b);
        DAT_00C1D9A0.Unlock();
        if (!DAT_00C1D99C)
            DAT_00C1D99C = FUN_004191C0();
        DAT_00C1D99C->Free(blk);
    }
}
