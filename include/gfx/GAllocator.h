#ifndef INC_GALLOCATOR_H
#define INC_GALLOCATOR_H

#include "GTypes.h"

class GAllocator;
class GDebugAllocator;
struct GAllocatorStats;

// The exe's vftable: 7 slots (destructor, Alloc, Free, Realloc, GetStats,
// AllocAligned, FreeAligned).
class GAllocator
{
  public:
    virtual ~GAllocator() // 0x00419160 (scalar deleting)
    {
    }

    virtual void *Alloc(UPInt size) = 0;

    virtual void Free(void *pmemBlock) = 0;

    virtual void *Realloc(void *pmemBlock, UPInt newSize) = 0;

    virtual const GAllocatorStats *GetStats() const
    {
        GASSERT(0);
        return 0;
    }

    virtual void *AllocAligned(UPInt size, UPInt align, UPInt extra = 0); // 0x0041A9E0

    virtual void FreeAligned(void *pmemBlock); // 0x0041AA30
};

// The exe's vftable: 8 slots, in declaration order.
class GDebugAllocator
{
  public:
    virtual ~GDebugAllocator() // 0x00419180 (scalar deleting)
    {
    }

    virtual void Free(char *pmemBlock, int blocktype, const char *pfilename, int line,
                      const char *pclassname = 0); // 0x0041B480

    virtual void *Alloc(UPInt size, int blocktype, const char *pfilename, int line,
                        const char *pclassname = 0); // 0x0041B620

    virtual void *Realloc(void *pmemBlock, UPInt newSize, int blocktype, const char *pfilename, int line, // 0x0041B670
                          const char *pclassname = 0);

    virtual void FreeAligned(char *pmemBlock, int blocktype, const char *pfilename, int line, // 0x0041B4E0
                             const char *pclassname = 0);

    virtual void *AllocAligned(UPInt size, UPInt align, UPInt extra, int blocktype, const char *pfilename,
                               int line, // 0x0041B750
                               const char *pclassname = 0);

    virtual const GAllocatorStats *GetStats() const; // 0x0041B2D0

    virtual void Dump(); // 0x0041B540
};

struct GAllocatorStats
{

    UInt AllocCount;
    UInt FreeCount;
    UInt ReallocCount;

    UInt64 AllocSize;
    UInt64 FreeSize;
    UInt64 AllocSizeUsed;
    UInt64 FreeSizeUsed;

    UInt64 StaticAllocSize;
    UInt64 StaticAllocSizeUsed;

    UPInt GetSizeAllocated() const
    {
        return (UPInt)(AllocSize - FreeSize);
    }
    UPInt GetSizeUsed() const
    {
        return (UPInt)(AllocSizeUsed - FreeSizeUsed);
    }
};

#endif
