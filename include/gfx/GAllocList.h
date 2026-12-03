#ifndef INC_GALLOCLIST_H
#define INC_GALLOCLIST_H

#include "GTypes.h"
#include "GDebug.h"
#include "GCheckedStaticLock.h"
#include <string.h>

struct GAllocList;

extern GAllocList *GFC_pAllocList;
extern CheckedStaticLock AllocListLock;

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
    void RemoveBlock(UByte *pold, int blocktype);

    static void AddCanaries(UByte *offsetArg, UPInt blockSizeArg)
    {
        offsetArg += Alloc_HeadSize - Alloc_HeadCanarySize;
        AddCanary(offsetArg, Alloc_HeadCanarySize);
        AddCanary(offsetArg + blockSizeArg + Alloc_HeadCanarySize, Alloc_TailCanarySize);
    }

    static bool VerifyCanarys(UByte *poffset, AllocInfo *pinfo);

    static void *AddBlockLocked(void *newArg, UPInt sizeArg, int blocktypeArg, const char *filenameArg, int lineArg,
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

#endif
