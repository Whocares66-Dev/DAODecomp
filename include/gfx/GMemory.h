#ifndef INC_GMEMORY_H
#define INC_GMEMORY_H

#include "GTypes.h"
#include "GAllocator.h"

#ifdef GFC_OS_PSP
#include <new>
#endif

class GMemory;

#ifdef GFC_BUILD_DEFINE_NEW

#ifndef GFC_DEFINE_NEW
#define GFC_DEFINE_NEW new (__FILE__, __LINE__)
#endif
#endif

#if defined(GFC_BUILD_DEFINE_NEW) && defined(GFC_DEFINE_NEW)
#undef new
#endif

#define GKERNEL_EXPORT

#ifndef GFC_BUILD_DEBUG

#define GALLOC(s) GMemory::Alloc((s))
#define GALLOC_CLASS(s, c) GMemory::Alloc((s))
#define GREALLOC(p, s) GMemory::Realloc((p), (s))
#define GREALLOC_CLASS(p, s) GMemory::Realloc((p), (s))
#define GFREE(p) GMemory::Free((p))
#define GFREE_CLASS(p, c) GMemory::Free((p))

#define GALLOC_ALIGN(s, a) GMemory::AllocAligned((s), (a))
#define GFREE_ALIGN(s) GMemory::FreeAligned((s))

#else

#define GALLOC(s) GMemory::DebugAlloc((s), 1, __FILE__, __LINE__)
#define GALLOC_CLASS(s, c) GMemory::DebugAlloc((s), 1, __FILE__, __LINE__, (#c))
#define GREALLOC(p, s) GMemory::DebugRealloc((p), (s), 1, __FILE__, __LINE__)
#define GREALLOC_CLASS(p, s, c) GMemory::DebugRealloc((p), (s), 1, __FILE__, __LINE__, (#c))
#define GFREE(p) GMemory::DebugFree((p), 1, __FILE__, __LINE__)
#define GFREE_CLASS(p, c) GMemory::DebugFree((p), 1, __FILE__, __LINE__, (#c))

#define GALLOC_ALIGN(s, a) GMemory::DebugAllocAligned((s), (a), 0, 1, __FILE__, __LINE__)
#define GFREE_ALIGN(p) GMemory::DebugFreeAligned((p), 1, __FILE__, __LINE__)

#endif

class GMemory
{
  public:
    GKERNEL_EXPORT static void GSTDCALL SetAllocator(GAllocator *pallocator); // 0x004191A0
    GKERNEL_EXPORT static GAllocator *GSTDCALL GetAllocator();                // 0x004191C0

    GINLINE static const GAllocatorStats *GetAllocatorStats()
    {
        return GetAllocator()->GetStats();
    }

    GKERNEL_EXPORT static void GSTDCALL SetDebugAllocator(GDebugAllocator *pallocator); // 0x004191D0
    GKERNEL_EXPORT static GDebugAllocator *GSTDCALL GetDebugAllocator();

    GKERNEL_EXPORT static void GSTDCALL SetSystemAllocator(GAllocator *pallocator); // 0x004191F0
    GKERNEL_EXPORT static void GSTDCALL SetBlockAllocator(GAllocator *pallocator);
    GKERNEL_EXPORT static GAllocator *GSTDCALL GetBlockAllocator(); // 0x00419210

    GKERNEL_EXPORT static void *GSTDCALL Alloc(UPInt size); // 0x00419220

    GKERNEL_EXPORT static void *GSTDCALL Realloc(void *pmemBlock,
                                                 UPInt newSize); // 0x00419230

    GKERNEL_EXPORT static void GSTDCALL Free(void *pmemBlock); // 0x00419240

    GKERNEL_EXPORT static void *GSTDCALL AllocAligned(UPInt size, UPInt align = 0, UPInt extra = 0); // 0x00419250
    GKERNEL_EXPORT static void GSTDCALL FreeAligned(void *pmemBlock);                                // 0x00419260

#if defined(GFC_BUILD_DEBUG)

    GKERNEL_EXPORT static void *GSTDCALL DebugAlloc(UPInt size, int blocktype, const char *pfilename, int line,
                                                    const char *pclassname = 0);
    GKERNEL_EXPORT static void *GSTDCALL DebugRealloc(void *pmemBlock, UPInt newSize, int blocktype,
                                                      const char *pfilename, int line, const char *pclassname = 0);
    GKERNEL_EXPORT static void GSTDCALL DebugFree(void *pmemBlock, int blocktype, const char *pfilename, int line,
                                                  const char *pclassname = 0);

    GKERNEL_EXPORT static void *GSTDCALL DebugAllocAligned(UPInt size, UPInt align, UPInt extra, int blocktype,
                                                           const char *pfilename, int line, const char *pclassname = 0);
    GKERNEL_EXPORT static void GSTDCALL DebugFreeAligned(void *pmemBlock, int blocktype, const char *pfilename,
                                                         int line, const char *pclassname = 0);

    GKERNEL_EXPORT static void GSTDCALL DetectMemoryLeaks();
#else

    GINLINE static void *DebugAlloc(UPInt size, int blocktype, const char *pfilename, int line,
                                    const char *pclassname = 0)
    {
        GUNUSED4(blocktype, pfilename, line, pclassname);
        return GMemory::Alloc(size);
    }
    GINLINE static void *DebugRealloc(void *pmemBlock, UPInt newSize, int blocktype, const char *pfilename, int line,
                                      const char *pclassname = 0)
    {
        GUNUSED4(blocktype, pfilename, line, pclassname);
        return GMemory::Realloc(pmemBlock, newSize);
    }
    GINLINE static void DebugFree(void *pmemBlock, int blocktype, const char *pfilename, int line,
                                  const char *pclassname = 0)
    {
        GUNUSED4(blocktype, pfilename, line, pclassname);
        GMemory::Free(pmemBlock);
        return;
    }

    GINLINE static void *DebugAllocAligned(UPInt size, UPInt align, UPInt extra, int blocktype, const char *pfilename,
                                           int line, const char *pclassname = 0)
    {
        GUNUSED4(blocktype, pfilename, line, pclassname);
        return GMemory::AllocAligned(size, align, extra);
    }
    GINLINE static void DebugFreeAligned(void *pmemBlock, int blocktype, const char *pfilename, int line,
                                         const char *pclassname = 0)
    {
        GUNUSED4(blocktype, pfilename, line, pclassname);
        GMemory::FreeAligned(pmemBlock);
        return;
    }

    GINLINE static void DetectMemoryLeaks()
    {
    }
#endif
};

#ifdef GFC_BUILD_NEW_OVERRIDE

GINLINE void *operator new(size_t n)
{
    return GMemory::Alloc(n);
}
GINLINE void *operator new[](size_t n)
{
    return GMemory::Alloc(n);
}
GINLINE void operator delete(void *ptr)
{
    GMemory::Free(ptr);
}
GINLINE void operator delete[](void *ptr)
{
    GMemory::Free(ptr);
}

GINLINE void *operator new(size_t n, const char *pfilename, int line)
{
    return GMemory::DebugAlloc(n, 1, pfilename, line);
}
GINLINE void *operator new[](size_t n, const char *pfilename, int line)
{
    return GMemory::DebugAlloc(n, 1, pfilename, line);
}
GINLINE void operator delete(void *ptr, const char *pfilename, int line)
{
    GMemory::DebugFree(ptr, 1, pfilename, line);
}
GINLINE void operator delete[](void *ptr, const char *pfilename, int line)
{
    GMemory::DebugFree(ptr, 1, pfilename, line);
}

GINLINE void *operator new(size_t n, int blocktype, const char *pfilename, int line)
{
    return GMemory::DebugAlloc(n, blocktype, pfilename, line);
}
GINLINE void *operator new[](size_t n, int blocktype, const char *pfilename, int line)
{
    return GMemory::DebugAlloc(n, blocktype, pfilename, line);
}
GINLINE void operator delete(void *ptr, int blocktype, const char *pfilename, int line)
{
    GMemory::DebugFree(ptr, blocktype, pfilename, line);
}
GINLINE void operator delete[](void *ptr, int blocktype, const char *pfilename, int line)
{
    GMemory::DebugFree(ptr, blocktype, pfilename, line);
}

#endif

#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE

#if defined(GFC_CC_MSVC) || defined(GFC_OS_SYMBIAN)
GINLINE void *operator new(size_t n, void *ptr)
{
    return ptr;
    GUNUSED(n);
}
GINLINE void operator delete(void *ptr, void *ptr2)
{
    return;
    GUNUSED2(ptr, ptr2);
}
#else
#include <new>
#endif

#endif

#define GFC_MEMORY_REDEFINE_NEW_IMPL(class_name, init_mem)                                                             \
    void *operator new(size_t szArg)                                                                                   \
    {                                                                                                                  \
        void *pVar = GALLOC(szArg);                                                                                    \
        init_mem(class_name, pVar);                                                                                    \
        return pVar;                                                                                                   \
    }                                                                                                                  \
    void operator delete(void *pArg)                                                                                   \
    {                                                                                                                  \
        GFREE(pArg);                                                                                                   \
    }                                                                                                                  \
    void *operator new(size_t szArg, const char *filenameArg, int lineArg)                                             \
    {                                                                                                                  \
        void *pVar = GMemory::DebugAlloc(szArg, 1, filenameArg, lineArg);                                              \
        init_mem(class_name, pVar);                                                                                    \
        return pVar;                                                                                                   \
    }                                                                                                                  \
    void operator delete(void *pArg, const char *filenameArg, int lineArg)                                             \
    {                                                                                                                  \
        GMemory::DebugFree(pArg, 1, filenameArg, lineArg);                                                             \
    }                                                                                                                  \
    void *operator new(size_t szArg, int blocktypeArg, const char *filenameArg, int lineArg)                           \
    {                                                                                                                  \
        void *pVar = GMemory::DebugAlloc(szArg, blocktypeArg, filenameArg, lineArg);                                   \
        init_mem(class_name, pVar);                                                                                    \
        return pVar;                                                                                                   \
    }                                                                                                                  \
    void operator delete(void *pArg, int blocktypeArg, const char *filenameArg, int lineArg)                           \
    {                                                                                                                  \
        GMemory::DebugFree(pArg, blocktypeArg, filenameArg, lineArg);                                                  \
    }

#define GFC_MEMORY_INIT_MEM_NONE(class_name, pArg)

#define GFC_MEMORY_REDEFINE_NEW(class_name) GFC_MEMORY_REDEFINE_NEW_IMPL(class_name, GFC_MEMORY_INIT_MEM_NONE)

class GNewOverrideBase
{
  public:
    GFC_MEMORY_REDEFINE_NEW(GNewOverrideBase) // operator delete(void *) 0x00416D70
};

#if defined(GFC_BUILD_DEFINE_NEW) && defined(GFC_DEFINE_NEW)
#define new GFC_DEFINE_NEW
#endif

#endif
