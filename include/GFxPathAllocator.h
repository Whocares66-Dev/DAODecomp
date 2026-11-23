#pragma once
#include "GTypes.h"
#include "GMemory.h"
#include "GNewOverrideBase.h"

// Hands out path storage from a chain of pages; only the last page is ever written to.
class GFxPathAllocator : public GNewOverrideBase
{
    struct Page
    {
        Page* pNext;        // +0x0
        UInt32 PageSize;    // +0x4  bytes of buffer after this header

        UByte* Buffer() { return (UByte*)(this + 1); }
    };

    static bool Holds(Page* page, const UByte* where)
    {
        return (SPInt)(where - page->Buffer()) < (SPInt)page->PageSize;
    }

    Page* pFirstPage;           // +0x0
    Page* pLastPage;            // +0x4
    UInt16 FreeBytes;           // +0x8  unused bytes at the end of the last page
    UInt16 DefaultPageSize;     // +0xA

public:
    GFxPathAllocator(UInt32 pageSize);                                       // 0x00944860
    ~GFxPathAllocator();                                                     // 0x00944880
    UByte* AllocPath(UInt32 edgesDataSize, UInt32 pathSize, UInt32 edgeSize); // 0x00946260
    UByte* AllocMemoryBlock(UInt32 sizeInCurrentPage, UInt32 sizeInNewPage);  // 0x009448A0
    bool ReallocLastBlock(UByte* block, UInt32 oldSize, UInt32 newSize);      // 0x00944920
    void SetDefaultPageSize(UInt32 pageSize);                                // 0x00944980
};
