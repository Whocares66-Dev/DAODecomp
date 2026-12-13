#ifndef INC_GSTANDARDALLOCATOR_H
#define INC_GSTANDARDALLOCATOR_H

#include "GTypes.h"
#include "GAllocator.h"

#include "GAtomic.h"

class GStandardAllocator : public GAllocator
{
  private:
    struct Header
    {
        UInt8 Value;
        UInt8 SplitCount;

        enum ValueConstants
        {
            IndexMask = 0x7F,
            AllocatedMask = 0x80,
            AllocatedShift = 7
        };
        enum SplitConstants
        {
            Aligned = 0x80
        };

        inline bool IsRightNode()
        {
            return SplitCount == 0;
        }
        inline SInt GetIndex()
        {
            return Value & IndexMask;
        }

        inline bool IsAlignHeader() const
        {
            return (SplitCount & Aligned) != 0;
        }

        inline bool IsFree_And_IndexIs(UInt8 indexArg)
        {
            return Value == indexArg;
        }

        inline void SetValue(UInt8 indexArg, UInt8 allocatedArg, UInt8 splitCountArg)
        {
            Value = UInt8(indexArg | (allocatedArg << AllocatedShift));
            SplitCount = splitCountArg;
        }
        inline void SetIndex_And_AllocatedFlag(UInt8 indexArg, UInt8 allocatedArg)
        {
            Value = UInt8(indexArg | (allocatedArg << AllocatedShift));
        }
    };

    struct AlignHeader
    {
        UInt16 Offset;
        Header HeaderVal;

        static AlignHeader *Before(void *user)
        {
            return static_cast<AlignHeader *>(user) - 1;
        }

        inline void SetAligned(UInt16 offsetArg)
        {
            GASSERT(offsetArg);
            HeaderVal.SplitCount = Header::Aligned;
            Offset = offsetArg;
        }
        inline UInt16 GetOffset()
        {
            return (HeaderVal.IsAlignHeader()) ? Offset : 0;
        }
    };

    // A system allocation has a size word before the usual alignment and buddy header.
    struct SystemHeader
    {
        UPInt Size;            // +0x00
        AlignHeader Alignment; // +0x04
    };

    struct Node
    {
        Node *pNext;
        Node *pPrev;

        inline Node *GetRightNode(SPInt sizeArg)
        {
            return (Node *)(((UByte *)this) + sizeArg);
        }
        inline Node *GetLeftNode(SPInt sizeArg)
        {
            return (Node *)(((UByte *)this) - sizeArg);
        }

        inline Header *GetHeader()
        {
            return (Header *)(((UByte *)this) - sizeof(Header));
        }

        inline bool IsRightNode()
        {
            return GetHeader()->IsRightNode();
        }
        inline SInt GetIndex()
        {
            return GetHeader()->GetIndex();
        }

        inline bool IsFree_And_IndexIs(UInt8 indexArg)
        {
            return GetHeader()->IsFree_And_IndexIs(indexArg);
        }

        inline void SetValue(UInt8 indexArg, UInt8 allocatedArg, UInt8 splitCountArg)
        {
            GetHeader()->SetValue(indexArg, allocatedArg, splitCountArg);
        }
        inline void SetIndex_And_AllocatedFlag(UInt8 indexArg, UInt8 allocatedArg)
        {
            GetHeader()->SetIndex_And_AllocatedFlag(indexArg, allocatedArg);
        }
    };

    enum Constants
    {

        Buddy_TableSize = 15,
        Buddy_TableSpace = 32,

        Buddy_SmallTableIndex = 0,
        Buddy_BigTableIndex = Buddy_TableSpace,

        Buddy_SmallTableMaxIndex = Buddy_TableSize - 1,
        Buddy_BigTableMaxIndex = Buddy_BigTableIndex + Buddy_TableSize - 1,

#ifdef GFC_OS_PS2
        Buddy_BlockAlign = 8,
        Tracksizes_Header = 8,
#else
        Buddy_BlockAlign = sizeof(void *),
        Tracksizes_Header = sizeof(UPInt),
#endif
    };

    struct IndexEntry
    {

        Node Head;
        Node Tail;

        SPInt BlockSize;

        inline SPInt GetAllocSize()
        {
            return BlockSize - sizeof(Header);
        }
    };

    IndexEntry BlockTable[Buddy_TableSpace * 2];
    GAllocator *pBlockAllocator;
    GAllocator *pSystemAllocator;
    GAllocatorStats Stats;

    GLock Lock;

    void InitBlockTable(); // 0x0041AAB0

    void FreeBlock(Node *pnode); // 0x0041ABA0
    bool AllocBlock(UInt index); // 0x0041AB20

    void *SystemAlloc(size_t size, size_t align, size_t extra); // 0x0041ABC0
    void SystemFree(void *pmem, bool aligned);                  // 0x0041AC30

    void *TrackAllocation(void *block, UPInt size);
    void *AllocImpl(UPInt size, UPInt align, UPInt extra); // 0x0041AC60
    void FreeImpl(void *pmem, bool aligned);               // 0x0041AED0

  public:
    GStandardAllocator(); // 0x0041B310

    void *Alloc(UPInt size);               // 0x0041B150
    void *Realloc(void *pmem, UPInt size); // 0x0041B010
    void Free(void *pmem);                 // 0x0041B170

    void *AllocAligned(UPInt size, UPInt align, UPInt extra); // 0x0041B180
    void FreeAligned(void *pmem);                             // 0x0041B1A0

    const GAllocatorStats *GetStats() const // 0x0041B360
    {
        return &Stats;
    }
};

class GStandardBlockAllocator : public GAllocator
{
  public:
    GStandardBlockAllocator(); // 0x0041B2F0

    void Free(void *pmem);                 // 0x0041AA50
    void *Alloc(UPInt size);               // 0x0041AA70
    void *Realloc(void *pmem, UPInt size); // 0x0041AA90

    GAllocatorStats Stats;
    const GAllocatorStats *GetStats() const
    {
        return &Stats;
    }
};

#endif
