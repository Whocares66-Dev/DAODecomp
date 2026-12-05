// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFile.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GRenderer.h"
#include "gfx/GTessellator.h"
#include "gfx/GStroker.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxDisplayContext.h"
#include <float.h>
#include <stdlib.h>
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxScale9Grid.h"
#ifdef GFC_BUILD_DEBUG

#endif
#ifdef GFX_SHAPE_MEM_TRACKING
UInt GFx_MT_SwfGeomMem = 0;
UInt GFx_MT_PathsCount = 0;
UInt GFx_MT_GeomMem = 0;
UInt GFx_MT_ShapesCount = 0;
#endif

// FUNCTION: 0x00944590
void GFxShapeBase::vf13_00944590(const GFxFillStyle **pfillStylesArg, UInt *fillStylesNumArg,
                                 const GFxLineStyle **plineStylesArg, UInt *lineStylesNumArg) const
{
    *pfillStylesArg = NULL;
    *fillStylesNumArg = 0;
    *plineStylesArg = NULL;
    *lineStylesNumArg = 0;
}

// FUNCTION: 0x009445C0
void GFxShapeBase::vf12_009445C0(GFxDisplayParams *paramsArg) const
{
    paramsArg->pFillStyles = NULL;
    paramsArg->pLineStyles = NULL;
    paramsArg->FillStylesNum = 0;
    paramsArg->LineStylesNum = 0;
}

// FUNCTION: 0x00944860
GFxPathAllocator::GFxPathAllocator(UInt ageSizeArg)
    : pFirstPage(0), pLastPage(0), FreeBytes(0), DefaultPageSize((UInt16)ageSizeArg)
{
}

// FUNCTION: 0x009448A0
UByte *GFxPathAllocator::AllocMemoryBlock(UInt32 sizeForCurrentPageArg, UInt32 sizeInNewPageArg)
{
    UInt sizeVar = sizeInNewPageArg;
    UInt freeBytesVar = FreeBytes;
    if (pLastPage == NULL || FreeBytes < sizeForCurrentPageArg)
    {
        UInt ageSizeVar = DefaultPageSize;
        Page *newPageVar;
        if (sizeVar > ageSizeVar)
        {
            ageSizeVar = sizeVar;
        }
        freeBytesVar = ageSizeVar;
        newPageVar = (Page *)GALLOC(sizeof(Page) + ageSizeVar);
#ifdef GFC_BUILD_DEBUG
        memset(newPageVar, 0xba, sizeof(Page) + ageSizeVar);
#endif
        newPageVar->pNext = NULL;
        newPageVar->PageSize = ageSizeVar;
        if (pLastPage)
        {
            pLastPage->pNext = newPageVar;

            pLastPage->PageSize = pLastPage->PageSize - FreeBytes;
        }
        pLastPage = newPageVar;
        if (!pFirstPage)
            pFirstPage = newPageVar;
    }
    else
    {
        sizeVar = sizeForCurrentPageArg;
    }

    UByte *trVar = pLastPage->GetBufferPtr(freeBytesVar);
#ifdef GFC_BUILD_DEBUG
    memset(trVar, 0xcc, sizeVar);
#endif
    FreeBytes = (UInt16)(freeBytesVar - sizeVar);

    return trVar;
}

// FUNCTION: 0x00944920
bool GFxPathAllocator::ReallocLastBlock(UByte *trArg, UInt32 oldSizeArg, UInt32 newSizeArg)
{
    GASSERT(newSizeArg <= oldSizeArg);
    if (newSizeArg < oldSizeArg && pLastPage && IsInPage(pLastPage, trArg))
    {
        UPInt offVar = trArg - pLastPage->GetBufferPtr();
        if (pLastPage->PageSize - (offVar + oldSizeArg) == FreeBytes)
        {
            UPInt newFreeBytesVar = pLastPage->PageSize - (offVar + newSizeArg);
            if (newFreeBytesVar < 65536)
                FreeBytes = UInt16(newFreeBytesVar);
        }
    }
    return false;
}

// FUNCTION: 0x00944980
void GFxPathAllocator::SetDefaultPageSize(UInt dpsArg)
{
    if (pFirstPage == NULL)
    {
        GASSERT(dpsArg < 65536);
        DefaultPageSize = (UInt16)dpsArg;
    }
}

// FUNCTION: 0x009449A0
void GFxPathPacker::Reset()
{
    Fill0 = Fill1 = Line = 0;
    Ax = Ay = Ex = Ey = 0;
    EdgesIndex = 0;
    CurvesNum = 0;
    LinesNum = 0;
    EdgesNumBits = 0;
    NewShape = 0;
}

// FUNCTION: 0x00944A00
static UInt GFx_ReadUInt(const UByte *pArg, UInt szArg)
{
    UInt resVar = 0;
    for (UInt iVar = 0, shiftVar = 0; iVar < szArg; ++iVar, shiftVar += 8)
    {
        resVar |= ((UInt)pArg[iVar]) << shiftVar;
    }
    return resVar;
}

// The two helpers above are used by the set-aside bodies below; these two
// callers keep them compiled (as separate functions, as in the exe) until those
// return.

// FUNCTION: 0x00945A50
UInt GFxSwfPathData::GetMemorySize(const UByte *pathsArg)
{
    UInt offsetVar = 0;
#ifdef GFC_BUILD_DEBUG
    offsetVar += 4;
#endif
    UByte athFlagsVar = pathsArg[offsetVar];
    ++offsetVar;
    UInt memSizeInBytesVar =
        ((athFlagsVar & GFxSwfPathData::Mask_NumBytesInMemCnt) >> GFxSwfPathData::Shift_NumBytesInMemCnt) + 1;
    const UByte *memSizeVar = pathsArg + offsetVar;
    UInt memSizePtrVar = GFx_ReadUInt(memSizeVar, memSizeInBytesVar);
    return memSizePtrVar;
}

// FUNCTION: 0x00945A70
void GFxSwfPathData::GetShapeAndPathCounts(const UByte *pathsArg, UInt *shapesCntArg, UInt *pathsCntArg)
{
    UInt offsetVar = 0;
#ifdef GFC_BUILD_DEBUG
    offsetVar += 4;
#endif
    UByte athFlagsVar = pathsArg[offsetVar];
    ++offsetVar;
    UInt memSizeInBytesVar =
        ((athFlagsVar & GFxSwfPathData::Mask_NumBytesInMemCnt) >> GFxSwfPathData::Shift_NumBytesInMemCnt) + 1;
    UInt geomCntInBytesVar =
        ((athFlagsVar & GFxSwfPathData::Mask_NumBytesInGeomCnt) >> GFxSwfPathData::Shift_NumBytesInGeomCnt) + 1;
    const UByte *memSizeVar = pathsArg + offsetVar;
    UInt memSizePtrVar = GFx_ReadUInt(memSizeVar, memSizeInBytesVar);
    const UByte *cntsVar = pathsArg + memSizePtrVar - 2 * geomCntInBytesVar;
    if (shapesCntArg)
        *shapesCntArg = GFx_ReadUInt(cntsVar, geomCntInBytesVar);
    cntsVar += geomCntInBytesVar;
    if (pathsCntArg)
        *pathsCntArg = GFx_ReadUInt(cntsVar, geomCntInBytesVar);
}

// FUNCTION: 0x00945AF0
void GFxPathData::EdgesIterator::GetEdge(Edge *edgeArg, bool doLines2CurveConvArg)
{
    if (EdgeIndex < EdgesCount)
    {
        SInt32 cxVar, cyVar, axVar, ayVar;
        bool curveVar = false;
        if (pVertices16)
        {
            if (CurEdgesInfoMask > 0x8000)
            {
                CurEdgesInfo = *pVertices16++;
                CurEdgesInfoMask = 1;
            }
            if (CurEdgesInfo & CurEdgesInfoMask)
            {
                cxVar = *pVertices16++;
                cyVar = *pVertices16++;
                axVar = *pVertices16++;
                ayVar = *pVertices16++;
                curveVar = true;
            }
            else
            {
                cxVar = axVar = *pVertices16++;
                cyVar = ayVar = *pVertices16++;
            }
        }
        else
        {
            GASSERT(pVertices32);

            if ((CurEdgesInfoMask & 0xFFFFFFFFu) == 0)
            {
                CurEdgesInfo = *pVertices32++;
                CurEdgesInfoMask = 1;
            }
            if (CurEdgesInfo & CurEdgesInfoMask)
            {
                cxVar = *pVertices32++;
                cyVar = *pVertices32++;
                axVar = *pVertices32++;
                ayVar = *pVertices32++;
                curveVar = true;
            }
            else
            {
                cxVar = axVar = *pVertices32++;
                cyVar = ayVar = *pVertices32++;
            }
        }
        if (curveVar)
        {
            edgeArg->Cx = (cxVar + MoveX) * Sfactor;
            edgeArg->Cy = (cyVar + MoveY) * Sfactor;
            edgeArg->Ax = (axVar + cxVar + MoveX) * Sfactor;
            edgeArg->Ay = (ayVar + cyVar + MoveY) * Sfactor;
            edgeArg->Curve = 1;
            MoveX += cxVar + axVar;
            MoveY += cyVar + ayVar;
        }
        else
        {
            edgeArg->Ax = (axVar + MoveX) * Sfactor;
            edgeArg->Ay = (ayVar + MoveY) * Sfactor;
            if (doLines2CurveConvArg)
            {
                edgeArg->Cx = (axVar * 0.5f + MoveX) * Sfactor;
                edgeArg->Cy = (ayVar * 0.5f + MoveY) * Sfactor;
                edgeArg->Curve = 1;
            }
            else
                edgeArg->Curve = 0;
            MoveX += axVar;
            MoveY += ayVar;
        }
        ++EdgeIndex;
        CurEdgesInfoMask <<= 1;
    }
}

// FUNCTION: 0x00945CE0
void GFxPathData::EdgesIterator::GetPlainEdge(PlainEdge *edgeArg)
{
    if (EdgeIndex < EdgesCount)
    {
        SInt32 *pVar = edgeArg->Data;
        if (pVertices16)
        {
            if (CurEdgesInfoMask > 0x8000)
            {
                CurEdgesInfo = *pVertices16++;
                CurEdgesInfoMask = 1;
            }
            if (CurEdgesInfo & CurEdgesInfoMask)
            {
                *pVar++ = *pVertices16++;
                *pVar++ = *pVertices16++;
                *pVar++ = *pVertices16++;
                *pVar++ = *pVertices16++;
            }
            else
            {
                *pVar++ = *pVertices16++;
                *pVar++ = *pVertices16++;
            }
        }
        else
        {
            GASSERT(pVertices32);

            if ((CurEdgesInfoMask & 0xFFFFFFFFu) == 0)
            {
                CurEdgesInfo = *pVertices32++;
                CurEdgesInfoMask = 1;
            }
            if (CurEdgesInfo & CurEdgesInfoMask)
            {
                *pVar++ = *pVertices32++;
                *pVar++ = *pVertices32++;
                *pVar++ = *pVertices32++;
                *pVar++ = *pVertices32++;
            }
            else
            {
                *pVar++ = *pVertices32++;
                *pVar++ = *pVertices32++;
            }
        }
        ++EdgeIndex;
        CurEdgesInfoMask <<= 1;
        edgeArg->Size = (UInt)(pVar - edgeArg->Data);
    }
}

// From src/ThirdParty_Scaleform/0x00945E10_FUN_00945E10.cpp
// FUNCTION: 0x00945E10
GFxPathData::PathsIterator::PathsIterator(const GFxShapeBase *pdef)
    : pShapeDef(static_cast<const GFxShapeNoStyles *>(pdef)), CurPathsPtr(pShapeDef->Paths.pPaths),
      Paths(pShapeDef->Paths), CurIndex(0), Count(pShapeDef->Paths.PathsCount),
      Sfactor((pShapeDef->Flags2C & GFxShapeBase::Flags_Sfactor20) ? 0.05f : 1.0f)
{
}

// FUNCTION: 0x00945E70
void GFxPathData::PathsIterator::CheckPage()
{
    const void *pageVar = GFxPathAllocator::GetPagePtr(Paths.pPaths, Paths.PathsPageOffset);
    if (!GFxPathAllocator::IsInPage(pageVar, CurPathsPtr))
    {
        const void *nextPageVar;
        if ((nextPageVar = GFxPathAllocator::GetNextPage(pageVar, &CurPathsPtr)) != NULL)
        {
            Paths.pPaths = CurPathsPtr;
            Paths.PathsPageOffset = GFxPathAllocator::GetPageOffset(nextPageVar, CurPathsPtr);
        }
    }
}

// FUNCTION: 0x00945FA0
void GFxShapeCharacterDef::ApplyScale9Grid(GCompoundShape *shapeArg, const GFxScale9GridInfo &sgArg)
{
    UInt iVar;
    for (iVar = 0; iVar < shapeArg->GetNumVertices(); ++iVar)
    {
        GPointType &vVar = shapeArg->GetVertex(iVar);
        sgArg.Transform(&vVar.x, &vVar.y);
    }
}

// FUNCTION: 0x00946260
UByte *GFxPathAllocator::AllocPath(UInt edgesDataSizeArg, UInt athSizeArg, UInt edgeSizeArg)
{
    UInt freeBytesVar = FreeBytes;
    UInt sizeVar = 1 + athSizeArg * 3 + edgesDataSizeArg;
    UInt sizeForCurrentPageVar = sizeVar;

    if (edgesDataSizeArg > 0)
    {

        UInt deltaVar = 0;
        if (pLastPage)
        {
            UByte *trVar = pLastPage->GetBufferPtr(freeBytesVar) + 1;

            deltaVar = (UInt)(((UPInt)trVar) & (athSizeArg - 1));
            deltaVar = ((deltaVar + athSizeArg - 1) & (~(athSizeArg - 1))) - deltaVar;

            UInt delta2Var = (UInt)((UPInt)trVar + deltaVar + athSizeArg * 3) & (edgeSizeArg - 1);
            delta2Var = ((delta2Var + edgeSizeArg - 1) & (~(edgeSizeArg - 1))) - delta2Var;

            deltaVar += delta2Var;
        }
        sizeForCurrentPageVar += deltaVar;
        if (!pLastPage || FreeBytes < sizeForCurrentPageVar)
        {

            deltaVar = (1 + (athSizeArg - 1)) & (~(athSizeArg - 1));
            deltaVar =
                (deltaVar + athSizeArg * 3 + (edgeSizeArg - 1)) & (~(edgeSizeArg - 1)) + edgesDataSizeArg - sizeVar;
        }
        sizeVar += deltaVar;
    }
    UByte *trVar = AllocMemoryBlock(sizeForCurrentPageVar, sizeVar);
    return trVar;
}

static inline UInt GFx_BitsToUInt(SInt valueArg)
{

    return (valueArg == 0) ? 0 : (((UInt)GTL::gabs(valueArg)) << 1);
}

static inline UByte GFx_BitCountSInt(SInt value1Arg, SInt value2Arg, SInt value3Arg, SInt value4Arg)
{
    return GBitsUtil::BitCount32(GFx_BitsToUInt(value1Arg) | GFx_BitsToUInt(value2Arg) | GFx_BitsToUInt(value3Arg) |
                                 GFx_BitsToUInt(value4Arg));
}

template <size_t alignSize, typename T> inline static T GFx_AlignedPtr(T ptr)
{
    return (T)(size_t(ptr + alignSize - 1) & (~(alignSize - 1)));
}

template <typename T> inline static T GFx_AlignedPtr(T ptr, size_t alignSize)
{
    return (T)(size_t(ptr + alignSize - 1) & (~(alignSize - 1)));
}

// FUNCTION: 0x00946330
void GFxPathPacker::Pack(GFxPathAllocator *allocatorArg, GFxPathData::PathsInfo *pathsInfoArg)
{

    GASSERT((Fill0 & 0x80000000) == 0);
    GASSERT((Fill1 & 0x80000000) == 0);
    GASSERT((Line & 0x80000000) == 0);

    UInt fillNumBitsVar = GBitsUtil::BitCount32(Fill0 | Fill1 | Line);
    UByte *bufVar = 0;

    if (NewShape)
    {
        bufVar = allocatorArg->AllocPath(0, 0, 0);
        *bufVar = 0;
    }
    else if (fillNumBitsVar <= 8 && EdgesNumBits <= 16 && EdgesIndex <= 4)
    {

        UByte flagsVar = 0;
        flagsVar |= GFxPathConsts::PathTypeMask;
        flagsVar |= ((EdgesIndex - 1) << GFxPathConsts::Path8EdgesCountShift) & GFxPathConsts::Path8EdgesCountMask;
        UByte edgesTypesVar = 0;
        bufVar = allocatorArg->AllocPath((LinesNum + 1) * 2 * 2 + CurvesNum * 4 * 2, 1, 2);
        bufVar[1] = (UByte)Fill0;
        bufVar[2] = (UByte)Fill1;
        bufVar[3] = (UByte)Line;

        SInt16 *buf16Var = (SInt16 *)(GFx_AlignedPtr<2>(bufVar + 4));

        *buf16Var++ = (SInt16)Ax;
        *buf16Var++ = (SInt16)Ay;

        UByte iVar, maskVar = 0x01;
        for (iVar = 0; iVar < EdgesIndex; ++iVar, maskVar <<= 1)
        {
            if (Edges[iVar].IsCurve())
            {
                *buf16Var++ = (SInt16)Edges[iVar].Cx;
                *buf16Var++ = (SInt16)Edges[iVar].Cy;
                edgesTypesVar |= maskVar;
            }
            *buf16Var++ = (SInt16)Edges[iVar].Ax;
            *buf16Var++ = (SInt16)Edges[iVar].Ay;
        }
        flagsVar |= (edgesTypesVar << GFxPathConsts::Path8EdgeTypesShift) & GFxPathConsts::Path8EdgeTypesMask;
        bufVar[0] = flagsVar;
    }
    else
    {
        UByte flagsVar = 0;
        UInt athSizeFactorVar = 1;
        if (fillNumBitsVar <= 8)
            flagsVar |= (1 << GFxPathConsts::PathSizeShift);
        else if (fillNumBitsVar <= 16)
        {
            flagsVar |= (2 << GFxPathConsts::PathSizeShift);
            athSizeFactorVar = 2;
        }
        else
        {
            flagsVar |= (3 << GFxPathConsts::PathSizeShift);
            athSizeFactorVar = 4;
        }
        UInt bytesToAllocateVar = 0;

        UInt edgesSizeFactorVar;
        if (EdgesNumBits > 16 || EdgesIndex > 65535)
        {
            flagsVar |= GFxPathConsts::PathEdgeSizeMask;
            edgesSizeFactorVar = 4;
        }
        else
            edgesSizeFactorVar = 2;
        if (EdgesIndex < 16)
            flagsVar |= (EdgesIndex & 0xF) << GFxPathConsts::PathEdgesCountShift;
        else
            bytesToAllocateVar += edgesSizeFactorVar;

        if (EdgesNumBits <= 16)
            bytesToAllocateVar += (EdgesIndex + 15) / 16 * 2;
        else
            bytesToAllocateVar += (EdgesIndex + 31) / 32 * 4;

        bufVar = allocatorArg->AllocPath(bytesToAllocateVar + (LinesNum + 1) * 2 * edgesSizeFactorVar +
                                             CurvesNum * 4 * edgesSizeFactorVar,
                                         athSizeFactorVar, edgesSizeFactorVar);
        bufVar[0] = flagsVar;
        UByte *alignedBufVar = GFx_AlignedPtr(bufVar + 1, athSizeFactorVar);
        switch (athSizeFactorVar)
        {
        case 1:
            alignedBufVar[0] = (UByte)Fill0;
            alignedBufVar[1] = (UByte)Fill1;
            alignedBufVar[2] = (UByte)Line;
            break;
        case 2: {
            SInt16 *buf16Var = (SInt16 *)alignedBufVar;
            buf16Var[0] = (SInt16)Fill0;
            buf16Var[1] = (SInt16)Fill1;
            buf16Var[2] = (SInt16)Line;
            break;
        }
        case 4: {
            SInt32 *buf32Var = (SInt32 *)alignedBufVar;
            buf32Var[0] = (SInt32)Fill0;
            buf32Var[1] = (SInt32)Fill1;
            buf32Var[2] = (SInt32)Line;
            break;
        }
        }
        UInt bufIndexVar = 3 * athSizeFactorVar;
        if (edgesSizeFactorVar == 2)
        {
            SInt16 *buf16Var = (SInt16 *)(GFx_AlignedPtr(alignedBufVar + bufIndexVar, edgesSizeFactorVar));
            if (EdgesIndex >= 16)
                *buf16Var++ = (SInt16)EdgesIndex;

            *buf16Var++ = (SInt16)Ax;
            *buf16Var++ = (SInt16)Ay;

            SInt16 *edgeInfoVar = 0;
            UInt iVar, maskVar = 0;
            for (iVar = 0; iVar < EdgesIndex; ++iVar, maskVar <<= 1)
            {
                if (iVar % 16 == 0)
                {

                    edgeInfoVar = buf16Var++;
                    *edgeInfoVar = 0;
                    maskVar = 1;
                }
                if (Edges[iVar].IsCurve())
                {
                    *buf16Var++ = (SInt16)Edges[iVar].Cx;
                    *buf16Var++ = (SInt16)Edges[iVar].Cy;
                    *edgeInfoVar |= maskVar;
                }
                *buf16Var++ = (SInt16)Edges[iVar].Ax;
                *buf16Var++ = (SInt16)Edges[iVar].Ay;
            }
        }
        else
        {
            SInt32 *buf32Var = (SInt32 *)(GFx_AlignedPtr(alignedBufVar + bufIndexVar, edgesSizeFactorVar));
            if (EdgesIndex >= 16)
                *buf32Var++ = (SInt32)EdgesIndex;

            *buf32Var++ = (SInt32)Ax;
            *buf32Var++ = (SInt32)Ay;

            SInt32 *edgeInfoVar = 0;
            UInt iVar, maskVar = 0;
            for (iVar = 0; iVar < EdgesIndex; ++iVar, maskVar <<= 1)
            {
                if (iVar % 32 == 0)
                {

                    edgeInfoVar = buf32Var++;
                    *edgeInfoVar = 0;
                    maskVar = 1;
                }
                if (Edges[iVar].IsCurve())
                {
                    *buf32Var++ = (SInt32)Edges[iVar].Cx;
                    *buf32Var++ = (SInt32)Edges[iVar].Cy;
                    *edgeInfoVar |= maskVar;
                }
                *buf32Var++ = (SInt32)Edges[iVar].Ax;
                *buf32Var++ = (SInt32)Edges[iVar].Ay;
            }
        }
    }
    if (bufVar && pathsInfoArg)
    {
        if (pathsInfoArg->pPaths == NULL)
        {
            pathsInfoArg->PathsPageOffset = allocatorArg->GetPageOffset(bufVar);
            pathsInfoArg->pPaths = bufVar;
        }
        if (NewShape)
            ++pathsInfoArg->ShapesCount;
        ++pathsInfoArg->PathsCount;
    }
    ResetEdges();
}

// FUNCTION: 0x00946AB0
GFxPathData::EdgesIterator::EdgesIterator(const GFxPathData::PathsIterator &athIterArg)
{

    pPath = athIterArg.CurPathsPtr;

    EdgeIndex = 0;
    Sfactor = athIterArg.Sfactor;
    CurEdgesInfoMask = 1;
    if (!pPath)
    {
        EdgesCount = 0;
        CurEdgesInfo = 0;
        pVertices16 = 0;
        pVertices32 = 0;
        return;
    }

    UByte flagsVar = *pPath;

    if (flagsVar & GFxPathConsts::PathTypeMask)
    {
        EdgesCount = ((flagsVar & GFxPathConsts::Path8EdgesCountMask) >> GFxPathConsts::Path8EdgesCountShift) + 1;
        CurEdgesInfo = (flagsVar & GFxPathConsts::Path8EdgeTypesMask) >> GFxPathConsts::Path8EdgeTypesShift;
        pVertices16 = (const SInt16 *)(GFx_AlignedPtr<2>(pPath + 4));
        MoveX = *pVertices16++;
        MoveY = *pVertices16++;
    }
    else
    {
        UInt vertexSFactorVar = (flagsVar & GFxPathConsts::PathEdgeSizeMask) ? 4 : 2;
        UByte athSizeTypeVar = (UByte)((flagsVar & GFxPathConsts::PathSizeMask) >> GFxPathConsts::PathSizeShift);
        if (athSizeTypeVar == 0)
        {
            EdgesCount = 0;
            return;
        }
        static const UInt pathSFactorTable[] = {0, 1, 2, 4};
        const UByte *alignedVar = GFx_AlignedPtr(pPath + 1, athSizeTypeVar);
        alignedVar = GFx_AlignedPtr(alignedVar + pathSFactorTable[athSizeTypeVar] * 3, vertexSFactorVar);
        EdgesCount = (flagsVar & GFxPathConsts::PathEdgesCountMask) >> GFxPathConsts::PathEdgesCountShift;
        if (vertexSFactorVar == 2)
        {
            pVertices16 = (const SInt16 *)(alignedVar);
            if (EdgesCount == 0)
                EdgesCount = (UInt16)(*pVertices16++);
            GASSERT(EdgesCount > 0);
            MoveX = *pVertices16++;
            MoveY = *pVertices16++;
            CurEdgesInfo = (UInt16)(*pVertices16++);

            pVertices32 = 0;
        }
        else
        {
            pVertices32 = (const SInt32 *)(alignedVar);
            if (EdgesCount == 0)
                EdgesCount = (UInt32)(*pVertices32++);
            GASSERT(EdgesCount > 0);
            MoveX = *pVertices32++;
            MoveY = *pVertices32++;
            CurEdgesInfo = (UInt32)(*pVertices32++);

            pVertices16 = 0;
        }
    }
    GASSERT(EdgesCount < (1UL << 31));
}

// FUNCTION: 0x00946C10
inline __declspec(noinline) void GFxPathData::PathsIterator::GetStyles(UInt *fill0Arg, UInt *fill1Arg,
                                                                       UInt *lineArg) const
{
    UByte flagsVar = *CurPathsPtr;
    if (flagsVar & GFxPathConsts::PathTypeMask ||
        (flagsVar & GFxPathConsts::PathSizeMask) == (1 << GFxPathConsts::PathSizeShift))
    {
        const UByte *trVar = CurPathsPtr + 1;
        *fill0Arg = *trVar++;
        *fill1Arg = *trVar++;
        *lineArg = *trVar;
    }
    else if (!IsNewShape())
    {
        if ((flagsVar & GFxPathConsts::PathSizeMask) == (2 << GFxPathConsts::PathSizeShift))
        {
            const UInt16 *tr16Var = (const UInt16 *)GFx_AlignedPtr<2>(CurPathsPtr + 1);
            *fill0Arg = *tr16Var++;
            *fill1Arg = *tr16Var++;
            *lineArg = *tr16Var;
        }
        else
        {
            const UInt32 *tr32Var = (const UInt32 *)GFx_AlignedPtr<4>(CurPathsPtr + 1);
            *fill0Arg = *tr32Var++;
            *fill1Arg = *tr32Var++;
            *lineArg = *tr32Var;
        }
    }
    else
        GASSERT(0);
}

// FUNCTION: 0x00946CB0
void GFxPathData::PathsIterator::AdvanceBy(const EdgesIterator &edgeItArg)
{
    if (edgeItArg.IsFinished())
    {
        CurPathsPtr =
            (edgeItArg.pVertices16) ? (const UByte *)edgeItArg.pVertices16 : (const UByte *)edgeItArg.pVertices32;
        ++CurIndex;
        CheckPage();
    }
}

// FUNCTION: 0x00946CF0
void GFxPathData::PathsIterator::SkipComplex()
{
    UInt32 edgesCountVar, curEdgesInfoVar = 0;
    UInt32 curEdgesInfoMaskVar = 1;
    UByte flagsVar = *CurPathsPtr;
    const SInt16 *vertices16Var = 0;
    const SInt32 *vertices32Var = 0;

    if (flagsVar & GFxPathConsts::PathTypeMask)
    {
        edgesCountVar = ((flagsVar & GFxPathConsts::Path8EdgesCountMask) >> GFxPathConsts::Path8EdgesCountShift) + 1;
        curEdgesInfoVar = (flagsVar & GFxPathConsts::Path8EdgeTypesMask) >> GFxPathConsts::Path8EdgeTypesShift;
        vertices16Var = (const SInt16 *)(GFx_AlignedPtr<2>(CurPathsPtr + 4));

        vertices16Var += 2;
    }
    else
    {
        UInt vertexSFactorVar = (flagsVar & GFxPathConsts::PathEdgeSizeMask) ? 4 : 2;
        UByte athSizeTypeVar = (UByte)((flagsVar & GFxPathConsts::PathSizeMask) >> GFxPathConsts::PathSizeShift);
        if (athSizeTypeVar == 0)
        {
            edgesCountVar = 0;
            ++CurPathsPtr;
            return;
        }
        static const UInt pathSFactorTable[] = {0, 1, 2, 4};
        const UByte *alignedVar = GFx_AlignedPtr(CurPathsPtr + 1, athSizeTypeVar);
        alignedVar = GFx_AlignedPtr(alignedVar + pathSFactorTable[athSizeTypeVar] * 3, vertexSFactorVar);
        edgesCountVar = (flagsVar & GFxPathConsts::PathEdgesCountMask) >> GFxPathConsts::PathEdgesCountShift;
        if (vertexSFactorVar == 2)
        {
            vertices16Var = (const SInt16 *)(alignedVar);
            if (edgesCountVar == 0)
                edgesCountVar = (UInt16)(*vertices16Var++);
            GASSERT(edgesCountVar > 0);

            vertices16Var += 2;
            curEdgesInfoVar = (UInt16)(*vertices16Var++);
        }
        else
        {
            vertices32Var = (const SInt32 *)(alignedVar);
            if (edgesCountVar == 0)
                edgesCountVar = (UInt32)(*vertices32Var++);
            GASSERT(edgesCountVar > 0);

            vertices32Var += 2;
            curEdgesInfoVar = (UInt32)(*vertices32Var++);
        }
    }

    if (vertices16Var)
    {
        for (UInt iVar = 0; iVar < edgesCountVar; ++iVar)
        {
            if (curEdgesInfoMaskVar > 0x8000)
            {
                curEdgesInfoVar = *vertices16Var++;
                curEdgesInfoMaskVar = 1;
            }
            if (curEdgesInfoVar & curEdgesInfoMaskVar)
            {

                vertices16Var += 4;
            }
            else
            {

                vertices16Var += 2;
            }
            curEdgesInfoMaskVar <<= 1;
        }
        CurPathsPtr = (const UByte *)vertices16Var;
    }
    else
    {
        GASSERT(vertices32Var);
        for (UInt iVar = 0; iVar < edgesCountVar; ++iVar)
        {
            if ((curEdgesInfoMaskVar & 0xFFFFFFFFu) == 0)
            {
                curEdgesInfoVar = *vertices16Var++;
                curEdgesInfoMaskVar = 1;
            }
            if (curEdgesInfoVar & curEdgesInfoMaskVar)
            {

                vertices32Var += 4;
            }
            else
            {

                vertices32Var += 2;
            }
            curEdgesInfoMaskVar <<= 1;
        }
        CurPathsPtr = (const UByte *)vertices32Var;
    }
}

// FUNCTION: 0x00947B00
bool GFxConstShapeNoStyles::IsEqualGeometryImpl(const GFxShapeBase *other) const
{
    struct EdgeIterView
    {
        GFxSwfPathData::PathsIterator *pPathIter;
        UInt EdgeIndex;
        __forceinline bool IsEdge() const
        {
            if (pPathIter->Record == GFxSwfPathData::PathsIterator::Rec_EndOfShape)
                return false;
            if ((pPathIter->Record & GFxSwfPathData::PathsIterator::Rec_EdgeMask) == 0)
                return false;
            return true;
        }
    };
    UInt a = 0, b = 0;
    vf18(&a, &b);
    UInt c = 0, d = 0;
    other->vf18(&c, &d);
    if (a != c || b != d)
        return false;
    GFxSwfPathData::PathsIterator x(this), y(other);
    while (!x.IsFinished())
    {
        if (y.IsFinished())
            return false;
        UInt k[3], l[3];
        x.GetStyles(&k[0], &k[1], &k[2]);
        y.GetStyles(&l[0], &l[1], &l[2]);
        if (memcmp(k, l, sizeof(k)))
            return false;
        EdgeIterView qv, pv;
        GFxSwfPathData::EdgesIterator &p = *reinterpret_cast<GFxSwfPathData::EdgesIterator *>(&pv);
        GFxSwfPathData::EdgesIterator &q = *reinterpret_cast<GFxSwfPathData::EdgesIterator *>(&qv);
        ::new (&p) GFxSwfPathData::EdgesIterator(x);
        ::new (&q) GFxSwfPathData::EdgesIterator(y);
        Float a1, a2, b1, b2;
        p.GetMoveXY(&a1, &a2);
        q.GetMoveXY(&b1, &b2);
        if (a1 != b1 || a2 != b2)
            return false;
        if (p.GetEdgesCount() != q.GetEdgesCount())
            return false;
        while (pv.IsEdge())
        {
            if (!qv.IsEdge())
                return false;
            GFxSwfPathData::EdgesIterator::PlainEdge mm, nn;
            p.GetPlainEdge(&mm);
            q.GetPlainEdge(&nn);
            if (mm.Size != nn.Size || memcmp(mm.Data, nn.Data, mm.Size * sizeof(SInt32)))
                return false;
        }
    }
    return true;
}

static __forceinline Float MinF(Float a, Float b)
{
    return a < b ? a : b;
}

static __forceinline Float MaxF(Float a, Float b)
{
    return a > b ? a : b;
}

static __forceinline void IncludePoint(GRectF *bounds, Float x, Float y)
{
    bounds->Left = MinF(bounds->Left, x);
    bounds->Top = MinF(bounds->Top, y);
    bounds->Right = MaxF(bounds->Right, x);
    bounds->Bottom = MaxF(bounds->Bottom, y);
}

static __forceinline Float Extremum(Float start, Float control, Float end)
{
    Float denominator = (Float)(2.0 * control - start - end);
    return denominator == 0.0f ? -1.0f : (control - start) / denominator;
}

static __forceinline Float Lerp(Float start, Float end, Float t)
{
    return start + (end - start) * t;
}

static __forceinline void BoundPath(GRectF *bounds, GFxSwfPathData::PathsIterator &path)
{
    GFxSwfPathData::EdgesIterator::Edge edge;
    GFxSwfPathData::EdgesIterator reader(path);

    Float x, y;
    reader.GetMoveXY(&x, &y);
    IncludePoint(bounds, x, y);
    while (!reader.IsFinished())
    {
        reader.GetEdge(&edge, false);
        if (edge.Curve)
        {
            Float t = Extremum(x, edge.Cx, edge.Ax);
            if (t > 0.0f && t < 1.0f)
            {
                Float curveX = Lerp(x, edge.Cx, t);
                Float curveY = Lerp(y, edge.Cy, t);
                curveX = Lerp(curveX, Lerp(edge.Cx, edge.Ax, t), t);
                curveY = Lerp(curveY, Lerp(edge.Cy, edge.Ay, t), t);
                IncludePoint(bounds, curveX, curveY);
            }
            t = Extremum(y, edge.Cy, edge.Ay);
            if (t > 0.0f && t < 1.0f)
            {
                Float curveX = Lerp(x, edge.Cx, t);
                Float curveY = Lerp(y, edge.Cy, t);
                curveX = Lerp(curveX, Lerp(edge.Cx, edge.Ax, t), t);
                curveY = Lerp(curveY, Lerp(edge.Cy, edge.Ay, t), t);
                IncludePoint(bounds, curveX, curveY);
            }
        }
        IncludePoint(bounds, edge.Ax, edge.Ay);
        x = edge.Ax;
        y = edge.Ay;
    }
}

// FUNCTION: 0x00948F80
void GFxConstShapeNoStyles::ComputeBoundImpl(GRectF *out) const
{
    out->Left = 10000000000.0f;
    out->Top = 10000000000.0f;
    out->Right = -10000000000.0f;
    out->Bottom = -10000000000.0f;
    __declspec(align(8)) GFxSwfPathData::PathsIterator path(this);
    while (!path.IsFinished())
    {
        if (path.IsNewShape())
            path.ReadNextEdge();
        else
            BoundPath(out, path);
    }
}

// FUNCTION: 0x0094A320
void GFxPathData::PathsIterator::AddForTessellation(GCompoundShape *csArg)
{
    EdgesIterator itVar = GetEdgesIterator();

    Float axVar, ayVar;
    itVar.GetMoveXY(&axVar, &ayVar);
    UInt fill0Var, fill1Var, lineVar;
    GetStyles(&fill0Var, &fill1Var, &lineVar);
    csArg->BeginPath(fill0Var - 1, fill1Var - 1, lineVar - 1, axVar, ayVar);

    EdgesIterator::Edge edgeVar;
    while (!itVar.IsFinished())
    {
        itVar.GetEdge(&edgeVar);
        if (edgeVar.Curve)
            csArg->AddCurve(edgeVar.Cx, edgeVar.Cy, edgeVar.Ax, edgeVar.Ay);
        else
            csArg->AddVertex(edgeVar.Ax, edgeVar.Ay);
    }
    AdvanceBy(itVar);
}

// From src/ThirdParty_Scaleform/0x0094A480_FUN_0094A480.cpp
// FUNCTION: 0x0094A480
void GFxConstShapeNoStyles::FUN_0094A480(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                                         GFxScale9GridInfo *s9g, Float margin) const
{
    GCompoundShape cs;
    cs.SetCurveTolerance(tolerance);
    cs.SetNonZeroFill((Flags2C & 8) != 0);

    if (Flags2C & Flags_ValidBounds)
        mesh->SetShapeBounds(Bound, margin);

    if (s9g)
    {
        s9g->Compute();
        if (Flags2C & Flags_ValidBounds)
            mesh->SetShapeBounds(s9g->AdjustBounds(Bound), margin);
    }

    GFxSwfPathData::PathsIterator it = GetNativePathsIterator();
    while (!it.IsFinished())
    {
        if (it.IsNewShape())
        {
            const_cast<GFxConstShapeNoStyles *>(this)->TessellateImpl(mesh, &cs, ctx, s9g);
            cs.RemoveAll();
            it.Skip();
        }
        else
        {
            it.AddForTessellation(&cs);
        }
    }
    const_cast<GFxConstShapeNoStyles *>(this)->TessellateImpl(mesh, &cs, ctx, s9g);

    if (s9g && s9g->ImgAdjustments.size())
    {
        s9g->ComputeImgAdjustMatrices();
        mesh->SetImgAdjustMatrices(s9g->ImgAdjustments);
    }
}

// From src/ThirdParty_Scaleform/0x0094A5E0_FUN_0094A5E0.cpp
// FUNCTION: 0x0094A5E0
void GFxConstShapeNoStyles::MakeCompoundShapeImpl(GCompoundShape *cs, Float tolerance) const
{
    cs->RemoveAll();
    cs->SetCurveTolerance(tolerance);
    cs->SetNonZeroFill((Flags2C & 8) != 0);
    GFxSwfPathData::PathsIterator it = GetNativePathsIterator();
    while (!it.IsFinished())
    {
        it.AddForTessellation(cs);
    }
}

// FUNCTION: 0x0094C290
void GFxPathPacker::LineToAbs(SInt xArg, SInt yArg)
{
    AddLineTo(xArg - Ex, yArg - Ey, 0);
}

// FUNCTION: 0x0094C2B0
void GFxPathPacker::CurveToAbs(SInt cxArg, SInt cyArg, SInt axArg, SInt ayArg)
{
    AddCurve(cxArg - Ex, cyArg - Ey, axArg - cxArg, ayArg - cyArg, 0);
}

// FUNCTION: 0x0094C2E0
void GFxPathPacker::ClosePath()
{
    if (Ex != Ax || Ey != Ay)
    {
        LineToAbs(Ax, Ay);
    }
}

// FUNCTION: 0x0094C540
bool GFxConstShapeNoStyles::PointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    struct CharAccess : public GFxCharacter
    {
        __forceinline bool GetCachedHit() const
        {
            union {
                UInt8 raw;
                struct
                {
                    UInt8 a : 3;
                    UInt8 cached : 1;
                } bits;
            } u;
            u.raw = Flags;
            return u.bits.cached;
        }
        __forceinline void SaveCache(Float x, Float y, bool hit)
        {
            SetPointTestCache(x, y, hit);
        }
        __forceinline bool CheckCache(const GPointF &pt) const
        {
            return (char)CheckPointTestCache(pt.x, pt.y) != 0;
        }
    };
    GFxScale9GridInfo *s9g = NULL;
    if (pinst && pinst->DoesScale9GridExist())
    {
        s9g = pinst->GetScale9GridInfo(1.0f);
        if (s9g)
            s9g->Compute();
    }
    GRectF r = Bound;
    if (!(Flags2C & Flags_ValidBounds))
        ComputeBound(&r);
    if (s9g)
        r = s9g->AdjustBounds(r);
    if (!r.Contains(pt))
    {
        if (s9g)
            s9g->Release();
        return false;
    }
    if (!testShape)
    {
        if (s9g)
            s9g->Release();
        return true;
    }
    if (pinst && !s9g && static_cast<const CharAccess *>(pinst)->CheckCache(pt))
        return static_cast<const CharAccess *>(pinst)->GetCachedHit();
    GFxSwfPathData::PathsIterator it(this);
    bool result = PointTestLocalImpl(it, s9g, pt.x, pt.y);
    if (pinst)
        const_cast<CharAccess *>(static_cast<const CharAccess *>(pinst))->SaveCache(pt.x, pt.y, result);
    if (s9g)
        s9g->Release();
    return result;
}

inline __declspec(noinline) void GFxSwfPathData::EdgesIterator::GetMoveXY(Float *px, Float *py)
{
    *px = (Float)pPathIter->MoveX;
    *py = (Float)pPathIter->MoveY;
    if (pPathIter->PathFlags & 0x80)
    {
        *px *= pPathIter->Sfactor;
        *py *= pPathIter->Sfactor;
    }
}

// FUNCTION: 0x0094CA60
GFxPathPacker::GFxPathPacker()
{
    Reset();
}

// Initializes the resource and builds its rectangular outline.
// From src/ThirdParty_Scaleform/0x0094CF30_FUN_0094CF30.cpp
// FUNCTION: 0x0094CF30
void GFxShapeWithStyles::SetToImage(GFxImageResource *pimageRes, bool smoothed)
{
    int width = (int)pimageRes->GetWidth();
    int height = (int)pimageRes->GetHeight();

    FillStyles.resize(1);
    GMatrix2D matrix;
    FillStyles[0].SetImageFill(smoothed ? GFxFill_ClippedSmoothImage : GFxFill_ClippedImage, pimageRes, matrix);

    GRectF *r = &Bound;
    Flags2C |= Flags_TexturedFill;
    r->Left = 0.0f;
    r->Top = 0.0f;
    r->Right = Float(width * 20.0);
    r->Bottom = Float(height * 20.0);
    SetRectBoundsLocal(*r);
    SetValidBoundsFlag(true);
    MaxStrokeExtent = 0.0f;

    StyleAllocator.SetDefaultPageSize(32);
    Flags2C |= Flags_LocallyAllocated;

    GFxPathPacker path;
    path.SetFill0(0);
    path.SetFill1(1);
    path.SetLine(0);
    path.SetMoveTo(0, 0);
    int w = PixelsToTwips<int>(int(width));
    path.AddLineTo(w, 0);
    int h = PixelsToTwips<int>(int(height));
    path.AddLineTo(0, h);
    path.AddLineTo(-w, 0);
    path.AddLineTo(0, -h);
    path.Pack(&StyleAllocator, &Paths);
}
