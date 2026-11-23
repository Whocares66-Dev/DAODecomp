#include "../../include/GDebugAllocator.h"
struct GLock { void Lock(); void Unlock(); };
struct GDebugTracker { void FUN_0041B280(void*, int); };
struct GSysAlloc {
    virtual void v0();
    virtual int* v1(int);
    virtual void Free(void*);
    virtual int* v3(void*, int);
    virtual void v4();
    virtual int* v5(int, int, int);
    virtual void FreeAligned(void*);
};
GSysAlloc* FUN_004191C0();
extern GDebugTracker* DAT_00C1D998;
extern GSysAlloc* DAT_00C1D99C;
extern GLock DAT_00C1D9A0;
int* FUN_0041B560(int*, int, int, int, int, int);
int* FUN_0041B5C0(int, int*, int, int, int, int, int);
extern GDebugAllocator DAT_00BF0DE8;
namespace GUI { extern GDebugAllocator g_scaleformDebugAllocator; }

// FUNCTION: 0x0041B2D0
void GDebugAllocator::FUN_0041B2D0() {
    if (!DAT_00C1D99C)
        DAT_00C1D99C = FUN_004191C0();
    DAT_00C1D99C->v4();
}

// FUNCTION: 0x0041B480
void GDebugAllocator::Free(void* a, int b, int c, int d, int e)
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

// FUNCTION: 0x0041B4E0
void GDebugAllocator::FUN_0041B4E0(int a, int b, int c, int d, int e)
{
    if (a) {
        char* blk = (char*)a - 8;
        DAT_00C1D9A0.Lock();
        if (DAT_00C1D998)
            DAT_00C1D998->FUN_0041B280(blk, b);
        DAT_00C1D9A0.Unlock();
        if (!DAT_00C1D99C)
            DAT_00C1D99C = FUN_004191C0();
        DAT_00C1D99C->FreeAligned(blk);
    }
}

// FUNCTION: 0x0041B540
void GDebugAllocator::vfunction8() {
    DAT_00C1D9A0.Lock();
    DAT_00C1D9A0.Unlock();
}

// FUNCTION: 0x0041B620
void* GDebugAllocator::Alloc(unsigned int size, int a, int b, int c, int d)
{
    if (!DAT_00C1D99C)
        DAT_00C1D99C = FUN_004191C0();
    int* record = DAT_00C1D99C->v1(size + 12);
    if (!record)
        return 0;
    return FUN_0041B560(record, size, a, b, c, d);
}

// FUNCTION: 0x0041B670
void* GDebugAllocator::Realloc(void* ptr, unsigned int size, int a, int b, int c, int d) {
    int* p = (int*)ptr;
    if (!DAT_00C1D99C) DAT_00C1D99C = FUN_004191C0();
    if (!p) { int* result = DAT_00C1D99C->v1(size + 12); return FUN_0041B560(result, size, a, b, c, d); }
    if (!size) {
        int* base = p - 2;
        DAT_00C1D9A0.Lock();
        if (DAT_00C1D998) DAT_00C1D998->FUN_0041B280(base, a);
        DAT_00C1D9A0.Unlock();
        DAT_00C1D99C->Free(base);
        return 0;
    }
    int old = p[-2];
    int* result = DAT_00C1D99C->v3(p - 2, size + 12);
    if (!result) return 0;
    return FUN_0041B5C0(old, result, size, a, b, c, d);
}



// FUNCTION: 0x0041B750
void* GDebugAllocator::AllocAligned(unsigned int a0, unsigned int a1, unsigned int a2, int a3, int a4, int a5, int a6)
{
    if (DAT_00C1D99C == 0)
        DAT_00C1D99C = FUN_004191C0();
    int* r = DAT_00C1D99C->v5(a0 + 4, a1, a2 + 8);
    if (r == 0)
        return r;
    return FUN_0041B560(r, a0, a3, a4, a5, a6);
}

// FUNCTION: 0x00AD52D0
void GDebugAllocator::FUN_00AD52D0()
{
    DAT_00BF0DE8.~GDebugAllocator();
}

// FUNCTION: 0x00AD5B90
void GDebugAllocator::FUN_00AD5B90() { *(int*)&GUI::g_scaleformDebugAllocator = (int)&GDebugAllocator::vftable; }

// FUNCTION: 0x00419180 GDebugAllocator::`scalar deleting destructor'
