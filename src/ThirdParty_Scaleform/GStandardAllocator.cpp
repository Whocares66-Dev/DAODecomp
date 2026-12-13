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
#include "gfx/GAllocator.h"
#include "gfx/GMemory.h"
#include "gfx/GFunctions.h"
#include "gfx/GCheckedStaticLock.h"
#include "gfx/GAllocList.h"
#define GFC_MEMORY_TRACKSIZES

// Align the payload while keeping its prefix inside the original allocation.
static inline UByte *AlignPayload(UByte *block, UPInt align, UPInt extra, UPInt prefix)
{
    const UPInt address = (UPInt(block + prefix) + align - 1) & ~(align - 1);
    return block + (address - extra - UPInt(block));
}

// FUNCTION: 0x0041A9E0
void *GAllocator::AllocAligned(UPInt size, UPInt align, UPInt extra)
{
    if (!align)
        align = sizeof(void *);
    const UPInt prefix = extra + sizeof(UInt16);
    UByte *block = static_cast<UByte *>(Alloc(size + prefix + align - 1));
    if (!block)
        return 0;
    UByte *result = AlignPayload(block, align, extra, prefix);
    const UInt16 offset = UInt16(result - block);
    memcpy(result - sizeof(offset), &offset, sizeof(offset));
    return result;
}

// FUNCTION: 0x0041AA30
void GAllocator::FreeAligned(void *pmemBlock)
{
    if (pmemBlock)
        Free(static_cast<UByte *>(pmemBlock) - *(static_cast<UInt16 *>(pmemBlock) - 1));
}

// FUNCTION: 0x0041B2F0
GStandardBlockAllocator::GStandardBlockAllocator()
{
    memset(&Stats, 0, sizeof(GAllocatorStats));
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

// FUNCTION: 0x0041B310
GStandardAllocator::GStandardAllocator() : Lock(400)
{
    memset(&Stats, 0, sizeof(Stats));
    InitBlockTable();
    pBlockAllocator = 0;
    pSystemAllocator = 0;
}

// FUNCTION: 0x0041B360 GStandardAllocator::GetStats

// FUNCTION: 0x0041B370 GStandardAllocator::`scalar deleting destructor'

// FUNCTION: 0x0041AAB0
void GStandardAllocator::InitBlockTable()
{
    SInt index, blockSize;

    for (index = 0; index < Buddy_TableSpace * 2; index++)
    {
        BlockTable[index].Head.pPrev = &BlockTable[index].Head;
        BlockTable[index].Head.pNext = &BlockTable[index].Tail;
        BlockTable[index].Tail.pPrev = &BlockTable[index].Head;
        BlockTable[index].Tail.pNext = &BlockTable[index].Tail;

        BlockTable[index].BlockSize = 0;
    }

    for (index = Buddy_SmallTableIndex, blockSize = 12; index <= Buddy_SmallTableMaxIndex; index++, blockSize *= 2)
        BlockTable[index].BlockSize = blockSize;
    for (index = Buddy_BigTableIndex, blockSize = 16; index <= Buddy_BigTableMaxIndex; index++, blockSize *= 2)
        BlockTable[index].BlockSize = blockSize;
}

// FUNCTION: 0x0041AB20
bool GStandardAllocator::AllocBlock(UInt index)
{
    if (!pBlockAllocator)
        pBlockAllocator = GMemory::GetBlockAllocator();

    void *memory = pBlockAllocator->AllocAligned(BlockTable[index].BlockSize * 2, Buddy_BlockAlign, Buddy_BlockAlign);

    GCOMPILER_ASSERT(sizeof(void *) >= sizeof(Header));

    if (memory)
    {
        void *firstBlock = static_cast<UByte *>(memory) + Buddy_BlockAlign;
        Node *first = static_cast<Node *>(firstBlock);
        Node *second = first->GetRightNode(BlockTable[index].BlockSize);

        Node &head = BlockTable[index].Head;
        head.pNext->pPrev = second;
        second->pNext = head.pNext;

        second->pPrev = first;
        first->pNext = second;

        first->pPrev = &head;
        head.pNext = first;

        first->SetValue(index, 0, 1);
        second->SetValue(index, 0, 0);
        return true;
    }
    return false;
}

// FUNCTION: 0x0041ABA0
void GStandardAllocator::FreeBlock(Node *nodeArg)
{
    pBlockAllocator->FreeAligned(nodeArg->GetLeftNode(Buddy_BlockAlign));
}

// FUNCTION: 0x0041ABC0
void *GStandardAllocator::SystemAlloc(size_t size, size_t alignment, size_t extra)
{
    if (!pSystemAllocator)
        pSystemAllocator = GMemory::GetBlockAllocator();

    GCOMPILER_ASSERT(sizeof(void *) >= sizeof(Header));

    void *storage;

    if (alignment != 0)
    {
        storage = pSystemAllocator->AllocAligned(size, alignment, extra + sizeof(SystemHeader));
    }
    else
    {
        size += extra;
        storage = pSystemAllocator->Alloc(size + sizeof(SystemHeader));
    }

    if (!storage)
        return 0;

    SystemHeader *prefix = static_cast<SystemHeader *>(storage);
    void *user = prefix + 1;
    prefix->Size = size;
    AlignHeader::Before(user)->HeaderVal.SetValue(Buddy_BigTableMaxIndex + 1, 1, 0);
    return user;
}

// FUNCTION: 0x0041AC30
void GStandardAllocator::SystemFree(void *memArg, bool alignedArg)
{
    memArg = static_cast<SystemHeader *>(memArg) - 1;

    if (!alignedArg)
        pSystemAllocator->Free(memArg);
    else
        pSystemAllocator->FreeAligned(memArg);
}

#ifdef GFC_MEMORY_TRACKSIZES
inline void *GStandardAllocator::TrackAllocation(void *block, UPInt size)
{
    const UPInt requested = size - Tracksizes_Header;
    Stats.AllocSize += requested;
    UPInt *header = static_cast<UPInt *>(block);
    *header = requested;
    return header + Tracksizes_Header / sizeof(UPInt);
}
#endif

// FUNCTION: 0x0041AC60
void *GStandardAllocator::AllocImpl(UPInt requestedSize, UPInt alignment, UPInt extra)
{
#ifdef GFC_MEMORY_TRACKSIZES
    extra += Tracksizes_Header;
#endif

    if (alignment)
    {
        if (alignment > 4096)
        {
#ifdef GFC_MEMORY_TRACKSIZES
            void *allocation = SystemAlloc(requestedSize, alignment, extra);
            if (allocation)
            {
                GLock::Locker guard(&Lock);
                Stats.AllocSizeUsed += requestedSize + extra;
                return TrackAllocation(allocation, requestedSize + extra);
            }
            return 0;
#else
            return SystemAlloc(requestedSize, alignment, extra);
#endif
        }

        GCOMPILER_ASSERT(sizeof(void *) >= sizeof(Header));
        if (alignment < sizeof(void *))
            alignment = sizeof(void *);
    }

    const UPInt totalSize = requestedSize + extra + alignment;

#ifdef GFC_OS_PS2
    SPInt roundedIndexVar = (totalSize + sizeof(Header) - 1) | 0x1F;
#else
    SPInt roundedIndexVar = (totalSize + sizeof(Header) - 1) | ((sizeof(void *) > 4) ? 0x1F : 0xF);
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

    GLock::Locker guard(&Lock);

#ifdef GFC_MEMORY_TRACKSIZES
    Stats.AllocCount++;
#endif

    SPInt maxIndex;
    if (BlockTable[roundedIndexVar].GetAllocSize() >= SPInt(totalSize))
    {
        maxIndex = Buddy_SmallTableMaxIndex;
        roundedIndexVar += Buddy_SmallTableIndex;
    }
    else
    {
        maxIndex = Buddy_BigTableMaxIndex;
        roundedIndexVar += Buddy_BigTableIndex;
    }

    // Find the smallest available block in the selected size class.
    SPInt index = roundedIndexVar;
    while (BlockTable[index].Head.pNext == BlockTable[index].Tail.pNext && index <= maxIndex)
        ++index;

    if (index > maxIndex)
    {
        if (roundedIndexVar > maxIndex)
        {
#ifdef GFC_MEMORY_TRACKSIZES
            void *allocation = SystemAlloc(requestedSize, alignment, extra);
            if (allocation)
            {
                Stats.AllocSizeUsed += requestedSize + extra;
                return TrackAllocation(allocation, requestedSize + extra);
            }
            return 0;
#else
            return SystemAlloc(requestedSize, alignment, extra);
#endif
        }

        index--;
        if (!AllocBlock(index))
            return 0;
    }

    Node *block = BlockTable[index].Head.pNext;

    BlockTable[index].Head.pNext = block->pNext;
    block->pNext->pPrev = block->pPrev;

    // Keep the left half and return the right half to the free list at each split.
    while (index > roundedIndexVar)
    {
        index--;
        block->GetHeader()->SplitCount++;

        Node *sibling = block->GetRightNode(BlockTable[index].BlockSize);
        sibling->SetValue(index, 0, 0);

        sibling->pNext = BlockTable[index].Head.pNext;
        BlockTable[index].Head.pNext->pPrev = sibling;
        sibling->pPrev = &BlockTable[index].Head;
        BlockTable[index].Head.pNext = sibling;
    }

    block->SetIndex_And_AllocatedFlag(index, 1);
    void *allocation = block;

    if (alignment)
    {
        UByte *base = static_cast<UByte *>(allocation);
        UByte *aligned = AlignPayload(base, alignment, extra, extra);
        const UPInt offset = aligned - base;
        if (offset)
        {
            GASSERT(offset >= sizeof(AlignHeader));
            AlignHeader::Before(aligned)->SetAligned(offset);
            allocation = aligned;
            GASSERT((UPInt(aligned + extra) & (alignment - 1)) == 0);
        }
    }

#ifdef GFC_MEMORY_TRACKSIZES
    Stats.AllocSizeUsed += BlockTable[index].BlockSize;
    allocation = TrackAllocation(allocation, totalSize);
#endif

    return allocation;
}

// FUNCTION: 0x0041AED0
void GStandardAllocator::FreeImpl(void *memArg, bool alignedArg)
{
    if (!memArg)
        return;

#ifdef GFC_MEMORY_TRACKSIZES
    UPInt *user = static_cast<UPInt *>(memArg);
    const UPInt releasedSize = *(user - Tracksizes_Header / sizeof(UPInt));
    memArg = user - Tracksizes_Header / sizeof(UPInt);
#endif

    AlignHeader *alignment = AlignHeader::Before(memArg);
    UInt offset = alignment->GetOffset();
    memArg = static_cast<UByte *>(memArg) - offset;

    Node *block = static_cast<Node *>(memArg);
    UInt index = block->GetIndex();

    GLock::Locker guard(&Lock);

#ifdef GFC_MEMORY_TRACKSIZES
    Stats.FreeCount++;
    Stats.FreeSize += releasedSize;

#ifdef GFC_BUILD_DEBUG
    memset(memArg, 0xFE, releasedSize);
#endif
#endif

    if (index > Buddy_BigTableMaxIndex)
    {
#ifdef GFC_MEMORY_TRACKSIZES
        Stats.FreeSizeUsed += releasedSize;
#endif
        SystemFree(memArg, alignedArg);
        return;
    }

#ifdef GFC_MEMORY_TRACKSIZES
    Stats.FreeSizeUsed += BlockTable[index].BlockSize;
#endif

    // Coalesce free siblings only within the current size class.
    const UInt maxIndex = (index & Buddy_TableSpace) + Buddy_TableSize - 1;
    for (;;)
    {
        const SPInt blockSize = BlockTable[index].BlockSize;
        Node *sibling = block->IsRightNode() ? block->GetLeftNode(blockSize) : block->GetRightNode(blockSize);

        if ((index > maxIndex) || !sibling->IsFree_And_IndexIs(index))
            break;

        sibling->pPrev->pNext = sibling->pNext;
        sibling->pNext->pPrev = sibling->pPrev;

        if (sibling < block)
            block = sibling;
        index++;
        block->GetHeader()->SplitCount--;
    }

    if (index > maxIndex)
        FreeBlock(block);
    else
    {
        block->SetIndex_And_AllocatedFlag(index, 0);

        Node &head = BlockTable[index].Head;
        block->pNext = head.pNext;
        block->pPrev = &head;
        head.pNext->pPrev = block;
        head.pNext = block;
    }
}

// FUNCTION: 0x0041B010
void *GStandardAllocator::Realloc(void *memArg, UPInt sizeArg)
{

#ifdef GFC_MEMORY_TRACKSIZES
    UPInt *user = static_cast<UPInt *>(memArg);
    UPInt trackedSize = 0;
    if (memArg)
        trackedSize = *(user - Tracksizes_Header / sizeof(UPInt));

#endif

    if (sizeArg == 0)
    {
        Free(memArg);
        return 0;
    }

    UPInt oldSize, copySize;

    if (memArg)
    {
#ifdef GFC_MEMORY_TRACKSIZES
        void *block = user - Tracksizes_Header / sizeof(UPInt);
#else
        void *block = memArg;
#endif

        AlignHeader *alignment = AlignHeader::Before(block);
#ifdef GFC_BUILD_DEBUG
        UInt offset = alignment->GetOffset();
        if (offset)
        {
            GFC_DEBUG_WARNING(1, "GStandardAllocator::Realloc called on aligned block");
            return 0;
        }
#endif

        const SInt index = alignment->HeaderVal.GetIndex();

        if (index > Buddy_BigTableMaxIndex)
            oldSize = (static_cast<SystemHeader *>(block) - 1)->Size;
        else
            oldSize = BlockTable[index].GetAllocSize();

#ifdef GFC_MEMORY_TRACKSIZES
        oldSize -= Tracksizes_Header;
#endif
    }
    else
    {
        oldSize = 0;
    }

    if (sizeArg <= oldSize)
    {
        if (sizeArg > (oldSize / 2))
        {
#ifdef GFC_MEMORY_TRACKSIZES
            GLock::Locker guard(&Lock);
            Stats.ReallocCount++;
            if (sizeArg > trackedSize)
                Stats.AllocSize += sizeArg - trackedSize;
            else
                Stats.FreeSize += trackedSize - sizeArg;
            *(user - Tracksizes_Header / sizeof(UPInt)) += sizeArg - trackedSize;
#endif

            return memArg;
        }

        copySize = sizeArg;
    }
    else
    {
        copySize = oldSize;
    }

#ifdef GFC_MEMORY_TRACKSIZES
    {
        GLock::Locker guard(&Lock);
        Stats.ReallocCount++;
    }
#endif

    void *newMemory = Alloc(sizeArg);
#ifdef GFC_BUILD_DEBUG
    memset(newMemory, 0xAA, sizeArg);
#endif

    if (!newMemory)
    {
        return (sizeArg <= oldSize) ? memArg : 0;
    }

    GMemUtil::Copy(newMemory, memArg, copySize);
    if (oldSize)
        Free(memArg);

    return newMemory;
}

// FUNCTION: 0x0041B150
void *GStandardAllocator::Alloc(UPInt sizeArg)
{
    void *retVar = AllocImpl(sizeArg, 0, 0);
    GFC_DEBUG_WARNING1(retVar == 0, "GStandardAllocator::Alloc a block of size: %u has not been allocated", sizeArg);
    return retVar;
}

// FUNCTION: 0x0041B170
void GStandardAllocator::Free(void *memArg)
{
    FreeImpl(memArg, false);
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

GAllocList *GFC_pAllocList = 0;

GAllocator *g_pGDebugSysAlloc = 0;

// FUNCTION: 0x00ACE3F0 `dynamic initializer for 'AllocListLock''
// FUNCTION: 0x00AD5310 `dynamic atexit destructor for 'AllocListLock''
CheckedStaticLock AllocListLock;

// FUNCTION: 0x0041B1A0
void GStandardAllocator::FreeAligned(void *memArg)
{
    FreeImpl(memArg, true);
}

// FUNCTION: 0x0041B3A0
GAllocList::AllocInfo *GAllocList::AllocInfoNode()
{
    if (!pFree)
    {
        GAllocator *allocator = GMemory::GetBlockAllocator();
        AllocInfoBlock *block = static_cast<AllocInfoBlock *>(allocator->Alloc(sizeof(AllocInfoBlock)));
        if (!block)
        {
            return 0;
        }

        block->pPrev = pBlocks;
        pBlocks = block;

        for (UInt index = 0; index < BlockInfoCount; index++)
            FreeInfoNode(&pBlocks->Info[index]);
    }

    AllocInfo *node = pFree;
    pFree = static_cast<AllocInfo *>(pFree->pNext);
    return node;
}

// Each debug allocation starts with the pointer to its tracking record.
static inline GAllocList::AllocInfo *&BlockInfo(void *block)
{
    return *static_cast<GAllocList::AllocInfo **>(block);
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
        BlockInfo(newArg) = 0;
        return;
    }

    AddCanaries(newArg, sizeArg);

    AllocInfo *info = AllocInfoNode();

    info->pBlock = newArg;
    info->Size = sizeArg;
    info->BlockType = blocktypeArg;
    info->Line = lineArg;
    info->pFilename = filenameArg;
    info->pClassname = classnameArg;
    info->pNext = 0;

    BlockInfo(newArg) = info;

    info->AddToList(&Allocations);
}

// FUNCTION: 0x0041B480
void GDebugAllocator::Free(char *ptr, int blockType, const char *filename, int line, const char *className)
{
    if (ptr)
    {
        void *block = GAllocList::Remove(ptr, blockType, filename, line, className);
        if (!g_pGDebugSysAlloc)
            g_pGDebugSysAlloc = GMemory::GetAllocator();
        g_pGDebugSysAlloc->Free(block);
    }
}

// FUNCTION: 0x0041B4E0
void GDebugAllocator::FreeAligned(char *ptr, int blockType, const char *filename, int line, const char *className)
{
    if (ptr)
    {
        void *block = GAllocList::Remove(ptr, blockType, filename, line, className);
        if (!g_pGDebugSysAlloc)
            g_pGDebugSysAlloc = GMemory::GetAllocator();
        g_pGDebugSysAlloc->FreeAligned(block);
    }
}

// FUNCTION: 0x0041B540
void GDebugAllocator::Dump()
{
    GAllocList::Dump();
}

// FUNCTION: 0x0041B560
void *GAllocList::AddBlockLocked(void *newArg, UPInt sizeArg, int blocktypeArg, const char *filenameArg, int lineArg,
                                 const char *classnameArg)
{
    GLock::Locker lockVar(AllocListLock.GetLock());

    if (!GFC_pAllocList)
        AllocList();
    UByte *block = static_cast<UByte *>(newArg);
    GFC_pAllocList->AddBlock(block, sizeArg, blocktypeArg, filenameArg, lineArg, classnameArg);

    return block + Alloc_HeadSize;
}

// FUNCTION: 0x0041B5C0
void *GAllocList::Update(AllocInfo *infoArg, void *newMemArg, UPInt sizeArg, int blocktypeArg, const char *filenameArg,
                         int lineArg, const char *classnameArg)
{
    UByte *block = static_cast<UByte *>(newMemArg);

    if (!blocktypeArg)
    {
        BlockInfo(block) = 0;
        return block + Alloc_HeadSize;
    }

    if (!infoArg)
    {
        return AddBlockLocked(block, sizeArg, blocktypeArg, filenameArg, lineArg, classnameArg);
    }

    GASSERT(block != 0);

    GASSERT(BlockInfo(block) == infoArg);

    infoArg->pBlock = block;
    infoArg->Size = sizeArg;

    AddCanaries(block, sizeArg);

    return block + Alloc_HeadSize;
}

// FUNCTION: 0x0041B620
void *GDebugAllocator::Alloc(UPInt size, int blockType, const char *filename, int line, const char *className)
{
    if (!g_pGDebugSysAlloc)
        g_pGDebugSysAlloc = GMemory::GetAllocator();
    void *record = g_pGDebugSysAlloc->Alloc(size + GAllocList::Alloc_Overhead);
    if (!record)
        return 0;
    return GAllocList::AddBlockLocked(record, size, blockType, filename, line, className);
}

// FUNCTION: 0x0041B670
void *GDebugAllocator::Realloc(void *ptr, UPInt size, int blockType, const char *filename, int line,
                               const char *className)
{
    if (!g_pGDebugSysAlloc)
        g_pGDebugSysAlloc = GMemory::GetAllocator();
    if (!ptr)
    {
        void *result = g_pGDebugSysAlloc->Alloc(size + GAllocList::Alloc_Overhead);
        return GAllocList::AddBlockLocked(result, size, blockType, filename, line, className);
    }
    if (!size)
    {
        void *base = GAllocList::Remove(ptr, blockType, filename, line, className);
        g_pGDebugSysAlloc->Free(base);
        return 0;
    }
    void *block = GAllocList::AllocationBase(ptr);
    GAllocList::AllocInfo *old = BlockInfo(block);
    void *result = g_pGDebugSysAlloc->Realloc(block, size + GAllocList::Alloc_Overhead);
    if (!result)
        return 0;
    return GAllocList::Update(old, result, size, blockType, filename, line, className);
}

// FUNCTION: 0x0041B750
void *GDebugAllocator::AllocAligned(UPInt size, UPInt align, UPInt extra, int blockType, const char *filename, int line,
                                    const char *className)
{
    if (g_pGDebugSysAlloc == 0)
        g_pGDebugSysAlloc = GMemory::GetAllocator();
    void *record = g_pGDebugSysAlloc->AllocAligned(size + GAllocList::Alloc_TailCanarySize, align,
                                                   extra + GAllocList::Alloc_HeadSize);
    if (record == 0)
        return record;
    return GAllocList::AddBlockLocked(record, size, blockType, filename, line, className);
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

        GAllocList *list = static_cast<GAllocList *>(infoAllocatorVar->Alloc(sizeof(GAllocList)));
        GFC_pAllocList = list;
        list->Allocations.EmptyList();
        list->pFree = 0;
        list->pBlocks = 0;
    }
}

// FUNCTION: 0x0041B210
void GAllocList::FreeList()
{
    if (!GFC_pAllocList)
        return;

    GAllocator *infoAllocatorVar = GMemory::GetBlockAllocator();

    GAllocList *list = GFC_pAllocList;
    AllocInfoBlock *blockVar = list->pBlocks;
    if (blockVar)
    {
        do
        {
            AllocInfoBlock *prevVar = blockVar->pPrev;
            infoAllocatorVar->Free(blockVar);
            blockVar = prevVar;
        } while (blockVar);
        list = GFC_pAllocList;
    }
    list->pBlocks = 0;
    list->pFree = 0;

    infoAllocatorVar->Free(list);
    GFC_pAllocList = 0;
}

bool GAllocList::VerifyCanarys(UByte *offsetArg, AllocInfo *infoArg)
{
    offsetArg += Alloc_HeadSize - Alloc_HeadCanarySize;
    void *blockVar = infoArg->pBlock + Alloc_HeadSize;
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

// FUNCTION: 0x0041B280
void GAllocList::RemoveBlock(UByte *oldMemArg, int blocktypeArg)
{
    GAllocList::AllocInfo *info = BlockInfo(oldMemArg);

    if (!blocktypeArg || !info)
        return;

    GASSERT(info->pBlock == oldMemArg);

    GASSERT(VerifyCanarys(oldMemArg, info));

    info->RemoveNode();
    FreeInfoNode(info);

    if (Allocations.IsEmpty())
        FreeList();
}

// FUNCTION: 0x0041B2D0
const GAllocatorStats *GDebugAllocator::GetStats() const
{
    if (!g_pGDebugSysAlloc)
        g_pGDebugSysAlloc = GMemory::GetAllocator();
    return g_pGDebugSysAlloc->GetStats();
}

void GAllocList::DumpBlocks()
{
    if (Allocations.IsEmpty())
        return;

    UPInt leakedBytesVar = 0;
    UPInt leakedAllocsVar = 0;

    GFC_DEBUG_ERROR(1, "Memory leaks detected!");

    for (AllocNode *node = Allocations.pFirst; node != &Allocations; node = node->pNext)
    {
        AllocInfo *infoVar = static_cast<AllocInfo *>(node);
        void *blockVar = infoVar->pBlock + Alloc_HeadSize;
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
    }

    GFC_DEBUG_ERROR2(1, "Total memory leaked: %d bytes in %d allocations", leakedBytesVar, leakedAllocsVar);
}
