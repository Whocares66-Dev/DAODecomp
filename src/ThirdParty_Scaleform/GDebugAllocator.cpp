#include <new>
#include "GDebugAllocator.h"
#include "gfx/GAtomic.h"
#include "gfx/GCheckedStaticLock.h"
#include "gfx/GAllocList.h"
#include "gfx/GMemory.h"

extern GAllocList *GFC_pAllocList;

extern GAllocator *g_pGDebugSysAlloc;

extern GDebugAllocator GDefaultDebugAllocatorInstance; // GMemory.cpp

namespace GUI
{
class ScaleformDebugMemoryAllocator;

extern ScaleformDebugMemoryAllocator g_scaleformDebugAllocator;

} // namespace GUI
// FUNCTION: 0x00419180 GDebugAllocator::`scalar deleting destructor'

// FUNCTION: 0x0041B2D0
const GAllocatorStats *GDebugAllocator::GetStats() const
{
    if (!g_pGDebugSysAlloc)
        g_pGDebugSysAlloc = GMemory::GetAllocator();
    return g_pGDebugSysAlloc->GetStats();
}

// FUNCTION: 0x0041B480
void GDebugAllocator::Free(void *a, int b, const char *c, int d, const char *e)
{
    if (a)
    {
        char *blk = (char *)a - 8;
        AllocListLock.GetLock()->Lock();
        if (GFC_pAllocList)
            GFC_pAllocList->RemoveBlock((UByte *)blk, b);
        AllocListLock.GetLock()->Unlock();
        if (!g_pGDebugSysAlloc)
            g_pGDebugSysAlloc = GMemory::GetAllocator();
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
        if (GFC_pAllocList)
            GFC_pAllocList->RemoveBlock((UByte *)blk, b);
        AllocListLock.GetLock()->Unlock();
        if (!g_pGDebugSysAlloc)
            g_pGDebugSysAlloc = GMemory::GetAllocator();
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
        g_pGDebugSysAlloc = GMemory::GetAllocator();
    void *record = g_pGDebugSysAlloc->Alloc(size + 12);
    if (!record)
        return 0;
    return GAllocList::AddBlockLocked(record, size, a, b, c, d);
}

// FUNCTION: 0x0041B670
void *GDebugAllocator::Realloc(void *ptr, UPInt size, int a, const char *b, int c, const char *d)
{
    int *p = (int *)ptr;
    if (!g_pGDebugSysAlloc)
        g_pGDebugSysAlloc = GMemory::GetAllocator();
    if (!p)
    {
        void *result = g_pGDebugSysAlloc->Alloc(size + 12);
        return GAllocList::AddBlockLocked(result, size, a, b, c, d);
    }
    if (!size)
    {
        int *base = p - 2;
        AllocListLock.GetLock()->Lock();
        if (GFC_pAllocList)
            GFC_pAllocList->RemoveBlock((UByte *)base, a);
        AllocListLock.GetLock()->Unlock();
        g_pGDebugSysAlloc->Free(base);
        return 0;
    }
    GAllocList::AllocInfo *old = (GAllocList::AllocInfo *)p[-2];
    void *result = g_pGDebugSysAlloc->Realloc(p - 2, size + 12);
    if (!result)
        return 0;
    return GAllocList::Update(old, result, size, a, b, c, d);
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

// FUNCTION: 0x0041B750
void *GDebugAllocator::AllocAligned(UPInt a0, UPInt a1, UPInt a2, int a3, const char *a4, int a5, const char *a6)
{
    if (g_pGDebugSysAlloc == 0)
        g_pGDebugSysAlloc = GMemory::GetAllocator();
    void *r = g_pGDebugSysAlloc->AllocAligned(a0 + 4, a1, a2 + 8);
    if (r == 0)
        return r;
    return GAllocList::AddBlockLocked(r, a0, a3, a4, a5, a6);
}

GAllocator *g_pGDebugSysAlloc;
