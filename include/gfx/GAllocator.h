#ifndef INC_GALLOCATOR_H
#define INC_GALLOCATOR_H

#include "GTypes.h"

class GAllocator;
class GDebugAllocator;
struct GAllocatorStats;

class GAllocator
{
  public:
    virtual ~GAllocator()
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

    virtual void *AllocAligned(UPInt size, UPInt align, UPInt extra = 0);

    virtual void FreeAligned(void *pmemBlock);
};

class GDebugAllocator
{
  public:
    virtual ~GDebugAllocator()
    {
    }

    virtual void Free(void *pmemBlock, int blocktype, const char *pfilename, int line, const char *pclassname = 0);

    virtual void *Alloc(UPInt size, int blocktype, const char *pfilename, int line, const char *pclassname = 0);

    virtual void *Realloc(void *pmemBlock, UPInt newSize, int blocktype, const char *pfilename, int line,
                          const char *pclassname = 0);

    virtual void FreeAligned(void *pmemBlock, int blocktype, const char *pfilename, int line,
                             const char *pclassname = 0);

    virtual void *AllocAligned(UPInt size, UPInt align, UPInt extra, int blocktype, const char *pfilename, int line,
                               const char *pclassname = 0);

    virtual const GAllocatorStats *GetStats() const;

    virtual void Dump();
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
