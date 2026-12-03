#include <new>
#include "GDebugAllocator.h"
#include "gfx/GAtomic.h"
#include "gfx/GCheckedStaticLock.h"
struct GDebugTracker
{
    void FUN_0041B280(void *, int);
};
struct GSysAlloc
{
    virtual void v0();
    virtual int *v1(int);
    virtual void Free(void *);
    virtual int *v3(void *, int);
    virtual int v4();
    virtual int *v5(int, int, int);
    virtual void FreeAligned(void *);
};
GSysAlloc *FUN_004191C0();
extern GDebugTracker *g_pGDebugAllocTracker;
extern GSysAlloc *g_pGDebugSysAlloc;
int *FUN_0041B560(int *, int, int, int, int, int);
int *FUN_0041B5C0(int, int *, int, int, int, int, int);
extern GDebugAllocator GDefaultDebugAllocatorInstance; // GMemory.cpp
namespace GUI
{
class ScaleformDebugMemoryAllocator;
extern ScaleformDebugMemoryAllocator g_scaleformDebugAllocator;
} // namespace GUI

// FUNCTION: 0x0041B2D0
const GAllocatorStats *GDebugAllocator::GetStats() const
{
    if (!g_pGDebugSysAlloc)
        g_pGDebugSysAlloc = FUN_004191C0();
    return (const GAllocatorStats *)g_pGDebugSysAlloc->v4();
}

// FUNCTION: 0x0041B480
void GDebugAllocator::Free(void *a, int b, const char *c, int d, const char *e)
{
    if (a)
    {
        char *blk = (char *)a - 8;
        AllocListLock.GetLock()->Lock();
        if (g_pGDebugAllocTracker)
            g_pGDebugAllocTracker->FUN_0041B280(blk, b);
        AllocListLock.GetLock()->Unlock();
        if (!g_pGDebugSysAlloc)
            g_pGDebugSysAlloc = FUN_004191C0();
        g_pGDebugSysAlloc->Free(blk);
    }
}

// FUNCTION: 0x0041B4E0
void GDebugAllocator::FreeAligned(void *a, int b, const char *c, int d, const char *e)
{
    if (a)
    {
        char *blk = (char *)a - 8;
        AllocListLock.GetLock()->Lock();
        if (g_pGDebugAllocTracker)
            g_pGDebugAllocTracker->FUN_0041B280(blk, b);
        AllocListLock.GetLock()->Unlock();
        if (!g_pGDebugSysAlloc)
            g_pGDebugSysAlloc = FUN_004191C0();
        g_pGDebugSysAlloc->FreeAligned(blk);
    }
}

// FUNCTION: 0x0041B540
void GDebugAllocator::Dump()
{
    AllocListLock.GetLock()->Lock();
    AllocListLock.GetLock()->Unlock();
}

// FUNCTION: 0x0041B620
void *GDebugAllocator::Alloc(UPInt size, int a, const char *b, int c, const char *d)
{
    if (!g_pGDebugSysAlloc)
        g_pGDebugSysAlloc = FUN_004191C0();
    int *record = g_pGDebugSysAlloc->v1(size + 12);
    if (!record)
        return 0;
    return FUN_0041B560(record, size, a, (int)b, c, (int)d);
}

// FUNCTION: 0x0041B670
void *GDebugAllocator::Realloc(void *ptr, UPInt size, int a, const char *b, int c, const char *d)
{
    int *p = (int *)ptr;
    if (!g_pGDebugSysAlloc)
        g_pGDebugSysAlloc = FUN_004191C0();
    if (!p)
    {
        int *result = g_pGDebugSysAlloc->v1(size + 12);
        return FUN_0041B560(result, size, a, (int)b, c, (int)d);
    }
    if (!size)
    {
        int *base = p - 2;
        AllocListLock.GetLock()->Lock();
        if (g_pGDebugAllocTracker)
            g_pGDebugAllocTracker->FUN_0041B280(base, a);
        AllocListLock.GetLock()->Unlock();
        g_pGDebugSysAlloc->Free(base);
        return 0;
    }
    int old = p[-2];
    int *result = g_pGDebugSysAlloc->v3(p - 2, size + 12);
    if (!result)
        return 0;
    return FUN_0041B5C0(old, result, size, a, (int)b, c, (int)d);
}

// FUNCTION: 0x0041B750
void *GDebugAllocator::AllocAligned(UPInt a0, UPInt a1, UPInt a2, int a3, const char *a4, int a5, const char *a6)
{
    if (g_pGDebugSysAlloc == 0)
        g_pGDebugSysAlloc = FUN_004191C0();
    int *r = g_pGDebugSysAlloc->v5(a0 + 4, a1, a2 + 8);
    if (r == 0)
        return r;
    return FUN_0041B560(r, a0, a3, (int)a4, a5, (int)a6);
}

// FUNCTION: 0x00AD52D0
void FUN_00AD52D0()
{
    GDefaultDebugAllocatorInstance.~GDebugAllocator();
}

// FUNCTION: 0x00AD5B90
void FUN_00AD5B90()
{
    new (&GUI::g_scaleformDebugAllocator) GDebugAllocator;
}

// FUNCTION: 0x00419180 GDebugAllocator::`scalar deleting destructor'

GDebugTracker *g_pGDebugAllocTracker;
GSysAlloc *g_pGDebugSysAlloc;
