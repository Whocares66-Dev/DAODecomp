// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTypes.h"

#ifdef GFC_OS_WIN32
#include <windows.h>
#endif
#ifdef GFC_OS_XBOX360
#include "PPCIntrinsics.h"
#endif

#if defined(GFC_OS_PS3) || defined(GFC_OS_DARWIN) || defined(GFC_OS_SYMBIAN) || defined(GFC_OS_WII) ||                 \
    defined(GFC_CC_RENESAS)
#include <stdlib.h>
#else
#include <malloc.h>
#endif

#include "gfx/GStandardAllocator.h"
#include "gfx/GMemory.h"
#include "gfx/GFunctions.h"

#define GFC_MEMORY_TRACKSIZES

void *GAllocator::AllocAligned(UPInt sizeArg, UPInt alignArg, UPInt extraArg)
{
    GASSERT(alignArg <= 0x10000);
    GASSERT(((alignArg - 1) & alignArg) == 0);

    GASSERT((extraArg & (sizeof(void *) - 1)) == 0);

    if (alignArg == 0)
        alignArg = sizeof(void *);

    UPInt headerSizeVar = extraArg + sizeof(UInt16);

    UPInt addrVar = (UPInt)Alloc(headerSizeVar + alignArg - 1 + sizeArg);
    if (addrVar == 0)
        return 0;

    UPInt closestAddrVar = addrVar + headerSizeVar;
    UPInt alignedDataAddrVar = (closestAddrVar + alignArg - 1) & ~(alignArg - 1);
    UPInt userAddrVar = alignedDataAddrVar - extraArg;

    UPInt offsetVar = userAddrVar - addrVar;
    *(UInt16 *)(userAddrVar - sizeof(UInt16)) = (UInt16)offsetVar;

    return (void *)userAddrVar;
}

void GAllocator::FreeAligned(void *memBlockArg)
{
    if (!memBlockArg)
        return;

    UPInt offsetVar = *(((UInt16 *)memBlockArg) - 1);
    Free(((UByte *)memBlockArg) - offsetVar);
}

// FUNCTION: 0x0041B2F0
GStandardBlockAllocator::GStandardBlockAllocator()
{
    GMemUtil::Set(&Stats, 0, sizeof(GAllocatorStats));
}

// FUNCTION: 0x0041AA50
void GStandardBlockAllocator::Free(void *memArg)
{
#ifdef GFC_OS_WIN32
    ::VirtualFree(memArg, 0, MEM_RELEASE);
#else
    ::free(memArg);
#endif
}

// FUNCTION: 0x0041AA70
void *GStandardBlockAllocator::Alloc(UPInt sizeArg)
{
#ifdef GFC_OS_WIN32
    return ::VirtualAlloc(0, sizeArg, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
#else
    return ::malloc(sizeArg);
#endif
}

// FUNCTION: 0x0041AA90
void *GStandardBlockAllocator::Realloc(void *memArg, UPInt sizeArg)
{
#ifdef GFC_OS_WIN32
    return ::VirtualAlloc(memArg, sizeArg, MEM_COMMIT, PAGE_EXECUTE_READWRITE);
#else
    return ::realloc(memArg, sizeArg);
#endif
}

GStandardAllocator::GStandardAllocator() : Lock(400)
{

    GMemUtil::Set(&Stats, 0, sizeof(GAllocatorStats));
    InitBlockTable();
    pBlockAllocator = 0;
    pSystemAllocator = 0;
}

// FUNCTION: 0x0041AAB0
void GStandardAllocator::InitBlockTable()
{

    SInt iVar, szVar;

    for (iVar = 0; iVar < Buddy_TableSpace * 2; iVar++)
    {
        BlockTable[iVar].Head.pPrev = &BlockTable[iVar].Head;
        BlockTable[iVar].Head.pNext = &BlockTable[iVar].Tail;
        BlockTable[iVar].Tail.pPrev = &BlockTable[iVar].Head;
        BlockTable[iVar].Tail.pNext = &BlockTable[iVar].Tail;

        BlockTable[iVar].BlockSize = 0;
    }

    for (iVar = Buddy_SmallTableIndex, szVar = 12; iVar <= Buddy_SmallTableMaxIndex; iVar++, szVar *= 2)
        BlockTable[iVar].BlockSize = szVar;
    for (iVar = Buddy_BigTableIndex, szVar = 16; iVar <= Buddy_BigTableMaxIndex; iVar++, szVar *= 2)
        BlockTable[iVar].BlockSize = szVar;
}

// FUNCTION: 0x0041AB20
bool GStandardAllocator::AllocBlock(UInt indexArg)
{
    if (!pBlockAllocator)
        pBlockAllocator = GMemory::GetBlockAllocator();

    void *memVar =
        pBlockAllocator->AllocAligned(BlockTable[indexArg].BlockSize * 2, Buddy_BlockAlign, Buddy_BlockAlign);

    GCOMPILER_ASSERT(sizeof(void *) >= sizeof(Header));

    if (memVar)
    {

        Header *memHeaderVar = (Header *)(((UByte *)memVar) + Buddy_BlockAlign - sizeof(Header));

        Node *firstVar = (Node *)memHeaderVar->GetNodePtr();
        Node *secondVar = firstVar->GetRightNode(BlockTable[indexArg].BlockSize);

        BlockTable[indexArg].Head.pNext->pPrev = secondVar;
        secondVar->pNext = BlockTable[indexArg].Head.pNext;

        secondVar->pPrev = firstVar;
        firstVar->pNext = secondVar;

        firstVar->pPrev = &BlockTable[indexArg].Head;
        BlockTable[indexArg].Head.pNext = firstVar;

        firstVar->SetValue((UInt8)indexArg, 0, 1);
        secondVar->SetValue((UInt8)indexArg, 0, 0);
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0041ABA0
void GStandardAllocator::FreeBlock(Node *nodeArg)
{

    pBlockAllocator->FreeAligned(((UByte *)nodeArg) - Buddy_BlockAlign);
}

// FUNCTION: 0x0041ABC0
void *GStandardAllocator::SystemAlloc(size_t sizeArg, size_t alignArg, size_t uextraArg)
{
    if (!pSystemAllocator)
        pSystemAllocator = GMemory::GetBlockAllocator();

    GCOMPILER_ASSERT(sizeof(void *) >= sizeof(Header));

    UByte *memVar = 0;

    if (alignArg != 0)
    {
        memVar = (UByte *)pSystemAllocator->AllocAligned(sizeArg, alignArg, uextraArg + sizeof(void *) * 2);
    }
    else
    {

        sizeArg += uextraArg;
        memVar = (UByte *)pSystemAllocator->Alloc(sizeArg + sizeof(void *) * 2);
    }

    if (!memVar)
        return 0;

    UByte *userVar = memVar + sizeof(void *) * 2;
    Header *headerVar = (Header *)(userVar - sizeof(Header));

    *((UPInt *)memVar) = sizeArg;

    headerVar->SetValue(Buddy_BigTableMaxIndex + 1, 1, 0);

    return userVar;
}

// FUNCTION: 0x0041AC30
void GStandardAllocator::SystemFree(void *memArg, bool alignedArg)
{
    memArg = ((UByte *)memArg) - sizeof(void *) * 2;

    if (!alignedArg)
        pSystemAllocator->Free(memArg);
    else
        pSystemAllocator->FreeAligned(memArg);
}

// FUNCTION: 0x0041AC60
void *GStandardAllocator::AllocImpl(UPInt usizeArg, UPInt alignArg, UPInt extraArg)
{
    void *retVar;
    UPInt sizeVar = usizeArg;

#ifdef GFC_MEMORY_TRACKSIZES
    extraArg += Tracksizes_Header;
#endif

    if (alignArg)
    {
        if (alignArg > 4096)
        {
#ifdef GFC_MEMORY_TRACKSIZES
            retVar = SystemAlloc(usizeArg, alignArg, extraArg);
            if (retVar)
            {
                GLock::Locker lockVar(&Lock);
                Stats.AllocSizeUsed += usizeArg + extraArg;
                Stats.AllocSize += usizeArg + extraArg - Tracksizes_Header;
                *((UPInt *)retVar) = usizeArg + extraArg - Tracksizes_Header;
                retVar = ((UByte *)retVar) + Tracksizes_Header;
                return retVar;
            }
            return 0;
#else
            return SystemAlloc(usizeArg, alignArg, extraArg);
#endif
        }

        GCOMPILER_ASSERT(sizeof(void *) >= sizeof(Header));
        if (alignArg < sizeof(void *))
            alignArg = sizeof(void *);
    }

    sizeVar += extraArg + alignArg;

    SPInt iVar, maxIndexVar;
#ifdef GFC_OS_PS2
    SPInt roundedIndexVar = (sizeVar + sizeof(Header) - 1) | 0x1F;
#else
    SPInt roundedIndexVar = (sizeVar + sizeof(Header) - 1) | ((sizeof(void *) > 4) ? 0x1F : 0xF);
#endif

#if (defined(GFC_CC_MSVC) && defined(GFC_OS_XBOX360))

    roundedIndexVar = 31 - (SInt)_CountLeadingZeros(roundedIndexVar);

#elif (defined(GFC_CC_MSVC) && defined(_M_IX86))

    // clang-format off
  GASM
  {
    bsr eax, roundedIndexVar
    mov roundedIndexVar, eax
  }
    // clang-format on

#else
    {
        SInt j, k;
        if (roundedIndexVar & 0xFFFF8000)
        {
            j = 31;
            k = 0x80000000;
        }
        else
        {
            j = 14;
            k = 0x4000;
        }

        do
        {
            if (roundedIndexVar & k)
            {
                roundedIndexVar = j;
                break;
            }
            k >>= 1;
            j--;
        } while (j >= 0);
    }
#endif

    roundedIndexVar -= 3;

    GLock::Locker lockVar(&Lock);

#ifdef GFC_MEMORY_TRACKSIZES
    Stats.AllocCount++;
#endif

    if (BlockTable[roundedIndexVar].GetAllocSize() >= SPInt(sizeVar))
    {
        maxIndexVar = Buddy_SmallTableMaxIndex;
        roundedIndexVar += Buddy_SmallTableIndex;
    }
    else
    {

        maxIndexVar = Buddy_BigTableMaxIndex;
        roundedIndexVar += Buddy_BigTableIndex;
    }

    for (iVar = roundedIndexVar; (BlockTable[iVar].Head.pNext == BlockTable[iVar].Tail.pNext) && (iVar <= maxIndexVar);
         iVar++)
        ;

    if (iVar > maxIndexVar)
    {

        if (roundedIndexVar > maxIndexVar)
        {

#ifdef GFC_MEMORY_TRACKSIZES
            retVar = SystemAlloc(usizeArg, alignArg, extraArg);
            if (retVar)
            {
                Stats.AllocSizeUsed += usizeArg + extraArg;
                Stats.AllocSize += usizeArg + extraArg - Tracksizes_Header;
                *((UPInt *)retVar) = usizeArg + extraArg - Tracksizes_Header;
                retVar = ((UByte *)retVar) + Tracksizes_Header;
                return retVar;
            }
            return 0;
#else
            return SystemAlloc(usizeArg, alignArg, extraArg);
#endif
        }

        iVar--;
        if (!AllocBlock(UInt(iVar)))
            return 0;
    }

    Node *pVar = BlockTable[iVar].Head.pNext;

    BlockTable[iVar].Head.pNext = pVar->pNext;
    pVar->pNext->pPrev = pVar->pPrev;

    while (iVar > roundedIndexVar)
    {
        iVar--;
        pVar->GetHeader()->SplitCount++;

        Node *qVar = pVar->GetRightNode(BlockTable[iVar].BlockSize);

        qVar->SetValue(UInt8(iVar), 0, 0);

        qVar->pNext = BlockTable[iVar].Head.pNext;
        BlockTable[iVar].Head.pNext->pPrev = qVar;
        qVar->pPrev = &BlockTable[iVar].Head;
        BlockTable[iVar].Head.pNext = qVar;
    }

    pVar->SetIndex_And_AllocatedFlag(UInt8(iVar), 1);
    retVar = pVar;

    if (alignArg)
    {

        UPInt closestAddrVar = UPInt(retVar) + extraArg;
        UPInt alignedDataAddrVar = (closestAddrVar + alignArg - 1) & ~(alignArg - 1);
        UPInt userAddrVar = alignedDataAddrVar - extraArg;

        UPInt offsetVar = userAddrVar - UPInt(retVar);

        if (offsetVar)
        {
            GASSERT(offsetVar >= sizeof(AlignHeader));
            AlignHeader *phVar = (AlignHeader *)(userAddrVar - sizeof(AlignHeader));
            phVar->SetAligned((UInt16)offsetVar);

            GASSERT(((UPInt(retVar) + offsetVar + extraArg) & (alignArg - 1)) == 0);
            retVar = (void *)userAddrVar;
        }
    }

#ifdef GFC_MEMORY_TRACKSIZES
    Stats.AllocSizeUsed += BlockTable[iVar].BlockSize;
    Stats.AllocSize += sizeVar - Tracksizes_Header;
    *((UPInt *)retVar) = sizeVar - Tracksizes_Header;
    retVar = ((UByte *)retVar) + Tracksizes_Header;
#endif

    return retVar;
}

// FUNCTION: 0x0041AED0
void GStandardAllocator::FreeImpl(void *memArg, bool alignedArg)
{

    if (!memArg)
        return;

#ifdef GFC_MEMORY_TRACKSIZES
    UPInt sizeFreedVar = *((UPInt *)(((UByte *)memArg) - Tracksizes_Header));
    memArg = (((UByte *)memArg) - Tracksizes_Header);
#endif

    AlignHeader *alignVar = ((AlignHeader *)memArg) - 1;
    UInt offsetVar = alignVar->GetOffset();
    memArg = ((UByte *)memArg) - offsetVar;

    Node *nodeVar = (Node *)memArg;
    UInt iVar = nodeVar->GetIndex();

    GLock::Locker lockVar(&Lock);

#ifdef GFC_MEMORY_TRACKSIZES
    Stats.FreeCount++;
    Stats.FreeSize += sizeFreedVar;

#ifdef GFC_BUILD_DEBUG
    memset(memArg, 0xFE, sizeFreedVar);
#endif
#endif

    if (iVar > Buddy_BigTableMaxIndex)
    {
#ifdef GFC_MEMORY_TRACKSIZES
        Stats.FreeSizeUsed += sizeFreedVar;
#endif
        SystemFree(memArg, alignedArg);
        return;
    }

#ifdef GFC_MEMORY_TRACKSIZES
    Stats.FreeSizeUsed += BlockTable[iVar].BlockSize;
#endif

    UInt maxIndexVar = (iVar & Buddy_TableSpace) + Buddy_TableSize - 1;
    SPInt sizeVar;
    Node *neighborVar;

    while (1)
    {
        sizeVar = BlockTable[iVar].BlockSize;
        neighborVar = nodeVar->IsRightNode() ? nodeVar->GetLeftNode(sizeVar) : nodeVar->GetRightNode(sizeVar);

        if ((iVar > maxIndexVar) || !neighborVar->IsFree_And_IndexIs(UInt8(iVar)))
            break;

        neighborVar->pPrev->pNext = neighborVar->pNext;
        neighborVar->pNext->pPrev = neighborVar->pPrev;

        if (neighborVar < nodeVar)
            nodeVar = neighborVar;
        iVar++;
        nodeVar->GetHeader()->SplitCount--;
    }

    if (iVar > maxIndexVar)
        FreeBlock(nodeVar);
    else
    {
        nodeVar->SetIndex_And_AllocatedFlag(UInt8(iVar), 0);

        nodeVar->pNext = BlockTable[iVar].Head.pNext;
        nodeVar->pPrev = &BlockTable[iVar].Head;
        BlockTable[iVar].Head.pNext->pPrev = nodeVar;
        BlockTable[iVar].Head.pNext = nodeVar;
    }
}

// FUNCTION: 0x0041B010
void *GStandardAllocator::Realloc(void *memArg, UPInt sizeArg)
{

#ifdef GFC_MEMORY_TRACKSIZES
    UPInt trackedSizeVar = 0;
    if (memArg)
        trackedSizeVar = *((UPInt *)(((UByte *)memArg) - Tracksizes_Header));

#endif

    if (sizeArg == 0)
    {
        Free(memArg);
        return 0;
    }

    UPInt oldSizeVar, copySizeVar;

    if (memArg)
    {
#ifdef GFC_MEMORY_TRACKSIZES
        void *lookupVar = (((UByte *)memArg) - Tracksizes_Header);
#else
        void *lookupVar = memArg;
#endif

#ifdef GFC_BUILD_DEBUG
        AlignHeader *palign = ((AlignHeader *)lookupVar) - 1;
        UInt offset = palign->GetOffset();
        if (offset)
        {
            GFC_DEBUG_WARNING(1, "GStandardAllocator::Realloc called on aligned block");
            return 0;
        }
#endif

        Node *nodeVar = (Node *)lookupVar;
        SInt indexVar = nodeVar->GetIndex();

        if (indexVar > Buddy_BigTableMaxIndex)
            oldSizeVar = *(((UPInt *)nodeVar) - 2);
        else
            oldSizeVar = BlockTable[indexVar].GetAllocSize();

#ifdef GFC_MEMORY_TRACKSIZES
        oldSizeVar -= Tracksizes_Header;
#endif
    }
    else
    {

        oldSizeVar = 0;
    }

    if (sizeArg <= oldSizeVar)
    {
        if (sizeArg > (oldSizeVar / 2))
        {
#ifdef GFC_MEMORY_TRACKSIZES
            GLock::Locker lockVar(&Lock);
            Stats.ReallocCount++;
            if (sizeArg > trackedSizeVar)
                Stats.AllocSize += sizeArg - trackedSizeVar;
            else
                Stats.FreeSize += trackedSizeVar - sizeArg;
            *((UPInt *)(((UByte *)memArg) - Tracksizes_Header)) += sizeArg - trackedSizeVar;
#endif

            return memArg;
        }

        copySizeVar = sizeArg;
    }
    else
    {
        copySizeVar = oldSizeVar;
    }

#ifdef GFC_MEMORY_TRACKSIZES
    {
        GLock::Locker lockVar(&Lock);
        Stats.ReallocCount++;
    }
#endif

    void *newMemVar = Alloc(sizeArg);
#ifdef GFC_BUILD_DEBUG
    memset(newMemVar, 0xAA, sizeArg);
#endif

    if (!newMemVar)
    {

        return (sizeArg <= oldSizeVar) ? memArg : 0;
    }

    GMemUtil::Copy(newMemVar, memArg, copySizeVar);
    if (oldSizeVar)
        Free(memArg);

    return newMemVar;
}

// FUNCTION: 0x0041B150
void *GStandardAllocator::Alloc(UPInt sizeArg)
{
    void *retVar = AllocImpl(sizeArg, 0, 0);
    GFC_DEBUG_WARNING1(retVar == 0, "GStandardAllocator::Alloc a block of size: %u has not been allocated", sizeArg);
    return retVar;
}
void GStandardAllocator::Free(void *memArg)
{
    FreeImpl(memArg, 0);
}
// FUNCTION: 0x0041B180
void *GStandardAllocator::AllocAligned(UPInt sizeArg, UPInt alignArg, UPInt extraArg)
{
    if (alignArg == 0)
        alignArg = sizeof(void *);

    GASSERT((extraArg & (sizeof(void *) - 1)) == 0);
    void *retVar = AllocImpl(sizeArg, alignArg, extraArg);
    GFC_DEBUG_WARNING1(retVar == 0,
                       "GStandardAllocator::AllocAligned a block of size: %u has "
                       "not been allocated",
                       sizeArg);
    return retVar;
}
void GStandardAllocator::FreeAligned(void *memArg)
{
    FreeImpl(memArg, 1);
}

class GDebugAllocator;
struct GAllocList;

static GAllocList *GFC_pAllocList = 0;
static GAllocator *GFC_pBaseAllocator = 0;

class CheckedStaticLock
{
  public:
    GLock Lock;
    bool Initialized;

    CheckedStaticLock()
    {
        Initialized = 1;
    }
    ~CheckedStaticLock()
    {
        Initialized = 0;
    }

    inline GLock *GetLock()
    {

        GASSERT(Initialized == 1);
        return &Lock;
    }
};

CheckedStaticLock AllocListLock;

struct GAllocList
{

    class AllocNode
    {
      public:
        union {
            AllocNode *pPrev;
            AllocNode *pLast;
        };
        union {
            AllocNode *pNext;
            AllocNode *pFirst;
        };

        void EmptyList()
        {
            pNext = pPrev = this;
        }

        bool IsEmpty() const
        {
            return (pPrev == this);
        }

        void AddToList(AllocNode *rootArg)
        {
            pNext = rootArg->pFirst;
            pPrev = rootArg;
            rootArg->pFirst->pPrev = this;
            rootArg->pFirst = this;
        }

        void RemoveNode()
        {
            pPrev->pNext = pNext;
            pNext->pPrev = pPrev;

            pNext = pPrev = 0;
        }
    };

    struct AllocInfo : public AllocNode
    {
        void *pBlock;
        UPInt Size;
        SInt BlockType;
        SInt Line;
        const char *pFilename;
        const char *pClassname;
    };

    enum
    {

        Alloc_HeadCanarySize = sizeof(void *),
        Alloc_TailCanarySize = sizeof(void *),

        Alloc_BaseHeadSize = Alloc_HeadCanarySize + sizeof(void *),
        Alloc_HeadSize = (Alloc_BaseHeadSize + (SYSTEMALIGNMENT - 1)) & ~(SYSTEMALIGNMENT - 1),

        Alloc_Overhead = Alloc_HeadSize + Alloc_TailCanarySize
    };

  private:
    AllocNode Allocations;

    AllocInfo *pFree;

    enum
    {
        BlockInfoCount = 256
    };
    struct AllocInfoBlock
    {
        AllocInfo Info[BlockInfoCount];
        AllocInfoBlock *pPrev;
    };

    AllocInfoBlock *pBlocks;

    AllocInfo *AllocInfoNode();

    void FreeInfoNode(AllocInfo *pnode);

    static void AllocList();
    static void FreeList();

    void AddBlock(UByte *pnew, UPInt size, int blocktype, const char *pfilename, int line, const char *pclassname);
    void RemoveBlock(UByte *pold, int blocktype);
    void DumpBlocks();

    static void AddCanary(UByte *offsetArg, UPInt sizeArg)
    {
        memset(offsetArg, 0xCC, sizeArg);
    }

    static bool VerifyCanary(UByte *offsetArg, UPInt sizeArg)
    {
        static UByte data[16] = {0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC,
                                 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC, 0xCC};
        GCOMPILER_ASSERT(Alloc_HeadCanarySize <= 16);
        GCOMPILER_ASSERT(Alloc_TailCanarySize <= 16);
        GASSERT(sizeArg <= 16);
        return (memcmp(offsetArg, data, sizeArg) == 0);
    }

  public:
    static void AddCanaries(UByte *offsetArg, UPInt blockSizeArg)
    {
        offsetArg += Alloc_HeadSize - Alloc_HeadCanarySize;
        AddCanary(offsetArg, Alloc_HeadCanarySize);
        AddCanary(offsetArg + blockSizeArg + Alloc_HeadCanarySize, Alloc_TailCanarySize);
    }

    static bool VerifyCanarys(UByte *poffset, AllocInfo *pinfo);

    static void *Add(void *newArg, UPInt sizeArg, int blocktypeArg, const char *filenameArg, int lineArg,
                     const char *classnameArg)
    {

        GLock::Locker lockVar(AllocListLock.GetLock());

        if (!GFC_pAllocList)
            AllocList();
        GFC_pAllocList->AddBlock((UByte *)newArg, sizeArg, blocktypeArg, filenameArg, lineArg, classnameArg);

        return ((UByte *)newArg) + Alloc_HeadSize;
    }

    static void *Remove(void *memArg, int blocktypeArg, const char *filenameArg, int lineArg, const char *classnameArg)
    {
        GUNUSED3(filenameArg, lineArg, classnameArg);

        UByte *oldMemVar = ((UByte *)memArg) - GAllocList::Alloc_HeadSize;

        GLock::Locker lockVar(AllocListLock.GetLock());
        if (GFC_pAllocList)
            GFC_pAllocList->RemoveBlock(oldMemVar, blocktypeArg);
        return oldMemVar;
    }

    static void *Update(AllocInfo *pold, void *pnew, UPInt size, int blocktype, const char *pfilename, int line,
                        const char *pclassname);

    static void Dump()
    {
        GLock::Locker lockVar(AllocListLock.GetLock());
        if (GFC_pAllocList)
            GFC_pAllocList->DumpBlocks();
    }
};

// FUNCTION: 0x0041B3A0
GAllocList::AllocInfo *GAllocList::AllocInfoNode()
{
    if (!pFree)
    {
        GAllocator *infoAllocatorVar = GMemory::GetBlockAllocator();
        AllocInfoBlock *blockVar = (GAllocList::AllocInfoBlock *)infoAllocatorVar->Alloc(sizeof(AllocInfoBlock));
        if (!blockVar)
        {

            return 0;
        }

        blockVar->pPrev = pBlocks;
        pBlocks = blockVar;

        for (UInt iVar = 0; iVar < BlockInfoCount; iVar++)
            FreeInfoNode(&pBlocks->Info[iVar]);
    }

    AllocInfo *nodeVar = pFree;
    pFree = (AllocInfo *)pFree->pNext;
    return nodeVar;
}

// FUNCTION: 0x0041B1B0
void GAllocList::FreeInfoNode(GAllocList::AllocInfo *nodeArg)
{
    nodeArg->pPrev = 0;
    nodeArg->pNext = pFree;
    pFree = nodeArg;
}

// FUNCTION: 0x0041B1D0
void GAllocList::AllocList()
{
    if (!GFC_pAllocList)
    {
        GAllocator *infoAllocatorVar = GMemory::GetBlockAllocator();

        GFC_pAllocList = (GAllocList *)infoAllocatorVar->Alloc(sizeof(GAllocList));
        GFC_pAllocList->Allocations.EmptyList();
        GFC_pAllocList->pFree = 0;
        GFC_pAllocList->pBlocks = 0;
    }
}

// FUNCTION: 0x0041B210
void GAllocList::FreeList()
{
    if (!GFC_pAllocList)
        return;

    GAllocator *infoAllocatorVar = GMemory::GetBlockAllocator();

    AllocInfoBlock *blockVar = GFC_pAllocList->pBlocks;
    while (blockVar)
    {
        AllocInfoBlock *prevVar = blockVar->pPrev;
        infoAllocatorVar->Free(blockVar);
        blockVar = prevVar;
    }
    GFC_pAllocList->pBlocks = 0;
    GFC_pAllocList->pFree = 0;

    infoAllocatorVar->Free(GFC_pAllocList);
    GFC_pAllocList = 0;
}

bool GAllocList::VerifyCanarys(UByte *offsetArg, AllocInfo *infoArg)
{
    offsetArg += Alloc_HeadSize - Alloc_HeadCanarySize;
    void *blockVar = (void *)(((UByte *)infoArg->pBlock) + GAllocList::Alloc_HeadSize);
    GUNUSED(blockVar);

    if (!VerifyCanary(offsetArg, Alloc_HeadCanarySize))
    {
        if (infoArg->pClassname)
        {
            GFC_DEBUG_MESSAGE6(infoArg->pFilename,
                               "%s(%d) : memory corruption at 0x%p before allocation "
                               "0x%p, %d bytes, class '%s'",
                               infoArg->pFilename, infoArg->Line, offsetArg, blockVar, infoArg->Size,
                               infoArg->pClassname);
        }
        else
        {
            GFC_DEBUG_MESSAGE5(infoArg->pFilename,
                               "%s(%d) : memory corruption at 0x%p before allocation 0x%p, %d bytes",
                               infoArg->pFilename, infoArg->Line, offsetArg, blockVar, infoArg->Size);
        }
        GFC_DEBUG_MESSAGE3(!infoArg->pFilename,
                           "Memory corruption at 0x%p before allocation in unknown "
                           "file 0x%p, %d bytes",
                           offsetArg, blockVar, infoArg->Size);

        return 0;
    }

    UByte *endOffsetVar = offsetArg + Alloc_HeadCanarySize + infoArg->Size;
    if (!VerifyCanary(endOffsetVar, Alloc_TailCanarySize))
    {
        if (infoArg->pClassname)
        {
            GFC_DEBUG_MESSAGE6(infoArg->pFilename,
                               "%s(%d) : memory corruption at 0x%p after allocation "
                               "0x%p, %d bytes, class '%s'",
                               infoArg->pFilename, infoArg->Line, endOffsetVar, blockVar, infoArg->Size,
                               infoArg->pClassname);
        }
        else
        {
            GFC_DEBUG_MESSAGE5(infoArg->pFilename, "%s(%d) : memory corruption at 0x%p after allocation 0x%p, %d bytes",
                               infoArg->pFilename, infoArg->Line, endOffsetVar, blockVar, infoArg->Size);
        }

        GFC_DEBUG_MESSAGE3(!infoArg->pFilename,
                           "Memory corruption at 0x%p after allocation in unknown "
                           "file 0x%p, %d bytes",
                           endOffsetVar, blockVar, infoArg->Size);

        return 0;
    }

    return 1;
}

// FUNCTION: 0x0041B400
void GAllocList::AddBlock(UByte *newArg, UPInt sizeArg, int blocktypeArg, const char *filenameArg, int lineArg,
                          const char *classnameArg)
{
    if (!newArg)
        return;

#ifdef GFC_BUILD_DEBUG

    memset(newArg + Alloc_HeadSize, 0xBB, sizeArg);
#endif

    if (!blocktypeArg)
    {
        *((AllocInfo **)newArg) = 0;
        return;
    }

    AddCanaries(newArg, sizeArg);

    AllocInfo *infoVar = AllocInfoNode();

    infoVar->pBlock = newArg;
    infoVar->Size = sizeArg;
    infoVar->BlockType = blocktypeArg;
    infoVar->Line = lineArg;
    infoVar->pFilename = filenameArg;
    infoVar->pClassname = classnameArg;
    infoVar->pNext = 0;

    *((AllocInfo **)newArg) = infoVar;

    infoVar->AddToList(&Allocations);
}

// FUNCTION: 0x0041B280
void GAllocList::RemoveBlock(UByte *oldMemArg, int blocktypeArg)
{
    GAllocList::AllocInfo *infoVar = *(GAllocList::AllocInfo **)(oldMemArg);

    if (!blocktypeArg || !infoVar)
        return;

    GASSERT(infoVar->pBlock == oldMemArg);

    GASSERT(VerifyCanarys(oldMemArg, infoVar));

    infoVar->RemoveNode();
    FreeInfoNode(infoVar);

    if (Allocations.IsEmpty())
        FreeList();
}

// FUNCTION: 0x0041B560 GAllocList::Add

// FUNCTION: 0x0041B5C0
void *GAllocList::Update(AllocInfo *infoArg, void *newMemArg, UPInt sizeArg, int blocktypeArg, const char *filenameArg,
                         int lineArg, const char *classnameArg)
{
    UByte *newVar = (UByte *)newMemArg;

    if (!blocktypeArg)
    {
        *((AllocInfo **)newVar) = 0;
        return newVar + Alloc_HeadSize;
    }

    if (!infoArg)
    {
        return Add(newVar, sizeArg, blocktypeArg, filenameArg, lineArg, classnameArg);
    }

    GASSERT(newVar != 0);

    GASSERT(*((AllocInfo **)newVar) == infoArg);

    infoArg->pBlock = newVar;
    infoArg->Size = sizeArg;

    AddCanaries(newVar, sizeArg);

    return newVar + Alloc_HeadSize;
}

void GAllocList::DumpBlocks()
{
    if (Allocations.IsEmpty())
        return;

    UPInt leakedBytesVar = 0;
    UPInt leakedAllocsVar = 0;

    GFC_DEBUG_ERROR(1, "Memory leaks detected!");

    AllocInfo *infoVar = (AllocInfo *)Allocations.pFirst;
    while (infoVar != &Allocations)
    {
        void *blockVar = (void *)(((UByte *)infoVar->pBlock) + GAllocList::Alloc_HeadSize);
        GUNUSED(blockVar);

        if (infoVar->pClassname)
        {
            GFC_DEBUG_MESSAGE5(infoVar->pFilename, "%s(%d) : 0x%p, %d bytes, class '%s'", infoVar->pFilename,
                               infoVar->Line, blockVar, infoVar->Size, infoVar->pClassname);
            GFC_DEBUG_MESSAGE2(!infoVar->pFilename, "Memory leak in unknown file: 0x%08X, %d bytes", blockVar,
                               infoVar->Size);
        }
        else
        {
            GFC_DEBUG_MESSAGE4(infoVar->pFilename, "%s(%d) : 0x%p, %d bytes", infoVar->pFilename, infoVar->Line,
                               blockVar, infoVar->Size);
            GFC_DEBUG_MESSAGE2(!infoVar->pFilename, "Memory leak in unknown file: 0x%08X, %d bytes", blockVar,
                               infoVar->Size);
        }
        leakedBytesVar += infoVar->Size;
        leakedAllocsVar++;
        infoVar = (AllocInfo *)infoVar->pNext;
    }

    GFC_DEBUG_ERROR2(1, "Total memory leaked: %d bytes in %d allocations", leakedBytesVar, leakedAllocsVar);
}

void *GDebugAllocator::Alloc(size_t sizeArg, int blocktypeArg, const char *filenameArg, int lineArg,
                             const char *classnameArg)
{
    if (!GFC_pBaseAllocator)
        GFC_pBaseAllocator = GMemory::GetAllocator();

    void *newMemVar = GFC_pBaseAllocator->Alloc(sizeArg + GAllocList::Alloc_Overhead);
    if (!newMemVar)
        return 0;
    return GAllocList::Add(newMemVar, sizeArg, blocktypeArg, filenameArg, lineArg, classnameArg);
}

void *GDebugAllocator::Realloc(void *memArg, size_t sizeArg, int blocktypeArg, const char *filenameArg, int lineArg,
                               const char *classnameArg)
{
    if (!GFC_pBaseAllocator)
        GFC_pBaseAllocator = GMemory::GetAllocator();

    if (!memArg)
    {
        void *newMemVar = GFC_pBaseAllocator->Alloc(sizeArg + GAllocList::Alloc_Overhead);
        return GAllocList::Add(newMemVar, sizeArg, blocktypeArg, filenameArg, lineArg, classnameArg);
    }
    if (sizeArg == 0)
    {
        void *oldMemVar = GAllocList::Remove(memArg, blocktypeArg, filenameArg, lineArg, classnameArg);
        GFC_pBaseAllocator->Free(oldMemVar);
        return 0;
    }

    UByte *oldMemVar = ((UByte *)memArg) - GAllocList::Alloc_HeadSize;
    GAllocList::AllocInfo *oldInfoVar = *(GAllocList::AllocInfo **)(oldMemVar);

    GASSERT(GAllocList::VerifyCanarys(oldMemVar, oldInfoVar));

    void *newMemVar = GFC_pBaseAllocator->Realloc(oldMemVar, sizeArg + GAllocList::Alloc_Overhead);
    if (!newMemVar)
        return 0;
    return GAllocList::Update(oldInfoVar, newMemVar, sizeArg, blocktypeArg, filenameArg, lineArg, classnameArg);
}

void GDebugAllocator::Free(void *memArg, int blocktypeArg, const char *filenameArg, int lineArg,
                           const char *classnameArg)
{
    if (!memArg)
        return;
    void *oldMemVar = GAllocList::Remove(memArg, blocktypeArg, filenameArg, lineArg, classnameArg);
    if (!GFC_pBaseAllocator)
        GFC_pBaseAllocator = GMemory::GetAllocator();
    GFC_pBaseAllocator->Free(oldMemVar);
}

void *GDebugAllocator::AllocAligned(size_t sizeArg, size_t alignArg, size_t extraArg, int blocktypeArg,
                                    const char *filenameArg, int lineArg, const char *classnameArg)
{
    if (!GFC_pBaseAllocator)
        GFC_pBaseAllocator = GMemory::GetAllocator();

    void *newMemVar = GFC_pBaseAllocator->AllocAligned(sizeArg + GAllocList::Alloc_TailCanarySize, alignArg,
                                                       extraArg + GAllocList::Alloc_HeadSize);
    if (!newMemVar)
        return 0;
    return GAllocList::Add(newMemVar, sizeArg, blocktypeArg, filenameArg, lineArg, classnameArg);
}

void GDebugAllocator::FreeAligned(void *memArg, int blocktypeArg, const char *filenameArg, int lineArg,
                                  const char *classnameArg)
{
    if (!memArg)
        return;
    void *oldMemVar = GAllocList::Remove(memArg, blocktypeArg, filenameArg, lineArg, classnameArg);
    if (!GFC_pBaseAllocator)
        GFC_pBaseAllocator = GMemory::GetAllocator();
    GFC_pBaseAllocator->FreeAligned(oldMemVar);
}

const GAllocatorStats *GDebugAllocator::GetStats() const
{
    if (!GFC_pBaseAllocator)
        GFC_pBaseAllocator = GMemory::GetAllocator();
    return GFC_pBaseAllocator->GetStats();
}

void GDebugAllocator::Dump()
{
    GAllocList::Dump();
}

// FUNCTION: 0x0041B360 GStandardAllocator::GetStats
