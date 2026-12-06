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
#include "gfx/GFxVirtualPathIterator.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GMath2D.h"
#include <string.h>
#include "gfx/GFxShapeBase.h"
#include <math.h>
#include "gfx/GFxStyles.h"
#include "gfx/GFxConstShapeCharacterDef.h"
#include "gfx/GFxTagLoaders.h"
#include "gfx/GFxRenderConfig.h"
#include "GFxPreprocessParams.h"
#include "gfx/GFxConstShapeWithStyles.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxValue.h"
#include "gfx/GFunctions.h"
#include "gfx/GFxShapeWithStyles.h"

extern "C" void _ReadWriteBarrier();

#pragma intrinsic(_ReadWriteBarrier)

static UInt32 GFx_ComputeBernsteinHash(const void *bufArg, UInt sizeArg, UInt32 seedArg = 5381);

// === FROM GFxShape.cpp ===
#ifdef GFC_BUILD_DEBUG

#endif
#ifdef GFX_SHAPE_MEM_TRACKING
UInt GFx_MT_SwfGeomMem = 0;
UInt GFx_MT_PathsCount = 0;
UInt GFx_MT_GeomMem = 0;
UInt GFx_MT_ShapesCount = 0;
#endif

// FUNCTION: 0x00944410 GRenderer::FillTexture::FillTexture

// From src/ThirdParty_Scaleform/0x00944420_FUN_00944420.cpp
// FUNCTION: 0x00944420
int __fastcall FUN_00944420(const char *value)
{
    if (*value != 'A' && *value != 'C')
    {
        return 0;
    }
    return 1;
}

// FUNCTION: 0x009444F0 GMath2D::CalcPointOnQuadCurve

// Returns the default maximum stroke extent (100.0f) for shapes without styles.
// FUNCTION: 0x00944580
const GFxFillStyle *GFxShapeBase::vf10_00944580(UInt *count) const
{
    *count = 0;
    return 0;
}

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

// Evaluates a quadratic Bezier coordinate at t.
// FUNCTION: 0x009445E0
float FUN_009445E0(float start, float control, float end, float t)
{
    start = t * (control - start) + start;
    control = (end - control) * t + control;
    return start + (control - start) * t;
}

// Tests the crossing of a Y-monotone quadratic edge to the left of the point.
// FUNCTION: 0x00944630
bool FUN_00944630(float x1, float y1, float x2, float y2, float x3, float y3, float x, float y)
{
    if (!(y >= y1) || !(y < y3))
        return false;

    volatile float determinant = (y2 - y1) * (x - x2) - (y - y2) * (x2 - x1);
    int first = determinant > 0.0f;
    double dx = x - x3, dy = y - y3;
    determinant = (y3 - y2) * dx - (x3 - x2) * dy;
    int second = determinant > 0.0f;
    double height = y3 - y1;
    determinant = height * dx - (x3 - x1) * dy;
    int third = determinant > 0.0f;
    if (first & second & third)
        return true;
    if ((first ^ 1) & (second ^ 1) & (third ^ 1))
        return false;

    determinant = (y1 - y2 * 2.0) + y3;
    float t = -1.0f;
    if (const_cast<float &>(determinant) == 0.0f)
    {
        const_cast<float &>(determinant) = float(height);
        if (const_cast<float &>(determinant) != 0.0f)
            t = (y - y1) / const_cast<float &>(determinant);
    }
    else
    {
        t = (float(sqrt(float((y2 * y2 - (y3 - y) * y1) - y * 2.0 * y2 + y3 * y))) + y1 - y2) / determinant;
    }
    return FUN_009445E0(x1, x2, x3, t) < x;
}

// The two helpers above are used by the set-aside bodies below; these two
// callers keep them compiled (as separate functions, as in the exe) until those
// return.

// FUNCTION: 0x00944840
static UInt32 GFx_ComputeBernsteinHash(const void *bufArg, UInt sizeArg, UInt32 seedArg)
{
    const UByte *dataVar = (const UByte *)bufArg;
    UInt32 hashVar = seedArg;
    while (sizeArg)
    {
        sizeArg--;
        hashVar = ((hashVar << 5) + hashVar) ^ (UInt)dataVar[sizeArg];
    }
    return hashVar;
}

// FUNCTION: 0x00944860
GFxPathAllocator::GFxPathAllocator(UInt ageSizeArg)
    : pFirstPage(0), pLastPage(0), FreeBytes(0), DefaultPageSize((UInt16)ageSizeArg)
{
}

// FUNCTION: 0x00944880
GFxPathAllocator::~GFxPathAllocator()
{
    for (Page *curPageVar = pFirstPage; curPageVar;)
    {
        Page *nextPageVar = curPageVar->pNext;
        GFREE(curPageVar);
        curPageVar = nextPageVar;
    }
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

// FUNCTION: 0x009449D0
static UByte *GFx_WriteUInt(UByte *pArg, UInt valueArg, UInt szArg)
{
    UByte *dpVar = pArg;
    for (UInt iVar = 0, shiftVar = 0; iVar < szArg; ++iVar, shiftVar += 8)
    {
        *dpVar++ = UByte((valueArg >> shiftVar) & 0xFF);
    }
    return dpVar;
}

static inline UInt GFx_BitsToUInt(SInt valueArg)
{

    return (valueArg == 0) ? 0 : (((UInt)GTL::gabs(valueArg)) << 1);
}

template <size_t alignSize, typename T> inline static T GFx_AlignedPtr(T ptr)
{
    return (T)(size_t(ptr + alignSize - 1) & (~(alignSize - 1)));
}

template <typename T> inline static T GFx_AlignedPtr(T ptr, size_t alignSize)
{
    return (T)(size_t(ptr + alignSize - 1) & (~(alignSize - 1)));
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

static const UByte s_bitCountToBytes[33] = {0, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2, 2, 2, 2,
                                            3, 3, 3, 3, 3, 3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4};

// Reads an unsigned integer of the given bit width from a bitstream context.
// FUNCTION: 0x00944A30
static UInt FUN_00944A30(GFxStreamContext *ctx, UInt bitcount)
{
    UInt curBit = ctx->CurBitIndex;
    UInt mask = (1 << (8 - curBit)) - 1;
    UInt bits = curBit + bitcount;
    UInt v;
    UInt shift;

    switch (s_bitCountToBytes[bitcount])
    {
    case 0:
        return 0;
    case 1:
        if (bits <= 8)
        {
            v = ctx->pData[ctx->CurByteIndex] & mask;
            shift = 8 - bits;
        }
        else
        {
            v = ((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1];
            ctx->CurByteIndex += 1;
            shift = 16 - bits;
        }
        break;
    case 2:
        if (bits <= 16)
        {
            v = ((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1];
            ctx->CurByteIndex += 1;
            shift = 16 - bits;
        }
        else
        {
            v = ((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                ctx->pData[ctx->CurByteIndex + 2];
            ctx->CurByteIndex += 2;
            shift = 24 - bits;
        }
        break;
    case 3:
        if (bits <= 24)
        {
            v = ((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                ctx->pData[ctx->CurByteIndex + 2];
            ctx->CurByteIndex += 2;
            shift = 24 - bits;
        }
        else
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 3;
            shift = 32 - bits;
        }
        break;
    case 4:
        if (bits <= 32)
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 4;
            shift = 32 - bits;
        }
        else
        {
            v = ((((((ctx->pData[ctx->CurByteIndex] & mask) << 8) | ctx->pData[ctx->CurByteIndex + 1]) << 8) |
                  ctx->pData[ctx->CurByteIndex + 2])
                 << 8) |
                ctx->pData[ctx->CurByteIndex + 3];
            ctx->CurByteIndex += 4;
            UInt rem = bits - 32;
            v = (v << rem) | (ctx->pData[ctx->CurByteIndex] >> (8 - rem));
            ctx->CurBitIndex = rem;
            return v;
        }
        break;
    default:
        v = 0;
        shift = 0;
        break;
    }

    if (shift != 0)
    {
        v >>= shift;
        ctx->CurBitIndex = 8 - shift;
    }
    else
    {
        ctx->CurByteIndex += 1;
        ctx->CurBitIndex = 0;
    }
    return v;
}

// FUNCTION: 0x00944BD0
GFxSwfPathData::PathsIterator::PathsIterator(const PathsIterator &other)
    : Stream(other.Stream), Fill0(other.Fill0), Fill1(other.Fill1), Line(other.Line), Record(other.Record),
      PathsCount(other.PathsCount), ShapesCount(other.ShapesCount), MoveX(other.MoveX), MoveY(other.MoveY),
      FillBase(other.FillBase), LineBase(other.LineBase), CurFillStylesNum(other.CurFillStylesNum),
      CurLineStylesNum(other.CurLineStylesNum), NumFillBits(other.NumFillBits), NumLineBits(other.NumLineBits),
      CurEdgesCount(other.CurEdgesCount), CurPathsCount(other.CurPathsCount), Ax(other.Ax), Ay(other.Ay), Cx(other.Cx),
      Cy(other.Cy), Dx(other.Dx), Dy(other.Dy), Sfactor(other.Sfactor), PathFlags(other.PathFlags)
{
}

// Signed bit-field read: sign-extends the unsigned value from its top bit.
static GINLINE SInt ReadSInt(GFxStreamContext &ctx, UInt bitcount)
{
    SInt32 v = (SInt32)FUN_00944A30(&ctx, bitcount);
    UInt mask = 1 << (bitcount - 1);
    if (mask & v)
        v |= (-1 << bitcount);
    return v;
}

// Decodes the next SWF shape record and advances the path iterator.
// Codegen notes (VC8 register colouring, see scratch notes): the function-scope stream pointer `in` is used by three
// reads only (move-bit count, line-style count, line-bit width); the other reads go through the member. The `mask`
// local in ReadSInt and the six edge-delta locals below are needed as named locals: the colouring tie-breaks follow
// the function's local-symbol count.
// FUNCTION: 0x00944C90
void GFxSwfPathData::PathsIterator::ReadNext()
{
    GFxStreamContext *in = &Stream;
    do
    {
        int typeFlagVar = Stream.ReadUInt1();
        if (typeFlagVar == 0)
        {
            int flagsVar = Stream.ReadUInt5();
            if (flagsVar == 0)
            {
                Record = Rec_EndOfShape;
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }
                break;
            }
            if (flagsVar & 0x01)
            {
                Record = Rec_NonEdge;
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                UInt numMoveBitsVar = in->ReadUInt5();
                MoveX = ReadSInt(Stream, numMoveBitsVar);
                MoveY = ReadSInt(Stream, numMoveBitsVar);
            }
            if ((flagsVar & 0x02) && NumFillBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                UInt styleVar = FUN_00944A30(&Stream, NumFillBits);
                if (styleVar > 0)
                {
                    styleVar += FillBase;
                }
                Fill0 = styleVar;
            }
            if ((flagsVar & 0x04) && NumFillBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                int styleVar = FUN_00944A30(&Stream, NumFillBits);
                if (styleVar > 0)
                {
                    styleVar += FillBase;
                }
                Fill1 = styleVar;
            }
            if ((flagsVar & 0x08) && NumLineBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                int styleVar = FUN_00944A30(&Stream, NumLineBits);
                if (styleVar > 0)
                {
                    styleVar += LineBase;
                }
                Line = styleVar;
            }
            if (flagsVar & 0x10)
            {
                Record = Rec_NewShape;

                if (CurPathsCount > 0)
                {
                    ++ShapesCount;
                    CurPathsCount = 0;
                }
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                Fill0 = Fill1 = Line = 0;

                Stream.Align();
                UInt fsnVar = Stream.ReadU8();
                if (fsnVar == 0xFF && PathFlags & Flags_HasExtendedFillNum)
                    fsnVar = Stream.ReadU16();
                UInt lsnVar = in->ReadU8();
                if (lsnVar == 0xFF)
                    lsnVar = Stream.ReadU16();
                FillBase = CurFillStylesNum;
                LineBase = CurLineStylesNum;
                CurFillStylesNum += fsnVar;
                CurLineStylesNum += lsnVar;

                NumFillBits = Stream.ReadUInt4();
                NumLineBits = in->ReadUInt4();
            }
        }
        else
        {
            int edgeFlagVar = Stream.ReadUInt1();
            ++CurEdgesCount;
            if (edgeFlagVar == 0)
            {
                UInt numbitsVar = 2 + Stream.ReadUInt4();
                SInt cxVar = ReadSInt(Stream, numbitsVar);
                Cx = cxVar;
                SInt cyVar = ReadSInt(Stream, numbitsVar);
                Cy = cyVar;
                SInt axVar = ReadSInt(Stream, numbitsVar);
                Ax = axVar;
                SInt ayVar = ReadSInt(Stream, numbitsVar);
                Ay = ayVar;

                Record = Rec_CurveEdge;
            }
            else
            {
                UInt numbitsVar = 2 + Stream.ReadUInt4();
                int lineFlagVar = Stream.ReadUInt1();

                Dx = 0, Dy = 0;
                if (lineFlagVar)
                {
                    SInt dxVar = ReadSInt(Stream, numbitsVar);
                    Dx = dxVar;
                    SInt dyVar = ReadSInt(Stream, numbitsVar);
                    Dy = dyVar;
                }
                else
                {
                    int vertFlagVar = Stream.ReadUInt1();
                    if (vertFlagVar == 0)
                    {
                        Dx = ReadSInt(Stream, numbitsVar);
                    }
                    else
                    {
                        Dy = ReadSInt(Stream, numbitsVar);
                    }
                }

                Record = Rec_StraightEdge;
            }
        }
    } while (0);
}

// FUNCTION: 0x00945810
void GFxSwfPathData::EdgesIterator::GetMoveXY(Float *px, Float *py)
{
    *px = (Float)pPathIter->MoveX;
    *py = (Float)pPathIter->MoveY;
    if (pPathIter->PathFlags & 0x80)
    {
        *px *= pPathIter->Sfactor;
        *py *= pPathIter->Sfactor;
    }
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

// FUNCTION: 0x00945840
void GFxSwfPathData::EdgesIterator::GetEdge(Edge *out, bool midpoint)
{
    switch (pPathIter->Record)
    {
    case PathsIterator::Rec_CurveEdge:
        out->Cx = (float)(pPathIter->Cx + pPathIter->MoveX);
        out->Cy = (float)(pPathIter->Cy + pPathIter->MoveY);
        pPathIter->MoveX += pPathIter->Cx + pPathIter->Ax;
        pPathIter->MoveY += pPathIter->Cy + pPathIter->Ay;
        out->Ax = (float)pPathIter->MoveX;
        out->Ay = (float)pPathIter->MoveY;
        if (pPathIter->PathFlags & 0x80)
        {
            out->Cx = pPathIter->Sfactor * out->Cx;
            out->Cy = pPathIter->Sfactor * out->Cy;
            out->Ax = pPathIter->Sfactor * out->Ax;
            out->Ay = pPathIter->Sfactor * out->Ay;
        }
        out->Curve = true;
        ++EdgeIndex;
        pPathIter->ReadNext();
        return;
    case PathsIterator::Rec_StraightEdge:
        out->Ax = (float)(pPathIter->Dx + pPathIter->MoveX);
        out->Ay = (float)(pPathIter->Dy + pPathIter->MoveY);
        if (midpoint)
        {
            out->Cx = (float)(pPathIter->MoveX + pPathIter->Dx * 0.5);
            out->Cy = (float)(pPathIter->Dy * 0.5 + pPathIter->MoveY);
            if (pPathIter->PathFlags & 0x80)
            {
                out->Cx = pPathIter->Sfactor * out->Cx;
                out->Cy = pPathIter->Sfactor * out->Cy;
                out->Ax = pPathIter->Sfactor * out->Ax;
                out->Ay = pPathIter->Sfactor * out->Ay;
            }
            out->Curve = true;
        }
        else
        {
            if (pPathIter->PathFlags & 0x80)
            {
                out->Ax = pPathIter->Sfactor * out->Ax;
                out->Ay = pPathIter->Sfactor * out->Ay;
            }
            out->Curve = false;
        }
        pPathIter->MoveX += pPathIter->Dx;
        pPathIter->MoveY += pPathIter->Dy;
    }
    ++EdgeIndex;
    pPathIter->ReadNext();
}

// FUNCTION: 0x009459B0
void GFxSwfPathData::EdgesIterator::GetPlainEdge(PlainEdge *edge)
{
    SInt32 *point = edge->Data;
    switch (pPathIter->Record)
    {
    case PathsIterator::Rec_StraightEdge:
        *point++ = pPathIter->Dx;
        *point++ = pPathIter->Dy;
        pPathIter->MoveX += pPathIter->Dx;
        pPathIter->MoveY += pPathIter->Dy;
        break;
    case PathsIterator::Rec_CurveEdge:
        *point++ = pPathIter->Cx;
        *point++ = pPathIter->Cy;
        *point++ = pPathIter->Ax;
        *point++ = pPathIter->Ay;
        pPathIter->MoveX += pPathIter->Cx + pPathIter->Ax;
        pPathIter->MoveY += pPathIter->Cy + pPathIter->Ay;
        break;
    }
    edge->Size = point - edge->Data;
    ++EdgeIndex;
    pPathIter->ReadNext();
}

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

// FUNCTION: 0x00945AD0
void GFxShapeNoStyles::vf18(UInt *shapes, UInt *paths) const
{
    if (shapes)
        *shapes = Paths.ShapesCount;
    if (paths)
        *paths = Paths.PathsCount;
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

// FUNCTION: 0x00945EB0
void *GFxConstShapeCharacterDef::vf17_00945EB0() const
{
    return shape.GetPathsIterator();
}

// Splits a quadratic Bezier into two three-point curves.
// FUNCTION: 0x00945EC0
void FUN_00945EC0(float x0, float y0, float x1, float y1, float x2, float y2, float t, float *first, float *second)
{
    float y1copy = y1;
    float ax = x0 + t * (x1 - x0);
    float ay = y0 + t * (y1copy - y0);
    x1 = (x2 - x1) * t + x1;
    y1copy = (y2 - y1copy) * t + y1copy;
    float bx = ax + t * (x1 - ax);
    float by = ay + (y1copy - ay) * t;
    first[0] = x0;
    first[1] = y0;
    first[2] = ax;
    first[3] = ay;
    first[4] = bx;
    first[5] = by;
    second[0] = bx;
    second[1] = by;
    second[2] = x1;
    second[3] = y1copy;
    second[4] = x2;
    second[5] = y2;
}

// === FROM GFxConstShapeNoStyles.cpp ===

static const float g_gfxDefaultCurveError = 100.0f;

#pragma inline_depth(0)
GRenderer::FillTexture *EmitGRenderer_FillTextureCtor(void *mem)
{
    return ::new (mem) GRenderer::FillTexture();
}

#pragma inline_depth()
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

// Splits at an interior Y extremum before testing the two crossings.
// FUNCTION: 0x00945FE0
bool FUN_00945FE0(float x0, float y0, float x1, float y1, float x2, float y2, float x, float y)
{
    if (y1 >= y0 && y1 <= y2)
        return FUN_00944630(x0, y0, x1, y1, x2, y2, x, y);

    float t = y1 + y1 - y0 - y2;
    t = (float)((t == 0.0f) ? -1.0 : ((y1 - y0) / t));

    Float first[6], second[6];
    FUN_00945EC0(x0, y0, x1, y1, x2, y2, t, first, second);
    if (first[1] > first[5])
    {
        float tmp = first[0];
        first[0] = first[4];
        first[4] = tmp;
        tmp = first[1];
        first[1] = first[5];
        first[5] = tmp;
    }
    if (second[1] > second[5])
    {
        float tmp = second[0];
        second[0] = second[4];
        second[4] = tmp;
        tmp = second[1];
        second[1] = second[5];
        second[5] = tmp;
    }
    bool crossSecond = FUN_00944630(second[0], second[1], second[2], second[3], second[4], second[5], x, y);
    bool crossFirst = FUN_00944630(first[0], first[1], first[2], first[3], first[4], first[5], x, y);
    return crossFirst != crossSecond;
}

// The body is 0x00948940 (called by the deleting destructor 0x00949710): the
// cached meshes are deleted, then their array is freed.
GFxShapeBase::~GFxShapeBase()
{
    ResetCache();
}

int __fastcall FUN_00944420(const char *value);

static __forceinline void SelectFill(const GFxShapeBase *self, const GCompoundShape *&cs, int &result)
{
    const GCompoundShape::SPath &path = cs->GetPath(0);
    int b = path.GetRightStyle();
    int a = path.GetLeftStyle();
    if ((a < 0) != (b < 0) && path.GetLineStyle() < 0)
    {
        if (a < 0)
            a = b;
        cs = 0;
        const GFxFillStyle *pfillStyles = self->vf10_00944580((UInt *)&cs);
        if (a < (int)cs && !(char)FUN_00944420((const char *)&pfillStyles[a]))
        {
            result = -1;
            return;
        }
        result = a;
    }
}

// Selects a nonnegative fill index when a shape has a single textured fill path.
// From src/ThirdParty_Scaleform/0x009461D0_FUN_009461D0.cpp
// FUNCTION: 0x009461D0
int GFxShapeBase::SelectSingleTexturedFill(const GCompoundShape *cs) const
{
    int result = -1;
    if ((Flags2C & Flags_StylesSupport) && cs->GetNumPaths() == 1)
        SelectFill(this, cs, result);
    return result;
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

// FUNCTION: 0x00946320
UByte *GFxPathAllocator::AllocRawPath(UInt32 sizeInBytesArg)
{
    return AllocMemoryBlock(sizeInBytesArg, sizeInBytesArg);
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

static __forceinline UInt SignedCoordinateBits(SInt value)
{
    return value == 0 ? 0 : (UInt(GTL::gabs(value)) << 1);
}

static __forceinline UByte GFx_BitCountSInt(SInt x, SInt y)
{
    return GBitsUtil::BitCount32(SignedCoordinateBits(x) | SignedCoordinateBits(y));
}

// FUNCTION: 0x00946840
void GFxPathPacker::SetMoveTo(SInt xArg, SInt yArg, UInt numBitsArg)
{
    Ax = Ex = xArg;
    Ay = Ey = yArg;
    if (numBitsArg > EdgesNumBits)
        EdgesNumBits = (UByte)numBitsArg;
    else if (numBitsArg == 0)
        EdgesNumBits = GTL::gmax(GFx_BitCountSInt(xArg, yArg), EdgesNumBits);
}

// FUNCTION: 0x009469F0
UInt32 GFxConstShapeNoStyles::vf07() const
{
    const UByte *paths = pPaths;
    UInt memszVar = GFxSwfPathData::GetMemorySize(paths);
    return GFx_ComputeBernsteinHash(paths, memszVar, 0);
}

// FUNCTION: 0x00946A10
void GFxConstShapeNoStyles::vf18(UInt *shapes, UInt *paths) const
{
    GFxSwfPathData::GetShapeAndPathCounts(pPaths, shapes, paths);
}

// FUNCTION: 0x00946A30
void GFxSwfPathData::PathsIterator::ReadNextEdge()
{
    while (!IsFinished())
    {
        ReadNext();
        if (Record != Rec_NonEdge)
            break;
    }
}

// The exe shares these two with other identical functions (0x004431A0, 0x004137B0).
const UByte *GFxConstShapeNoStyles::vf16() const
{
    return pPaths;
}

UInt GFxConstShapeNoStyles::vf17() const
{
    return 0;
}

// FUNCTION: 0x00946A50
GFxSwfPathData::EdgesIterator::EdgesIterator(GFxSwfPathData::PathsIterator &athIterArg) : pPathIter(&athIterArg)
{
    EdgeIndex = 0;
    if (!(pPathIter->Record & PathsIterator::Rec_EdgeMask) && !pPathIter->IsFinished())
        pPathIter->ReadNextEdge();
}

// === FROM GFxSwfPathData.cpp ===

static __forceinline int HasShapeEdge(UByte record, UByte endOfShape, UByte edgeMask)
{
    if (record == endOfShape)
        return 0;
    if (record & edgeMask)
        return 1;
    return 0;
}

// FUNCTION: 0x00946A80
UInt GFxSwfPathData::EdgesIterator::CalcEdgesCount()
{
    PlainEdge edge;
    while (HasShapeEdge(pPathIter->Record, PathsIterator::Rec_EndOfShape, PathsIterator::Rec_EdgeMask))
        GetPlainEdge(&edge);
    return EdgeIndex;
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

// === COMDATs from GPodVectorAdaptiveBounds.cpp ===
// FUNCTION: 0x00946E50 GPodVectorAdaptiveBounds<GFxMeshSet*>::operator[]

// === COMDATs from GFxLogBaseShape.cpp ===
// FUNCTION: 0x009470E0 GFxLogBase<GFxStream>::LogParseShape

// FUNCTION: 0x00947120 GFxPathData::PathsIterator::Skip

// FUNCTION: 0x009471C0
void GFxShapeBase::AddRef()
{
    RefCount.ExchangeAdd_NoSync(1);
}

// From src/ThirdParty_Scaleform/0x009471D0_FUN_009471D0.cpp
// FUNCTION: 0x009471D0
void GFxShapeBase::ResetCache()
{
    for (int i = CachedMeshes.GetLowerBound(); i <= CachedMeshes.GetUpperBound(); ++i)
    {
        GFxMeshSet *p = CachedMeshes[i];
        if (p)
            delete p;
        CachedMeshes[i] = 0;
    }
    PreTessellatedScaleKey = 0x7fffffff;
}

extern "C" void _ReadWriteBarrier();

static __forceinline unsigned ReadPathNibble(GFxStreamContext &stream, unsigned startBit)
{
    unsigned value;
    switch (startBit)
    {
    case 0:
        value = stream.pData[static_cast<volatile UPInt &>(stream.CurByteIndex)] >> 4;
        stream.CurBitIndex = 4;
        break;
    case 1:
        value = (stream.pData[static_cast<volatile UPInt &>(stream.CurByteIndex)] >> 3) & 15;
        stream.CurBitIndex = 5;
        break;
    case 2:
        value = (stream.pData[static_cast<volatile UPInt &>(stream.CurByteIndex)] >> 2) & 15;
        stream.CurBitIndex = 6;
        break;
    case 3:
        value = (stream.pData[static_cast<volatile UPInt &>(stream.CurByteIndex)] >> 1) & 15;
        stream.CurBitIndex = 7;
        break;
    case 4:
        value = stream.pData[stream.CurByteIndex] & 15;
        stream.CurBitIndex = 0;
        ++stream.CurByteIndex;
        break;
    case 5:
        value = ((stream.pData[stream.CurByteIndex] & 7) << 1) | (stream.pData[stream.CurByteIndex + 1] >> 7);
        stream.CurBitIndex = 1;
        ++stream.CurByteIndex;
        break;
    case 6:
        value = ((stream.pData[stream.CurByteIndex] & 3) << 2) | (stream.pData[stream.CurByteIndex + 1] >> 6);
        stream.CurBitIndex = 2;
        ++stream.CurByteIndex;
        break;
    case 7:
        value = ((stream.pData[stream.CurByteIndex] & 1) << 3) | (stream.pData[stream.CurByteIndex + 1] >> 5);
        stream.CurBitIndex = 3;
        ++stream.CurByteIndex;
        break;
    default:
        value = 0;
    }
    return value;
}

// Initializes a shape path reader and advances to the first record.
// From src/ThirdParty_Scaleform/0x00947220_FUN_00947220.cpp
// FUNCTION: 0x00947220
GFxSwfPathData::PathsIterator::PathsIterator(const GFxShapeBase *shape)
{
    // A pointer to the protected member lets the reader access the native path buffer.
    struct PathAccess : GFxConstShapeNoStyles
    {
        static __forceinline const UByte *ReadPaths(const GFxConstShapeNoStyles *shape)
        {
            return shape->*(&PathAccess::pPaths);
        }
    };
    pShapeDef = static_cast<const GFxConstShapeNoStyles *>(shape);
    Stream.pData = PathAccess::ReadPaths(pShapeDef);
    Stream.DataSize = -1;
    Stream.CurByteIndex = 0;
    Stream.CurBitIndex = 0;
    _ReadWriteBarrier();
    Record = Rec_None;
    if (Stream.pData)
    {
        _ReadWriteBarrier();
        unsigned char header = Stream.pData[Stream.CurByteIndex];
        ++Stream.CurByteIndex;
        _ReadWriteBarrier();
        PathFlags = header;
        if (shape->Flags2C & GFxShapeBase::Flags_Sfactor20)
        {
            PathFlags |= 0x80;
            Sfactor = 0.05f;
        }
        else
        {
            Sfactor = 1.0f;
        }
        Stream.CurByteIndex += ((PathFlags >> 3) & 3) + 1;
        _ReadWriteBarrier();
        if (PathFlags & 1)
        {
            int offset = static_cast<volatile UPInt &>(Stream.CurByteIndex);
            unsigned short value = (Stream.pData[offset + 1] << 8) | Stream.pData[offset];
            Stream.CurByteIndex = offset + 2;
            CurFillStylesNum = value;
        }
        else
        {
            CurFillStylesNum = 0;
        }
        _ReadWriteBarrier();
        unsigned startBit;
        if (PathFlags & 2)
        {
            unsigned short value = (Stream.pData[Stream.CurByteIndex + 1] << 8) | Stream.pData[Stream.CurByteIndex];
            Stream.CurByteIndex += 2;
            CurLineStylesNum = value;
            FillBase = 0;
            LineBase = 0;
            _ReadWriteBarrier();
            startBit = Stream.CurBitIndex;
        }
        else
        {
            CurLineStylesNum = 0;
            FillBase = 0;
            LineBase = 0;
            _ReadWriteBarrier();
            startBit = Stream.CurBitIndex;
        }
        NumFillBits = ReadPathNibble(Stream, startBit);
        NumLineBits = ReadPathNibble(Stream, Stream.CurBitIndex);
        MoveY = 0;
        MoveX = 0;
        CurEdgesCount = 0;
        CurPathsCount = 0;
        Line = 0;
        Fill1 = 0;
        Fill0 = 0;
        ReadNextEdge();
    }
    else
    {
        PathFlags = 0;
        CurLineStylesNum = 0;
        Sfactor = 1.0f;
        CurFillStylesNum = 0;
        LineBase = 0;
        FillBase = 0;
        NumLineBits = 0;
        NumFillBits = 0;
        MoveY = 0;
        MoveX = 0;
        CurEdgesCount = 0;
        CurPathsCount = 0;
        Line = 0;
        Fill1 = 0;
        Fill0 = 0;
        ShapesCount = 0;
        PathsCount = 0;
        Record = Rec_EndOfShape;
    }
}

// FUNCTION: 0x009475D0
void GFxSwfPathData::PathsIterator::SkipComplex()
{
    EdgesIterator edges(*this);
    while (!edges.IsFinished())
    {
        switch (Record)
        {
        case Rec_StraightEdge:
            MoveX += Dx;
            MoveY += Dy;
            break;
        case Rec_CurveEdge:
            MoveX += Cx + Ax;
            MoveY += Cy + Ay;
            break;
        }
        ++edges.EdgeIndex;
        ReadNext();
    }
}

// FUNCTION: 0x00947650
UInt GFxSwfPathData::PathsIterator::GetEdgesCount() const
{
    PathsIterator itVar(*this);
    return EdgesIterator(itVar).CalcEdgesCount();
}

// FUNCTION: 0x00947680
UInt GFxSwfPathData::EdgesIterator::GetEdgesCount() const
{
    PathsIterator paths(*pPathIter);
    EdgesIterator edges(paths);
    return edges.CalcEdgesCount();
}

// === FROM GFxShapeNoStyles.cpp ===

// FUNCTION: 0x009476B0
template <>
GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>::GFxVirtualPathIterator(const GFxShapeBase *pdef) : PathIter(pdef)
{
    if (PathIter.IsFinished())
    {
        State.State = (StateInfo::StateType)4;
        return;
    }
    State.State = StateInfo::St_Setup;
    PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
    EdgeIter = PathIter.GetEdgesIterator();
    EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
}

// FUNCTION: 0x00947750
template <> bool GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>::GetNext(StateInfo *pinfo)
{
    *pinfo = State;
    switch (State.State)
    {
    case StateInfo::St_Setup:
    case StateInfo::St_Edge:
        if (EdgeIter.IsFinished())
        {
            State.State = StateInfo::St_NewShape;
            PathIter.AdvanceBy(EdgeIter);
        }
        else
        {
            GFxPathData::EdgesIterator::Edge edge;
            EdgeIter.GetEdge(&edge);
            State.Edge.Cx = edge.Cx;
            State.State = StateInfo::St_Edge;
            State.Edge.Cy = edge.Cy;
            State.Edge.Curve = edge.Curve;
            State.Edge.Ax = edge.Ax;
            State.Edge.Ay = edge.Ay;
        }
        break;
    case StateInfo::St_NewShape:
        if (PathIter.IsFinished())
        {
            State.State = (StateInfo::StateType)4;
            break;
        }
        if (PathIter.IsNewShape())
            PathIter.Skip();
        State.State = StateInfo::St_Setup;
        PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
        EdgeIter = GFxPathData::EdgesIterator(PathIter);
        EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
        break;
    }
    return pinfo->State != 4;
}

// FUNCTION: 0x009478A0 std::garray<GFxFillStyle>::resize_impl

// FUNCTION: 0x00947970 std::garray<GFxLineStyle>::resize_impl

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

// FUNCTION: 0x00947E20
UInt32 GFxShapeNoStyles::ComputeGeometryHash() const
{
    UInt32 hash = 5381;
    UInt shapesCnt = 0, pathsCnt = 0;
    vf18(&shapesCnt, &pathsCnt);
    hash = GFx_ComputeBernsteinHash(&shapesCnt, sizeof(shapesCnt), hash);
    hash = GFx_ComputeBernsteinHash(&pathsCnt, sizeof(pathsCnt), hash);
    GFxPathData::PathsIterator pit = GFxPathData::PathsIterator(this);

    while (!pit.IsFinished())
    {
        UInt styles[3];
        pit.GetStyles(&styles[0], &styles[1], &styles[2]);

        GFxPathData::EdgesIterator eit = pit.GetEdgesIterator();

        Float mx[2];
        eit.GetMoveXY(&mx[0], &mx[1]);
        hash = GFx_ComputeBernsteinHash(&styles, sizeof(styles), hash);
        hash = GFx_ComputeBernsteinHash(&mx, sizeof(mx), hash);

        while (!eit.IsFinished())
        {
            GFxPathData::EdgesIterator::PlainEdge edge;
            eit.GetPlainEdge(&edge);
            hash = GFx_ComputeBernsteinHash(&edge.Data, edge.Size * sizeof(SInt32), hash);
        }
        pit.AdvanceBy(eit);
    }
    return hash;
}

// FUNCTION: 0x00947F50
bool GFxShapeNoStyles::GetBoundsAndCounts(const GFxShapeBase &other) const
{
    UInt shapes = 0, paths = 0;
    vf18(&shapes, &paths);
    UInt otherShapes = 0, otherPaths = 0;
    other.vf18(&otherShapes, &otherPaths);
    if (shapes != otherShapes || paths != otherPaths)
        return false;

    GFxPathData::PathsIterator left(this), right(&other);
    while (!left.IsFinished())
    {
        if (right.IsFinished())
            return false;

        UInt leftStyles[3], rightStyles[3];
        left.GetStyles(&leftStyles[0], &leftStyles[1], &leftStyles[2]);
        right.GetStyles(&rightStyles[0], &rightStyles[1], &rightStyles[2]);
        if (memcmp(leftStyles, rightStyles, sizeof(leftStyles)) != 0)
            return false;

        GFxPathData::EdgesIterator leftEdges(left), rightEdges(right);
        Float leftX, leftY, rightX, rightY;
        leftEdges.GetMoveXY(&leftX, &leftY);
        rightEdges.GetMoveXY(&rightX, &rightY);
        if (leftX != rightX || leftY != rightY || leftEdges.GetEdgesCount() != rightEdges.GetEdgesCount())
            return false;

        while (!leftEdges.IsFinished())
        {
            if (rightEdges.IsFinished())
                return false;
            GFxPathData::EdgesIterator::PlainEdge a, b;
            leftEdges.GetPlainEdge(&a);
            rightEdges.GetPlainEdge(&b);
            if (a.Size != b.Size || memcmp(a.Data, b.Data, a.Size * sizeof(a.Data[0])) != 0)
                return false;
        }
        left.AdvanceBy(leftEdges);
        right.AdvanceBy(rightEdges);
    }
    return true;
}

// FUNCTION: 0x009482B0
void GFxShapeNoStyles::ComputeBoundImpl(GRectF *r) const
{
    r->Left = 1e10f;
    r->Top = 1e10f;
    r->Right = -1e10f;
    r->Bottom = -1e10f;

    GFxPathData::PathsIterator it = GFxPathData::PathsIterator(this);
    while (!it.IsFinished())
    {
        if (it.IsNewShape())
        {
            it.Skip();
            continue;
        }

        GFxPathData::EdgesIterator edgesIt = it.GetEdgesIterator();
        Float ax, ay;
        edgesIt.GetMoveXY(&ax, &ay);
        r->ExpandToPoint(ax, ay);

        while (!edgesIt.IsFinished())
        {
            GFxPathData::EdgesIterator::Edge edge;
            edgesIt.GetEdge(&edge);
            if (edge.Curve)
            {
                Float t, x, y;
                t = GMath2D::CalcQuadCurveExtremum(ax, edge.Cx, edge.Ax);
                if (t > 0 && t < 1)
                {
                    GMath2D::CalcPointOnQuadCurve(ax, ay, edge.Cx, edge.Cy, edge.Ax, edge.Ay, t, &x, &y);
                    r->ExpandToPoint(x, y);
                }
                t = GMath2D::CalcQuadCurveExtremum(ay, edge.Cy, edge.Ay);
                if (t > 0 && t < 1)
                {
                    GMath2D::CalcPointOnQuadCurve(ax, ay, edge.Cx, edge.Cy, edge.Ax, edge.Ay, t, &x, &y);
                    r->ExpandToPoint(x, y);
                }
            }
            r->ExpandToPoint(edge.Ax, edge.Ay);
            ax = edge.Ax;
            ay = edge.Ay;
        }
        it.AdvanceBy(edgesIt);
    }
}

// FUNCTION: 0x00948830
UInt32 GFxConstShapeNoStyles::ComputeGeometryHash() const
{
    UInt32 hash = 5381;
    UInt shapesCnt = 0, pathsCnt = 0;
    vf18(&shapesCnt, &pathsCnt);
    hash = GFx_ComputeBernsteinHash(&shapesCnt, sizeof(shapesCnt), hash);
    hash = GFx_ComputeBernsteinHash(&pathsCnt, sizeof(pathsCnt), hash);
    GFxSwfPathData::PathsIterator pit = GFxSwfPathData::PathsIterator(this);

    while (!pit.IsFinished())
    {
        UInt styles[3];
        pit.GetStyles(&styles[0], &styles[1], &styles[2]);
        hash = GFx_ComputeBernsteinHash(&styles, sizeof(styles), hash);

        GFxSwfPathData::EdgesIterator eit = pit.GetEdgesIterator();

        Float mx[2];
        eit.GetMoveXY(&mx[0], &mx[1]);
        hash = GFx_ComputeBernsteinHash(&mx, sizeof(mx), hash);

        while (!eit.IsFinished())
        {
            GFxSwfPathData::EdgesIterator::PlainEdge edge;
            eit.GetPlainEdge(&edge);
            hash = GFx_ComputeBernsteinHash(&edge.Data, edge.Size * sizeof(SInt32), hash);
        }
        pit.AdvanceBy(eit);
    }
    return hash;
}

// FUNCTION: 0x00948960
Float GFxShapeBase::vf15_00948960() const
{
    return 100.0f;
}

// Returns the address of the shape's PathsInfo block (+0x3C).

// FUNCTION: 0x00948970
void GFxShapeBase::vf01_00948970(GRectF *__restrict out) const
{
    out->Left = Bound.Left;
    out->Top = Bound.Top;
    out->Right = Bound.Right;
    out->Bottom = Bound.Bottom;
}

// FUNCTION: 0x00948990
void GFxShapeBase::Release()
{
    if (RefCount.ExchangeAdd_NoSync(-1) - 1 == 0)
        delete this;
}

// Processes mesh entries and appends a transformed result when needed.
// From src/ThirdParty_Scaleform/0x009489C0_FUN_009489C0.cpp
// FUNCTION: 0x009489C0
void GFxShapeBase::TessellateImpl(GFxMeshSet *mesh, GCompoundShape *cs, GFxDisplayContext &context,
                                  GFxScale9GridInfo *s9g)
{
    GPointF pt;
    GRectF bounds;
    GRenderer::FillTexture ft;
    UInt fillStylesNum = 0;
    const GFxFillStyle *pfillStyles = 0;
    if (Flags2C & Flags_StylesSupport)
        pfillStyles = vf10_00944580(&fillStylesNum);

    if (Flags2C & (Flags_StylesSupport | Flags_S9GSupport))
    {
        if (!s9g)
            goto ordinary;
        if (s9g->CanUseTiling)
        {
            int fillIdx = SelectSingleTexturedFill(cs);
            if (fillIdx >= 0)
            {
                pfillStyles[fillIdx].GetFillTexture(&ft, context, 1.0f, 0);

                GMatrix2D m(ft.TextureMatrix);
                m.M_[1][2] = m.M_[0][2] = 0;
                m.Transform(&pt, GPointF(1.0f, 0.0f));
                if (!(fabs(pt.x) > 0.000001f && fabs(pt.y) > 0.000001f))
                {
                    cs->PerceiveBounds(&bounds.Left, &bounds.Top, &bounds.Right, &bounds.Bottom);

                    GFxTexture9Grid t9g;
                    t9g.Compute(*s9g, bounds, mesh->GetScaleMultiplier(), fillIdx);
                    mesh->AddTexture9Grid(t9g);
                    return;
                }
            }
        }
    }
    if (s9g)
    {
        s9g->ComputeImgAdjustRects(*cs, pfillStyles, fillStylesNum);
        GFxShapeCharacterDef::ApplyScale9Grid(cs, *s9g);
    }
ordinary:
    cs->RemoveShortSegments(Float(mesh->GetCurveError() * 0.25));
    mesh->AddTessellatedShape(*cs, pfillStyles, fillStylesNum, &context, *context.GetRenderConfig());
}

// FUNCTION: 0x00948B90
bool GFxConstShapeNoStyles::vf08(const GFxShapeBase &other) const
{
    if (!other.vf17())
    {
        const UByte *a = pPaths;
        UInt len = GFxSwfPathData::GetMemorySize(a);
        const UByte *b = static_cast<const GFxConstShapeNoStyles &>(other).pPaths;
        if (len != GFxSwfPathData::GetMemorySize(b))
            return false;
        if (memcmp(a, b, len) != 0)
            return 0;
        return 1;
    }
    return IsEqualGeometryImpl(&other);
}

// Shared ICF stub (0x0079B310).
UInt GFxShapeNoStyles::vf17() const
{
    return 1;
}

// Virtual slot 7: forwards to GFxShapeNoStyles::ComputeGeometryHash().
// FUNCTION: 0x00948C70
UInt32 GFxShapeNoStyles::vf07() const
{
    return ComputeGeometryHash();
}

// Virtual slot 8: forwards to the packed-shape geometry comparison helper.
// FUNCTION: 0x00948C80
bool GFxShapeNoStyles::vf08(const GFxShapeBase &other) const
{
    return GetBoundsAndCounts(other);
}

// Virtual slot 5: forwards to the packed-shape bounds computation helper.
// FUNCTION: 0x00948C90
void GFxShapeNoStyles::ComputeBound(GRectF *out) const
{
    ComputeBoundImpl(out);
}

// === FROM GFxShapeBase.cpp ===

// FUNCTION: 0x00948CA0
GFxShapeBase::PathsIterator *GFxShapeNoStyles::GetPathsIterator() const
{
    return new GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>(this);
}

// The base class's defaults for slots 2, 9, 11 and 14; the exe shares them with other identical functions
// (0x00455850, 0x004137B0, 0x00944580).
void GFxShapeBase::vf02_00455850(const GRectF *)
{
}

void *GFxShapeBase::vf09_004137B0()
{
    return 0;
}

const GFxLineStyle *GFxShapeBase::vf11_00944580(UInt *count) const
{
    *count = 0;
    return 0;
}

void GFxShapeBase::vf14_00455850(Float)
{
}

template <> bool GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::GetNext(StateInfo *pinfo);

template <>
GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::GFxVirtualPathIterator(const GFxShapeBase *pdef);

// FUNCTION: 0x00948CD0
void GFxShapeCharacterDef::vf11_00948CD0(GRectF *out) const
{
    shape.ComputeBoundImpl(out);
}

// FUNCTION: 0x00948CE0
UInt32 GFxShapeCharacterDef::vf13_00948CE0() const
{
    return shape.ComputeGeometryHash();
}

typedef GTL::garray<GFxMeshSet *> MeshSetPtrArray;

static GINLINE UInt GFx_GetFloatExponent(Float scaleArg)
{
    union {
        Float f;
        UInt32 i;
    } uVar;
    uVar.f = scaleArg;
    return (uVar.i >> 23) & 0xFF;
}

static GINLINE int GFx_ComputeShapeScaleKey(Float scaleArg, bool useEdgeAAArg)
{
    if (useEdgeAAArg)
    {
        Float ts2Var = scaleArg * 0.841f;
        return GFx_GetFloatExponent(ts2Var * ts2Var);
    }

    return GFx_GetFloatExponent(scaleArg) / 2;
}

// Shared with every getter of the shape member's address (0x00818630).
GFxConstShapeWithStyles *GFxConstShapeCharacterDef::vf15_00818630()
{
    return &shape;
}

// Shared with every getter of the shape member's address (0x00818630).
GFxShapeWithStyles *GFxShapeCharacterDef::vf15_00818630()
{
    return &shape;
}

// FUNCTION: 0x00948CF0
bool GFxShapeCharacterDef::vf14_00948CF0(const GFxShapeCharacterDef *other) const
{
    return shape.GetBoundsAndCounts(*const_cast<GFxShapeCharacterDef *>(other)->vf15_00818630());
}

// FUNCTION: 0x00948D10
UInt32 GFxConstShapeCharacterDef::vf13_00948D10() const
{
    return shape.ComputeGeometryHash();
}

// FUNCTION: 0x00948D20
bool GFxConstShapeCharacterDef::vf14_00948D20(const GFxConstShapeCharacterDef *other) const
{
    return shape.IsEqualGeometryImpl(const_cast<GFxConstShapeCharacterDef *>(other)->vf15_00818630());
}

// FUNCTION: 0x00948D40
template <>
GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::GFxVirtualPathIterator(const GFxShapeBase *pdef)
    : PathIter(pdef)
{
    if (PathIter.IsFinished())
    {
        State.State = (StateInfo::StateType)4;
        return;
    }
    State.State = StateInfo::St_Setup;
    PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
    EdgeIter = PathIter.GetEdgesIterator();
    EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
}

// FUNCTION: 0x00948DF0
template <> bool GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>::GetNext(StateInfo *pinfo)
{
    *pinfo = State;
    switch (State.State)
    {
    case StateInfo::St_Setup:
    case StateInfo::St_Edge:
        if (EdgeIter.IsFinished())
            State.State = StateInfo::St_NewShape;
        else
        {
            GFxSwfPathData::EdgesIterator::Edge edge;
            EdgeIter.GetEdge(&edge);
            State.Edge.Cx = edge.Cx;
            State.State = StateInfo::St_Edge;
            State.Edge.Cy = edge.Cy;
            State.Edge.Curve = edge.Curve;
            State.Edge.Ax = edge.Ax;
            State.Edge.Ay = edge.Ay;
        }
        break;
    case StateInfo::St_NewShape:
        if (PathIter.IsFinished())
        {
            State.State = (StateInfo::StateType)4;
            break;
        }
        if (PathIter.IsNewShape())
            PathIter.Skip();
        State.State = StateInfo::St_Setup;
        PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
        EdgeIter = GFxSwfPathData::EdgesIterator(PathIter);
        EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
        break;
    }
    return pinfo->State != 4;
}

// FUNCTION: 0x00948F80
void GFxConstShapeNoStyles::ComputeBoundImpl(GRectF *out) const
{
    out->Left = 10000000000.0f;
    out->Top = 10000000000.0f;
    out->Right = -10000000000.0f;
    out->Bottom = -10000000000.0f;
    GFxSwfPathData::PathsIterator path(this);
    while (!path.IsFinished())
    {
        if (path.IsNewShape())
            path.ReadNextEdge();
        else
            BoundPath(out, path);
    }
}

// From src/ThirdParty_Scaleform/0x009494E0_GFx_ReadFillStyles.cpp
// FUNCTION: 0x009494E0
static int GFx_ReadFillStyles(GTL::garray<GFxFillStyle> *stylesArg, GFxLoadProcess *pArg, GFxTagType tagTypeArg)
{
    UInt fillStyleCountVar = pArg->ReadU8();
    if (tagTypeArg > GFxTag_DefineShape)
    {
        if (fillStyleCountVar == 0xFF)
            fillStyleCountVar = pArg->ReadU16();
    }
    int offVar = pArg->Tell();

    if (stylesArg)
    {
        pArg->LogParse("  GFx_ReadFillStyles: count = %d\n", fillStyleCountVar);

        UInt baseIndexVar = (UInt)stylesArg->size();
        if (fillStyleCountVar)
            stylesArg->resize(baseIndexVar + fillStyleCountVar);
        for (UInt iVar = 0; iVar < fillStyleCountVar; iVar++)
        {
            pArg->AlignStream();
            (*stylesArg)[baseIndexVar + iVar].Read(pArg, tagTypeArg);
        }
    }
    else if (fillStyleCountVar > 0)
    {
        pArg->LogError("Error: GFx_ReadFillStyles, trying to read %d fillstyles "
                       "into no-style shape\n",
                       fillStyleCountVar);
    }
    return offVar;
}

// FUNCTION: 0x009495E0
static int GFx_ReadLineStyles(GTL::garray<GFxLineStyle> *stylesArg, GFxLoadProcess *pArg, GFxTagType tagTypeArg)
{
    UInt lineStyleCountVar = pArg->ReadU8();

    pArg->LogParse("  GFx_ReadLineStyles: count = %d\n", lineStyleCountVar);

    if (lineStyleCountVar == 0xFF)
    {
        lineStyleCountVar = pArg->ReadU16();
        pArg->LogParse("  GFx_ReadLineStyles: count2 = %d\n", lineStyleCountVar);
    }

    int offVar = pArg->Tell();

    if (stylesArg)
    {
        UInt baseIndexVar = (UInt)stylesArg->size();
        stylesArg->resize(baseIndexVar + lineStyleCountVar);

        for (UInt iVar = 0; iVar < lineStyleCountVar; iVar++)
        {
            pArg->AlignStream();
            (*stylesArg)[baseIndexVar + iVar].Read(pArg, tagTypeArg);
        }
    }
    else if (lineStyleCountVar > 0)
    {
        pArg->LogError("Error: GFx_ReadLineStyles, trying to read %d linestyles "
                       "into no-style shape\n",
                       lineStyleCountVar);
    }
    return offVar;
}

// FUNCTION: 0x00949710 GFxShapeBase::`scalar deleting destructor'

// === FROM GFxPathAllocator.cpp ===

// Slot 5 forwards to the bounds worker (0x00948F80).
// FUNCTION: 0x00949730
void GFxConstShapeNoStyles::ComputeBound(GRectF *out) const
{
    ComputeBoundImpl(out);
}

// FUNCTION: 0x00949740
void GFxConstShapeNoStyles::Read(GFxLoadProcess *pArg, GFxTagType tagTypeArg, UInt lenInBytesArg, bool withStyleArg,
                                 GFxFillStyleArray *fillStylesArg, GFxLineStyleArray *lineStylesArg,
                                 GFxPathAllocator *pathAllocatorArg)
{
    GFxPathAllocator *pathAllocatorVar = pathAllocatorArg ? pathAllocatorArg : pArg->GetPathAllocator();
    GFxStream *inVar = pArg->GetStream();
    GASSERT(pathAllocatorVar);

    int stylesLenVar;
    if (withStyleArg)
    {
        int curOffsetVar = inVar->Tell();

        SetValidBoundsFlag(true);
        inVar->ReadRect(&Bound);

        if ((tagTypeArg == GFxTag_DefineShape4) || (tagTypeArg == GFxTag_DefineFont3))
        {
            GRectF rectBoundVar;
            inVar->ReadRect(&rectBoundVar);
            SetRectBoundsLocal(rectBoundVar);

            inVar->ReadU8();
        }
        else
            SetRectBoundsLocal(Bound);

        GFx_ReadFillStyles(fillStylesArg, pArg, tagTypeArg);
        GFx_ReadLineStyles(lineStylesArg, pArg, tagTypeArg);
        stylesLenVar = inVar->Tell() - curOffsetVar;
        GASSERT((int)stylesLenVar >= 0);
        GASSERT((int)(lenInBytesArg - stylesLenVar) >= 0);
    }
    else
        stylesLenVar = 0;

    UInt shapeLenVar = (UInt)lenInBytesArg - stylesLenVar;
    UInt memBlockSizeVar = shapeLenVar;
    UInt originalShapeLenVar = shapeLenVar;
    memBlockSizeVar += 1;
    UByte athFlagsVar = (UByte)((tagTypeArg > GFxTag_DefineShape) ? GFxSwfPathData::Flags_HasExtendedFillNum : 0);
    if (withStyleArg)
    {
        if (fillStylesArg && fillStylesArg->size() > 0)
        {
            athFlagsVar |= GFxSwfPathData::Flags_HasFillStyles;
            memBlockSizeVar += 2;
        }
        if (lineStylesArg && lineStylesArg->size() > 0)
        {
            athFlagsVar |= GFxSwfPathData::Flags_HasLineStyles;
            memBlockSizeVar += 2;
        }
    }

    UInt geomCntInBytesVar = 4;
    memBlockSizeVar += geomCntInBytesVar * 2;

    UInt memBlockSizeInBytesVar;
    if (memBlockSizeVar < (1U << 8))
        memBlockSizeInBytesVar = 1;
    else if (memBlockSizeVar < (1U << 16))
        memBlockSizeInBytesVar = 2;
    else if (memBlockSizeVar < (1U << 24))
        memBlockSizeInBytesVar = 3;
    else
        memBlockSizeInBytesVar = 4;
    memBlockSizeVar += memBlockSizeInBytesVar;
    athFlagsVar |= ((memBlockSizeInBytesVar - 1) << GFxSwfPathData::Shift_NumBytesInMemCnt) &
                   GFxSwfPathData::Mask_NumBytesInMemCnt;

    UByte *memBlockVar = pathAllocatorVar->AllocRawPath(memBlockSizeVar);
    UByte *trVar = memBlockVar;

    *trVar++ = athFlagsVar;

    trVar += memBlockSizeInBytesVar;

    if (athFlagsVar & GFxSwfPathData::Flags_HasFillStyles)
    {
        UPInt fnVar = fillStylesArg->size();
        GASSERT(fnVar <= 65535);
        *trVar++ = UInt8(fnVar & 0xFF);
        *trVar++ = UInt8((fnVar >> 8) & 0x7F);
    }
    if (athFlagsVar & GFxSwfPathData::Flags_HasLineStyles)
    {
        UPInt fnVar = lineStylesArg->size();
        GASSERT(fnVar <= 65535);
        *trVar++ = UInt8(fnVar & 0xFF);
        *trVar++ = UInt8((fnVar >> 8) & 0x7F);
    }

    inVar->Align();
    inVar->ReadToBuffer(trVar, shapeLenVar);

    Float sfactorVar = 1.0f;
    if (tagTypeArg == GFxTag_DefineFont3)
    {
        sfactorVar = 1.0f / 20.0f;
        Flags2C |= Flags_Sfactor20;
    }

    GFxStream *originalStreamVar = inVar;
    GFxStream ssVar(trVar, shapeLenVar, inVar->GetLog(), inVar->GetParseControl());
    inVar = &ssVar;
    pArg->SetAltStream(inVar);

    inVar->Align();
    int numFillBitsVar = inVar->ReadUInt(4);
    int numLineBitsVar = inVar->ReadUInt(4);

    if (withStyleArg)
        inVar->LogParse("  ShapeCharacter read: nfillbits = %d, nlinebits = %d\n", numFillBitsVar, numLineBitsVar);

    int fillBaseVar = 0;
    int lineBaseVar = 0;
    int moveXVar = 0, moveYVar = 0;
    SInt numMoveBitsVar = 0;
    UInt totalPathsCountVar = 0;
    UInt totalShapesCountVar = 0;
    int curEdgesCountVar = 0;
    int curPathsCountVar = 0;
    bool shapeIsCorruptedVar = false;

    while (!shapeIsCorruptedVar)
    {
        int typeFlagVar = inVar->ReadUInt1();
        if (typeFlagVar == 0)
        {
            int flagsVar = inVar->ReadUInt(5);
            if (flagsVar == 0)
            {
                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }
                break;
            }
            if (flagsVar & 0x01)
            {
                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                numMoveBitsVar = inVar->ReadUInt(5);
                moveXVar = inVar->ReadSInt(numMoveBitsVar);
                moveYVar = inVar->ReadSInt(numMoveBitsVar);

                if (inVar->IsVerboseParseShape())
                    inVar->LogParseShape("  ShapeCharacter read: moveto %4g %4g\n", (Float)moveXVar * sfactorVar,
                                         (Float)moveYVar * sfactorVar);
            }
            if ((flagsVar & 0x02) && numFillBitsVar > 0)
            {
                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                int styleVar = inVar->ReadUInt(numFillBitsVar);
                if (inVar->IsVerboseParseShape())
                {
                    if (styleVar > 0)
                    {
                        styleVar += fillBaseVar;
                    }
                    inVar->LogParseShape("  ShapeCharacter read: fill0 = %d\n", styleVar);
                }
            }
            if ((flagsVar & 0x04) && numFillBitsVar > 0)
            {
                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                int styleVar = inVar->ReadUInt(numFillBitsVar);
                if (inVar->IsVerboseParseShape())
                {
                    if (styleVar > 0)
                    {
                        styleVar += fillBaseVar;
                    }
                    inVar->LogParseShape("  ShapeCharacter read: fill1 = %d\n", styleVar);
                }
            }
            if ((flagsVar & 0x08) && numLineBitsVar > 0)
            {
                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                int styleVar = inVar->ReadUInt(numLineBitsVar);
                if (styleVar > 0)
                {
                    styleVar += lineBaseVar;
                }

                if (inVar->IsVerboseParseShape())
                    inVar->LogParseShape("  ShapeCharacter read: line = %d\n", styleVar);
            }
            if (flagsVar & 0x10)
            {
                GASSERT(tagTypeArg >= 22);

                inVar->LogParse("  ShapeCharacter read: more fill styles\n");

                if (curPathsCountVar > 0)
                {
                    ++totalShapesCountVar;
                    curPathsCountVar = 0;
                }
                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                fillBaseVar = fillStylesArg ? (int)fillStylesArg->size() : 0;
                lineBaseVar = lineStylesArg ? (int)lineStylesArg->size() : 0;

                int foffVar = GFx_ReadFillStyles(fillStylesArg, pArg, tagTypeArg);
                int moffVar = inVar->Tell();
                int loffVar = GFx_ReadLineStyles(lineStylesArg, pArg, tagTypeArg);
                int eoffVar = inVar->Tell();

                if (moffVar != foffVar)
                {
                    if (foffVar > moffVar || UInt(moffVar) > originalShapeLenVar)
                    {
                        shapeIsCorruptedVar = true;
                        break;
                    }
                    else
                    {
                        memmove(trVar + foffVar, trVar + moffVar, loffVar - moffVar);
                        loffVar -= moffVar - foffVar;
                        moffVar = foffVar;
                    }
                }
                if (loffVar != eoffVar)
                {
                    if (loffVar > eoffVar || UInt(eoffVar) > originalShapeLenVar)
                    {
                        shapeIsCorruptedVar = true;
                        break;
                    }
                    else
                    {
                        memmove(trVar + loffVar, trVar + eoffVar, shapeLenVar - eoffVar);
                        shapeLenVar -= eoffVar - loffVar;
                    }
                }
                inVar->SetPosition(loffVar);

                numFillBitsVar = inVar->ReadUInt(4);
                numLineBitsVar = inVar->ReadUInt(4);
            }
        }
        else
        {
            int edgeFlagVar = inVar->ReadUInt1();
            ++curEdgesCountVar;
            if (edgeFlagVar == 0)
            {
                UInt numbitsVar = 2 + inVar->ReadUInt(4);
                SInt cxVar = inVar->ReadSInt(numbitsVar);
                SInt cyVar = inVar->ReadSInt(numbitsVar);
                SInt axVar = inVar->ReadSInt(numbitsVar);
                SInt ayVar = inVar->ReadSInt(numbitsVar);

                if (inVar->IsVerboseParseShape())
                {
                    inVar->LogParseShape("  ShapeCharacter read: curved edge   = %4g %4g "
                                         "- %4g %4g - %4g %4g\n",
                                         (Float)moveXVar * sfactorVar, (Float)moveYVar * sfactorVar,
                                         (Float)(moveXVar + cxVar) * sfactorVar, (Float)(moveYVar + cyVar) * sfactorVar,
                                         (Float)(moveXVar + cxVar + axVar) * sfactorVar,
                                         (Float)(moveYVar + cyVar + ayVar) * sfactorVar);
                }
                moveXVar += axVar + cxVar;
                moveYVar += ayVar + cyVar;
            }
            else
            {
                UInt numbitsVar = 2 + inVar->ReadUInt(4);
                int lineFlagVar = inVar->ReadUInt1();
                SInt dxVar = 0, dyVar = 0;
                if (lineFlagVar)
                {
                    dxVar = inVar->ReadSInt(numbitsVar);
                    dyVar = inVar->ReadSInt(numbitsVar);
                }
                else
                {
                    int vertFlagVar = inVar->ReadUInt1();
                    if (vertFlagVar == 0)
                    {
                        dxVar = inVar->ReadSInt(numbitsVar);
                    }
                    else
                    {
                        dyVar = inVar->ReadSInt(numbitsVar);
                    }
                }

                if (inVar->IsVerboseParseShape())
                {
                    inVar->LogParseShape("  ShapeCharacter read: straight edge = %4g %4g - %4g %4g\n",
                                         (Float)moveXVar * sfactorVar, (Float)moveYVar * sfactorVar,
                                         (Float)(moveXVar + dxVar) * sfactorVar,
                                         (Float)(moveYVar + dyVar) * sfactorVar);
                }
                moveXVar += dxVar;
                moveYVar += dyVar;
            }
        }

        shapeIsCorruptedVar = ((UInt)inVar->Tell() > originalShapeLenVar);
    }

    if (!shapeIsCorruptedVar)
    {
        if (curPathsCountVar > 0)
            ++totalShapesCountVar;

        UInt newMemBlockSizeVar = memBlockSizeVar - (originalShapeLenVar - shapeLenVar);

        UInt maxGeomCntVar = GTL::gmax(totalShapesCountVar, totalPathsCountVar);
        if (maxGeomCntVar < (1U << 8))
            geomCntInBytesVar = 1;
        else if (maxGeomCntVar < (1U << 16))
            geomCntInBytesVar = 2;
        else if (maxGeomCntVar < (1U << 24))
            geomCntInBytesVar = 3;
        else
            geomCntInBytesVar = 4;

        newMemBlockSizeVar = newMemBlockSizeVar - 2 * 4 + 2 * geomCntInBytesVar;
        UByte *geomCntVar = memBlockVar + newMemBlockSizeVar - 2 * geomCntInBytesVar;
        geomCntVar = GFx_WriteUInt(geomCntVar, totalShapesCountVar, geomCntInBytesVar);
        geomCntVar = GFx_WriteUInt(geomCntVar, totalPathsCountVar, geomCntInBytesVar);

        if (memBlockSizeVar > newMemBlockSizeVar)
        {
            pathAllocatorVar->ReallocLastBlock(memBlockVar, memBlockSizeVar, newMemBlockSizeVar);
        }

        UInt offsetVar = 0;

        memBlockVar[offsetVar++] |= ((geomCntInBytesVar - 1) << GFxSwfPathData::Shift_NumBytesInGeomCnt) &
                                    GFxSwfPathData::Mask_NumBytesInGeomCnt;

        GASSERT(newMemBlockSizeVar != 0);
        GFx_WriteUInt(memBlockVar + offsetVar, newMemBlockSizeVar, memBlockSizeInBytesVar);
    }
    else
    {
        inVar->LogWarning("Error: Corrupted shape detected in file %s\n", originalStreamVar->GetFileName().ToCStr());

        UInt offsetVar = 0;
        memBlockVar[offsetVar++] = 0;

        UInt newMemBlockSizeVar = 1 + 1 + 1 + 1 + 1 + 1;
        memBlockVar[offsetVar++] = 0;
        memBlockVar[offsetVar++] = 0;
        memBlockVar[offsetVar++] = 0;
        memBlockVar[offsetVar++] = 0;
        memBlockVar[offsetVar++] = 0;
        if (memBlockSizeVar > newMemBlockSizeVar)
        {
            pathAllocatorVar->ReallocLastBlock(memBlockVar, memBlockSizeVar, newMemBlockSizeVar);
        }
    }
    pPaths = memBlockVar;
    pArg->SetAltStream(NULL);

    UPInt iVar, nVar;

    Flags2C &= (~Flags_TexturedFill);
    if (fillStylesArg)
    {
        for (iVar = 0, nVar = fillStylesArg->size(); iVar < nVar; iVar++)
        {
            if ((*fillStylesArg)[iVar].GetType() != 0)
            {
                Flags2C |= Flags_TexturedFill;
                break;
            }
        }
    }

    if (Flags2C & Flags_StylesSupport)
    {
        Float maxStrokeExtentVar = 1.0f;
        if (lineStylesArg)
        {
            for (iVar = 0, nVar = lineStylesArg->size(); iVar < nVar; iVar++)
                maxStrokeExtentVar = GTL::gmax(maxStrokeExtentVar, (*lineStylesArg)[iVar].GetStrokeExtent());
        }
        SetMaxStrokeExtent(maxStrokeExtentVar);
    }
}

// FUNCTION: 0x0094A1E0
GFxShapeBase::PathsIterator *GFxConstShapeNoStyles::GetPathsIterator() const
{
    return new GFxVirtualPathIterator<GFxConstShapeNoStyles, GFxSwfPathData>(this);
}

// FUNCTION: 0x0094A210
void GFxSwfPathData::PathsIterator::AddForTessellation(GCompoundShape *cs)
{
    EdgesIterator reader(*this);
    Float x, y;
    EdgesIterator::Edge edge;
    reader.GetMoveXY(&x, &y);
    cs->BeginPath((int)Fill0 - 1, (int)Fill1 - 1, (int)Line - 1, x, y);
    while (!reader.IsFinished())
    {
        reader.GetEdge(&edge, false);
        if (edge.Curve)
            cs->AddCurve(edge.Cx, edge.Cy, edge.Ax, edge.Ay);
        else
            cs->AddVertex(edge.Ax, edge.Ay);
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

// FUNCTION: 0x0094A470
void GFxConstShapeCharacterDef::vf11_0094A470(GRectF *out) const
{
    shape.ComputeBoundImpl(out);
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

// FUNCTION: 0x0094A640
void GFxShapeNoStyles::FUN_0094A640(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx, GFxScale9GridInfo *s9g,
                                    Float margin) const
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
    GFxPathData::PathsIterator reader(this);
    UInt end = reader.Count;
    while (reader.CurIndex < end)
    {
        if (reader.IsNewShape())
        {
            const_cast<GFxShapeNoStyles *>(this)->TessellateImpl(mesh, &cs, ctx, s9g);
            cs.RemoveAll();
            if (reader.CurIndex >= end)
                break;
            if (reader.IsNewShape())
                ++reader.CurPathsPtr;
            else
                reader.SkipComplex();
            ++reader.CurIndex;
            reader.CheckPage();
        }
        else
        {
            reader.AddForTessellation(&cs);
        }
        end = reader.Count;
    }
    const_cast<GFxShapeNoStyles *>(this)->TessellateImpl(mesh, &cs, ctx, s9g);
    if (s9g && s9g->ImgAdjustments.size())
    {
        s9g->ComputeImgAdjustMatrices();
        mesh->SetImgAdjustMatrices(s9g->ImgAdjustments);
    }
}

// FUNCTION: 0x0094A7D0
void GFxShapeNoStyles::MakeCompoundShapeImpl(GCompoundShape *cs, Float tolerance) const
{
    cs->RemoveAll();
    cs->SetCurveTolerance(tolerance);
    cs->SetNonZeroFill((Flags2C & 8) != 0);
    GFxPathData::PathsIterator it(this);
    while (!it.IsFinished())
        it.AddForTessellation(cs);
}

// FUNCTION: 0x0094A830
void GFxShapeWithStyles::PreTessellate(Float scale, const GFxRenderConfig &config, Float maxStroke)
{
    bool useEdgeAA;
    UInt key;
    struct
    {
        Float tolerance;
        UInt fillStylesNum;
        Float temp;
    } locals;
    if (config.IsUsingEdgeAA() && (config.IsEdgeAATextured() || !HasTexturedFill()))
    {
        useEdgeAA = true;
        locals.temp = (Float)(scale * 0.8410000205039978);
        locals.temp = locals.temp * locals.temp;
        key = (*(UInt *)&locals.temp >> 23) & 255;
    }
    else
    {
        useEdgeAA = false;
        locals.temp = scale;
        key = (*(UInt *)&locals.temp >> 24) & 127;
    }
    locals.temp = (Float)(20.0 / scale);
    PreTessellatedScaleKey = key;
    locals.tolerance = (Float)(locals.temp * 0.75 * config.GetMaxCurvePixelError());
    GFxMeshSet *mesh = new GFxMeshSet(locals.temp, locals.tolerance, !useEdgeAA, false);
    GCompoundShape cs;
    cs.SetCurveTolerance(locals.tolerance);
    cs.SetNonZeroFill((Flags2C & 8) != 0);
    if (Flags2C & Flags_ValidBounds)
        mesh->SetShapeBounds(Bound, maxStroke);

    GFxPathData::PathsIterator reader(this);

    locals.fillStylesNum = 0;
    const GFxFillStyle *pfillStyles = vf10_00944580(&locals.fillStylesNum);
    UInt end = reader.Count;
    while (reader.CurIndex < end)
    {
        if (reader.IsNewShape())
        {
            locals.temp = (Float)(locals.tolerance * 0.25);
            cs.RemoveShortSegments(locals.temp);
            mesh->AddTessellatedShape(cs, pfillStyles, locals.fillStylesNum, NULL, config);
            cs.RemoveAll();
            if (reader.CurIndex >= end)
                break;
            if (reader.IsNewShape())
                ++reader.CurPathsPtr;
            else
                reader.SkipComplex();
            ++reader.CurIndex;
            reader.CheckPage();
        }
        else
        {
            reader.AddForTessellation(&cs);
        }
        end = reader.Count;
    }
    locals.temp = (Float)(locals.tolerance * 0.25);
    cs.RemoveShortSegments(locals.temp);
    mesh->AddTessellatedShape(cs, pfillStyles, locals.fillStylesNum, NULL, config);
    CachedMeshes[PreTessellatedScaleKey] = mesh;
}

// Builds and stores a pre-tessellated mesh set from a shape and render config.
// From src/ThirdParty_Scaleform/0x0094AA90_FUN_0094AA90.cpp
// FUNCTION: 0x0094AA90
void GFxConstShapeWithStyles::PreTessellate(Float scale, const GFxRenderConfig &config, Float maxStroke)
{
    bool edgeAA;
    UInt key;
    union {
        Float t;
        Float inv;
        volatile Float tolerance;
    } work;
    if (config.IsUsingEdgeAA() && (config.IsEdgeAATextured() || !HasTexturedFill()))
    {
        edgeAA = true;
        work.t = scale * 0.8410000205039978;
        work.t *= work.t;
        key = (*(UInt *)&work.t >> 23) & 255;
    }
    else
    {
        edgeAA = false;
        work.t = scale;
        key = (*(UInt *)&work.t >> 24) & 127;
    }
    work.inv = 20.0 / scale;
    PreTessellatedScaleKey = key;
    Float val = work.inv * 0.75 * config.GetMaxCurvePixelError();
    GFxMeshSet *mesh = new GFxMeshSet(work.inv, val, !edgeAA, false);
    GCompoundShape cs;
    cs.SetCurveTolerance(val);
    cs.SetNonZeroFill(((Flags2C >> 3) & 1) != 0);
    if (Flags2C & Flags_ValidBounds)
        mesh->SetShapeBounds(Bound, maxStroke);
    GFxSwfPathData::PathsIterator iter = GetNativePathsIterator();
    UInt n = 0;
    const GFxFillStyle *p = vf10_00944580(&n);
    while (!iter.IsFinished())
    {
        if (iter.IsNewShape())
        {
            work.tolerance = val * 0.25;
            cs.RemoveShortSegments(work.tolerance);
            mesh->AddTessellatedShape(cs, p, n, 0, config);
            cs.RemoveAll();
            iter.Skip();
        }
        else
            iter.AddForTessellation(&cs);
    }
    work.tolerance = val * 0.25;
    cs.RemoveShortSegments(work.tolerance);
    mesh->AddTessellatedShape(cs, p, n, 0, config);
    CachedMeshes[PreTessellatedScaleKey] = mesh;
}

// FUNCTION: 0x0094ACA0
bool GFxConstShapeNoStyles::PointTestLocalImpl(GFxSwfPathData::PathsIterator &it, const GFxScale9GridInfo *s9g, Float x,
                                               Float y) const
{
    UInt lineStylesNum = 0;
    const GFxLineStyle *plineStyles = vf11_00944580(&lineStylesNum);
    bool hasStrokes = lineStylesNum != 0 && (Flags2C & 0x40) != 0;

    GStroker stroker;
    GCompoundShape cs;
    GCompoundShape strokeShape;

    cs.SetCurveTolerance(20.0f);
    strokeShape.SetCurveTolerance(cs.GetCurveTolerance());

    int styleCount = 0;
    while (!it.IsFinished())
    {
        if (it.IsNewShape())
        {
            if (styleCount)
                return true;
            it.Skip();
            styleCount = 0;
        }
        else
        {
            UInt fill0, fill1, line;
            it.GetStyles(&fill0, &fill1, &line);
            if (line > 0 || (fill0 == 0) != (fill1 == 0))
            {
                GFxSwfPathData::EdgesIterator edgeIt = it.GetEdgesIterator();
                Float ax, ay;
                edgeIt.GetMoveXY(&ax, &ay);
                if (s9g)
                    s9g->Transform(&ax, &ay);
                if (hasStrokes && line > 0)
                    cs.BeginPath(-1, -1, (int)line - 1, ax, ay);

                while (!edgeIt.IsFinished())
                {
                    GFxSwfPathData::EdgesIterator::Edge edge;
                    edgeIt.GetEdge(&edge, false);
                    if (s9g)
                        s9g->Transform(&edge.Ax, &edge.Ay);

                    Float x1 = ax, y1 = ay, x2 = edge.Ax, y2 = edge.Ay;
                    if (edge.Ay < ay)
                    {
                        x1 = edge.Ax;
                        x2 = ax;
                        y1 = edge.Ay;
                        y2 = ay;
                    }

                    if (edge.Curve)
                    {
                        if (s9g)
                            s9g->Transform(&edge.Cx, &edge.Cy);
                        if ((fill0 == 0) != (fill1 == 0))
                        {
                            if (FUN_00945FE0(x1, y1, edge.Cx, edge.Cy, x2, y2, x, y))
                                styleCount ^= 1;
                        }
                    }
                    else
                    {
                        if ((fill0 == 0) != (fill1 == 0))
                        {
                            if (y >= y1 && y < y2)
                            {
                                Float d = (x - x2) * (y2 - y1) - (y - y2) * (x2 - x1);
                                if (d > 0.0f)
                                    styleCount ^= 1;
                            }
                        }
                    }

                    if (hasStrokes && line > 0)
                    {
                        if (edge.Curve)
                            cs.AddCurve(edge.Cx, edge.Cy, edge.Ax, edge.Ay);
                        else
                            cs.AddVertex(edge.Ax, edge.Ay);
                    }

                    ax = edge.Ax;
                    ay = edge.Ay;
                }
            }
            else
            {
                it.SkipComplex();
            }
        }
    }

    if (styleCount)
        return true;

    for (UInt i = 0; i < cs.GetNumPaths(); ++i)
    {
        const GCompoundShape::SPath &path = cs.GetPath(i);
        const GFxLineStyle &style = plineStyles[path.GetLineStyle()];

        Float w = (style.GetWidth() < 20.0) ? 20.0f : (Float)style.GetWidth();
        stroker.SetWidth(w);
        stroker.SetLineJoin(GFx_SWFToFxStroke_LineJoin(style.GetJoin()));
        stroker.SetStartLineCap(GFx_SWFToFxStroke_LineCap(style.GetStartCap()));
        stroker.SetEndLineCap(GFx_SWFToFxStroke_LineCap(style.GetEndCap()));
        if (style.GetJoin() == GFxLineStyle::LineJoin_Miter)
            stroker.SetMiterLimit(style.GetMiterSize());

        strokeShape.RemoveAll();
        stroker.GenerateStroke(path, strokeShape);
        if (strokeShape.PointInShape(x, y, true))
            return true;
    }

    return false;
}

// === FROM GFxPathPacker.cpp ===

extern bool FUN_00945FE0(float x0, float y0, float x1, float y1, float x2, float y2, float x, float y);

// FUNCTION: 0x0094B2E0
bool GFxShapeNoStyles::PointTestLocalImpl(GFxPathData::PathsIterator &it, const GFxScale9GridInfo *s9g, Float x,
                                          Float y) const
{
    UInt lineStylesNum = 0;
    const GFxLineStyle *plineStyles = vf11_00944580(&lineStylesNum);
    bool hasStrokes = lineStylesNum != 0 && (Flags2C & 0x40) != 0;

    GStroker stroker;
    GCompoundShape cs;
    GCompoundShape strokeShape;

    cs.SetCurveTolerance(20.0f);
    strokeShape.SetCurveTolerance(cs.GetCurveTolerance());

    int styleCount = 0;
    while (!it.IsFinished())
    {
        if (it.IsNewShape())
        {
            if (styleCount)
                return true;
            it.Skip();
            styleCount = 0;
        }
        else
        {
            UInt fill0, fill1, line;
            it.GetStyles(&fill0, &fill1, &line);
            UInt b = fill1, a = fill0;
            if (!(line > 0) && ((!a) == (!b)))
            {
                it.SkipComplex();
            }
            else
            {
                GFxPathData::EdgesIterator edgeIt = it.GetEdgesIterator();
                Float ay, ax;
                edgeIt.GetMoveXY(&ax, &ay);
                if (s9g)
                    s9g->Transform(&ax, &ay);
                if (hasStrokes && line > 0)
                    cs.BeginPath(-1, -1, (int)line - 1, ax, ay);

                while (!edgeIt.IsFinished())
                {
                    GFxPathData::EdgesIterator::Edge edge;
                    edgeIt.GetEdge(&edge, false);
                    if (s9g)
                        s9g->Transform(&edge.Ax, &edge.Ay);

                    Float x1 = ax, y1 = ay, x2 = edge.Ax, y2 = edge.Ay;
                    if (edge.Ay < ay)
                    {
                        x1 = edge.Ax;
                        x2 = ax;
                        y1 = edge.Ay;
                        y2 = ay;
                    }

                    if (edge.Curve)
                    {
                        if (s9g)
                            s9g->Transform(&edge.Cx, &edge.Cy);
                        if (((!a) != (!b)) && FUN_00945FE0(x1, y1, edge.Cx, edge.Cy, x2, y2, x, y))
                            styleCount ^= 1;
                    }
                    else if (((!a) != (!b)) && y >= y1 && y < y2)
                    {
                        x1 = (y2 - y1) * (x - x2) - (y - y2) * (x2 - x1);
                        if (x1 > 0.0f)
                            styleCount ^= 1;
                    }

                    if (hasStrokes && line > 0)
                    {
                        if (edge.Curve)
                            cs.AddCurve(edge.Cx, edge.Cy, edge.Ax, edge.Ay);
                        else
                            cs.AddVertex(edge.Ax, edge.Ay);
                    }

                    ax = edge.Ax;
                    ay = edge.Ay;
                }
                it.AdvanceBy(edgeIt);
            }
        }
    }

    if (styleCount)
        return true;

    for (UInt i = 0; i < cs.GetNumPaths(); ++i)
    {
        const GCompoundShape::SPath &path = cs.GetPath(i);
        const GFxLineStyle &style = plineStyles[path.GetLineStyle()];

        Float w = (style.GetWidth() < 20.0) ? 20.0f : (Float)style.GetWidth();
        stroker.SetWidth(w);
        stroker.SetLineJoin(GFx_SWFToFxStroke_LineJoin(style.GetJoin()));
        stroker.SetStartLineCap(GFx_SWFToFxStroke_LineCap(style.GetStartCap()));
        stroker.SetEndLineCap(GFx_SWFToFxStroke_LineCap(style.GetEndCap()));
        if (style.GetJoin() == GFxLineStyle::LineJoin_Miter)
            stroker.SetMiterLimit(style.GetMiterSize());

        strokeShape.RemoveAll();
        stroker.GenerateStroke(path, strokeShape);
        if (strokeShape.PointInShape(x, y, true))
            return true;
    }

    return false;
}

#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094B950
GFxShapeBase::GFxShapeBase() : RefCount(1)
{
    Bound = GRectF(0, 0, 0, 0);
    Flags2C = 0;
    HintedGlyphSize = 0;
    PreTessellatedScaleKey = GFC_MAX_SINT32;
}

// FUNCTION: 0x0094B9A0
void GFxShapeBase::Display(GFxDisplayParams &params, bool edgeAADisabled, GFxCharacter *inst)
{
    const GFxRenderConfig &rconfig = *params.Context.GetRenderConfig();

    bool useEdgeAA = rconfig.IsUsingEdgeAA() && (rconfig.IsEdgeAATextured() || !HasTexturedFill()) && !edgeAADisabled &&
                     params.Context.MaskRenderCount == 0;

    GFxMeshSet *meshSet;
    GPtr<GFxScale9GridInfo> s9g;

    if (inst && inst->DoesScale9GridExist())
        s9g = *inst->GetScale9GridInfo(params.Context.GetPixelScale() * rconfig.GetMaxCurvePixelError());

    if (PreTessellatedScaleKey != GFC_MAX_SINT32 && s9g.GetPtr() == 0)
    {
        meshSet = CachedMeshes[PreTessellatedScaleKey];
        if (meshSet && useEdgeAA == meshSet->IsUsingEdgeAA())
        {
            meshSet->Display(params, false);
            return;
        }
    }

    Float maxScale = params.Mat.GetMaxScale();
    if (fabsf(maxScale) < 1e-6f)
    {
        return;
    }

    bool cxformHasAddAlpha = (fabs(params.Cx.M_[3][1]) >= 1.0f);
    if ((fabs(params.Cx.M_[3][0]) < 0.001f) && !cxformHasAddAlpha && params.Context.MaskRenderCount == 0)
        return;

    Float masterScale = params.Context.GetPixelScale() * maxScale;
    int scaleKey = GFx_ComputeShapeScaleKey(masterScale * rconfig.GetMaxCurvePixelError(), useEdgeAA);

    meshSet = 0;
    Float scale9GridKey[GFxScale9GridInfo::KeySize];
    UInt s9gIdx = ~0U;

    MeshSetPtrArray *cachedMeshesS9g = NULL;
    if ((Flags2C & Flags_S9GSupport) && s9g.GetPtr() && (cachedMeshesS9g = (MeshSetPtrArray *)vf09_004137B0()) != NULL)
    {
        for (int m = CachedMeshes.GetLowerBound(); m <= CachedMeshes.GetUpperBound(); m++)
        {
            delete CachedMeshes[m];
            CachedMeshes[m] = 0;
        }

        s9g->MakeKey(scale9GridKey);
        for (UInt i = 0, n = (UInt)cachedMeshesS9g->size(); i < n; ++i)
        {
            GFxMeshSet *m2 = (*cachedMeshesS9g)[i];
            if (m2->Scale9GridFits(scale9GridKey))
            {
                meshSet = m2;
                s9gIdx = i;
                break;
            }

            if (inst == m2->GetCharacterInstance())
            {
                cachedMeshesS9g->remove(i);
                delete m2;
                break;
            }
        }
    }
    else
    {
        meshSet = CachedMeshes[scaleKey];
    }

    if (meshSet)
    {
        if ((cxformHasAddAlpha && !meshSet->GetAllowCxformAddAlpha()) ||
            (meshSet->IsUsingEdgeAA() != useEdgeAA && !meshSet->HasEdgeAAFailed()) ||
            (rconfig.IsOptimizingTriangles() != meshSet->IsOptimizingTriangles()))
        {
            delete meshSet;
            if (cachedMeshesS9g)
                cachedMeshesS9g->remove(s9gIdx);
            else
                CachedMeshes[scaleKey] = 0;
        }
        else
        {
            meshSet->Display(params, (cachedMeshesS9g != NULL));
            return;
        }
    }

    Float screenPixelSize = 20.0f / masterScale;
    Float curveError = screenPixelSize * 0.75f * rconfig.GetMaxCurvePixelError();
    meshSet = new GFxMeshSet(screenPixelSize, curveError, !useEdgeAA, rconfig.IsOptimizingTriangles());

    meshSet->SetAllowCxformAddAlpha(cxformHasAddAlpha);
    vf04(meshSet, curveError, params.Context, s9g);
    if (cachedMeshesS9g)
    {
        meshSet->SetScale9GridKey(scale9GridKey, inst);
        cachedMeshesS9g->push_back(meshSet);
    }
    else
    {
        CachedMeshes[scaleKey] = meshSet;
    }

    meshSet->Display(params, cachedMeshesS9g != 0);
}

// === FROM GFxConstShapeCharacterDef.cpp ===

// Shared with GFxShapeCharacterDef's slot 2 (0x009106F0).
UInt GFxConstShapeCharacterDef::GetResourceTypeCode() const
{
    return MakeTypeCode(RT_ShapeDef);
}

// Shared with GFxShapeCharacterDef's slot 9 (0x00910930).
void GFxConstShapeCharacterDef::vf09_00910930(const GRectF *bounds)
{
    shape.vf02_00455850(bounds);
}

// FUNCTION: 0x0094BE20
void GFxPathPacker::AddLineTo(SInt x, SInt y, UInt numBits)
{
    if (EdgesIndex < Edges.size())
        Edges[EdgesIndex] = Edge(x, y);
    else
        Edges.push_back(Edge(x, y));
    EdgesIndex++;
    LinesNum++;
    if (numBits > EdgesNumBits)
        EdgesNumBits = (UByte)numBits;
    else if (numBits == 0)
    {
        UInt ax = x == 0 ? 0 : (UInt(GTL::gabs(x)) << 1);
        UInt ay = y == 0 ? 0 : (UInt(GTL::gabs(y)) << 1);
        EdgesNumBits = GTL::gmax(GBitsUtil::BitCount32(ax | ay), EdgesNumBits);
    }
    Ex += x;
    Ey += y;
}

// 0x0094D0C0 is folded with GFxShapeCharacterDef::Display (annotated there).
void GFxConstShapeCharacterDef::Display(GFxDisplayContext &context, GFxCharacter *inst)
{
    shape.Display(context, inst);
}

static __forceinline unsigned SignedMagnitude(int v)
{
    if (v == 0)
        return 0;
    return (v < 0 ? -v : v) * 2;
}

static __forceinline unsigned char MaxByte(unsigned char a, unsigned char b)
{
    return a >= b ? a : b;
}

// Appends a record and updates coordinate totals and bit width.
// From src/ThirdParty_Scaleform/0x0094C030_FUN_0094C030.cpp
// FUNCTION: 0x0094C030
void GFxPathPacker::AddCurve(SInt cx, SInt cy, SInt ax, SInt ay, UInt n)
{
    Edge e(cx, cy, ax, ay);
    if (EdgesIndex < Edges.size())
    {
        Edges[EdgesIndex] = e;
    }
    else
    {
        Edges.push_back(e);
    }
    ++EdgesIndex;
    ++CurvesNum;
    if (n > EdgesNumBits)
        EdgesNumBits = (UByte)n;
    else if (n == 0)
    {
        unsigned aa = SignedMagnitude(cx), bb = SignedMagnitude(cy), cc = SignedMagnitude(ax), dd = SignedMagnitude(ay);
        unsigned v = dd | cc | bb | aa;
        if (v < 0x8000)
        {
            if (v < 0x80)
            {
                if (v < 8)
                {
                    if (v < 2)
                        n = (v < 1 ? 0 : 1);
                    else
                        n = (v < 4 ? 2 : 3);
                }
                else if (v < 0x20)
                    n = (v < 0x10 ? 4 : 5);
                else
                    n = (v < 0x40 ? 6 : 7);
            }
            else if (v < 0x800)
            {
                if (v < 0x200)
                    n = (v < 0x100 ? 8 : 9);
                else
                    n = (v < 0x400 ? 10 : 11);
            }
            else if (v < 0x2000)
                n = (v < 0x1000 ? 12 : 13);
            else
                n = (v < 0x4000 ? 14 : 15);
        }
        else if (v < 0x800000)
        {
            if (v < 0x80000)
            {
                if (v < 0x20000)
                    n = (v < 0x10000 ? 16 : 17);
                else
                    n = (v < 0x40000 ? 18 : 19);
            }
            else if (v < 0x200000)
                n = (v < 0x100000 ? 20 : 21);
            else
                n = (v < 0x400000 ? 22 : 23);
        }
        else if (v < 0x8000000)
        {
            if (v < 0x2000000)
                n = (v < 0x1000000 ? 24 : 25);
            else
                n = (v < 0x4000000 ? 26 : 27);
        }
        else if (v < 0x20000000)
            n = (v < 0x10000000 ? 28 : 29);
        else if (v < 0x40000000)
            n = 30;
        else
            n = (v < 0x80000000u ? 31 : 32);
        n = MaxByte(EdgesNumBits, (unsigned char)n);
        EdgesNumBits = (UByte)n;
    }
    Ex += cx + ax;
    Ey += cy + ay;
}

// Shared with GFxShapeCharacterDef's slot 6 (0x00918320).
GRectF GFxConstShapeCharacterDef::GetRectBoundsLocal() const
{
    GRectF bounds;
    shape.vf01_00948970(&bounds);
    return bounds;
}

// Shared with every constant-zero virtual (0x004137B0).
UInt GFxConstShapeCharacterDef::GetVersion() const
{
    return 0;
}

// Shared with GFxShapeCharacterDef::CreateCharacterInstance (0x0095B9C0).
GFxCharacter *GFxConstShapeCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id,
                                                                 GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
}

const GFxConstShapeWithStyles *GFxConstShapeCharacterDef::vf16_00818630() const
{
    return &shape;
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

// Shared with GFxShapeCharacterDef's slot 19 (0x00910950).
UInt GFxConstShapeCharacterDef::vf19_00910950() const
{
    return shape.vf17();
}

// Shared with GFxShapeCharacterDef's slot 20 (0x00910960).
void GFxConstShapeCharacterDef::vf20_00910960(UInt *a, UInt *b) const
{
    shape.vf18(a, b);
}

// FUNCTION: 0x0094C2E0
void GFxPathPacker::ClosePath()
{
    if (Ex != Ax || Ey != Ay)
    {
        LineToAbs(Ax, Ay);
    }
}

// FUNCTION: 0x0094C300
void GFxConstShapeNoStyles::vf04(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                                 GFxScale9GridInfo *s9g) const
{
    FUN_0094A480(mesh, tolerance, ctx, s9g, g_gfxDefaultCurveError);
}

// FUNCTION: 0x0094C330
void GFxConstShapeNoStyles::MakeCompoundShape(GCompoundShape *cs, Float tolerance) const
{
    MakeCompoundShapeImpl(cs, tolerance);
}

// Virtual slot 3 thunk of GFxConstShapeNoStyles forwarding to
// GFxConstShapeNoStyles::PointTestLocal (0x0094C540).
// FUNCTION: 0x0094C350
void GFxConstShapeNoStyles::Read(GFxLoadProcess *load, GFxTagType tag, UInt size, bool withStyle,
                                 GFxPathAllocator *allocator)
{
    Read(load, tag, size, withStyle, 0, 0, allocator);
}

// FUNCTION: 0x0094C380
GFxShapeNoStyles::GFxShapeNoStyles(UInt pageSize) : PathAllocator(pageSize), Paths()
{
}

// FUNCTION: 0x0094C3B0
const UByte *GFxShapeNoStyles::vf16() const
{
    return reinterpret_cast<const UByte *>(&Paths);
}

// From src/ThirdParty_Scaleform/0x0094C3F0_FUN_0094C3F0.cpp
// FUNCTION: 0x0094C3F0
void GFxShapeNoStyles::vf04(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx, GFxScale9GridInfo *s9g) const
{
    FUN_0094A640(mesh, tolerance, ctx, s9g, g_gfxDefaultCurveError);
}

// From src/ThirdParty_Scaleform/0x0094C420_FUN_0094C420.cpp
// FUNCTION: 0x0094C420
void GFxShapeNoStyles::MakeCompoundShape(GCompoundShape *cs, Float tolerance) const
{
    MakeCompoundShapeImpl(cs, tolerance);
}

// FUNCTION: 0x0094C440
void GFxConstShapeWithStyles::vf04(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                                   GFxScale9GridInfo *s9g) const
{
    FUN_0094A480(mesh, tolerance, ctx, s9g, MaxStrokeExtent);
}

// FUNCTION: 0x0094C470
void GFxShapeWithStyles::vf04(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx, GFxScale9GridInfo *s9g) const
{
    FUN_0094A640(mesh, tolerance, ctx, s9g, MaxStrokeExtent);
}

// === FROM GFxVirtualPathIterator.cpp ===

// FUNCTION: 0x0094C4A0
void GFxShapeCharacterDef::vf12_0094C4A0(int value, Float amount)
{
    shape.MakeCompoundShapeImpl(reinterpret_cast<GCompoundShape *>(value), amount);
}

// FUNCTION: 0x0094C4C0
void GFxShapeCharacterDef::vf10_0094C4C0(Float masterScale, const GFxRenderConfig &config)
{
    shape.PreTessellate(masterScale, config, 100.0f);
}

// FUNCTION: 0x0094C4F0
void GFxConstShapeCharacterDef::vf12_0094C4F0(GCompoundShape *cs, Float tolerance)
{
    shape.MakeCompoundShapeImpl(cs, tolerance);
}

// FUNCTION: 0x0094C510
void GFxConstShapeCharacterDef::vf10_0094C510(Float masterScale, const GFxRenderConfig &config)
{
    shape.PreTessellate(masterScale, config, 100.0f);
}

// === FROM GFxShapeCharacterDef.cpp ===

// Shared with GFxConstShapeCharacterDef::GetBoundsLocal (0x00918370).
GRectF GFxShapeCharacterDef::GetBoundsLocal() const
{
    return shape.Bound;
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

// FUNCTION: 0x0094C720
bool GFxShapeNoStyles::PointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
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
    GFxPathData::PathsIterator it(this);
    bool result = PointTestLocalImpl(it, s9g, pt.x, pt.y);
    if (pinst)
        const_cast<CharAccess *>(static_cast<const CharAccess *>(pinst))->SaveCache(pt.x, pt.y, result);
    if (s9g)
        s9g->Release();
    return result;
}

// From src/ThirdParty_Scaleform/0x0094C8F0_FUN_0094C8F0.cpp
// FUNCTION: 0x0094C8F0
void GFxShapeBase::Display(GFxDisplayContext &context, GFxCharacter *inst)
{
    GFxDisplayParams params(context, inst->GetWorldMatrix(), inst->GetWorldCxform(), inst->GetActiveBlendMode());
    if (Flags2C & Flags_ValidBounds)
    {
        GRectF rect;
        params.Mat.EncloseTransform(&rect, Bound);
        const GRectF &viewport = inst->GetMovieRoot()->VisibleFrameRect;
        if (!viewport.Intersects(rect) && !(context.GetRenderFlags() & GFxRenderConfig::RF_NoViewCull))
            return;
    }
    if (Flags2C & Flags_StylesSupport)
        vf13_00944590(&params.pFillStyles, &params.FillStylesNum, &params.pLineStyles, &params.LineStylesNum);
    Display(params, inst->GetClipDepth() > 0, inst);
}

const GFxShapeWithStyles *GFxShapeCharacterDef::vf16_00818630() const
{
    return &shape;
}

// Shared with GFxConstShapeCharacterDef's slot 17 (0x00945EB0).
void *GFxShapeCharacterDef::vf17_00945EB0() const
{
    return shape.GetPathsIterator();
}

// Shared with GFxConstShapeCharacterDef's slot 18 (0x00910940).
const UByte *GFxShapeCharacterDef::vf18_00910940() const
{
    return shape.vf16();
}

// FUNCTION: 0x0094CA60
GFxPathPacker::GFxPathPacker()
{
    Reset();
}

// FUNCTION: 0x0094CA80
bool GFxConstShapeNoStyles::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    return PointTestLocal(pt, testShape, pinst);
}

// Virtual slot 3 thunk of GFxShapeNoStyles forwarding to
// GFxShapeNoStyles::DefPointTestLocal (0x0094C720).
// FUNCTION: 0x0094CA90
bool GFxShapeNoStyles::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    return PointTestLocal(pt, testShape, pinst);
}

// FUNCTION: 0x0094CAA0
GFxConstShapeWithStyles::GFxConstShapeWithStyles() throw()
{
    Flags2C |= Flags_StylesSupport | Flags_S9GSupport;
    MaxStrokeExtent = 100.0f;
    pPaths = 0;
    pCachedMeshesS9g = 0;
    pFillStyles = 0;
    pLineStyles = 0;
    LineStylesNum = 0;
    FillStylesNum = 0;
    RectBound.SetRect(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x0094CAF0
const GFxFillStyle *GFxConstShapeWithStyles::vf10_00944580(UInt *count) const
{
    *count = FillStylesNum;
    return pFillStyles;
}

// === FROM GFxShapeWithStyles.cpp ===
#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094CB00
const GFxLineStyle *GFxConstShapeWithStyles::vf11_00944580(UInt *count) const
{
    *count = LineStylesNum;
    return pLineStyles;
}

// FUNCTION: 0x0094CB10
void GFxConstShapeWithStyles::vf13_00944590(const GFxFillStyle **fills, UInt *fillCount, const GFxLineStyle **lines,
                                            UInt *lineCount) const
{
    *fills = pFillStyles;
    *fillCount = FillStylesNum;
    *lines = pLineStyles;
    *lineCount = LineStylesNum;
}

// FUNCTION: 0x0094CB40
void GFxConstShapeWithStyles::vf12_009445C0(GFxDisplayParams *params) const
{
    params->pFillStyles = pFillStyles;
    params->pLineStyles = pLineStyles;
    params->FillStylesNum = FillStylesNum;
    params->LineStylesNum = LineStylesNum;
}

// FUNCTION: 0x0094CB60
void GFxConstShapeWithStyles::vf14_00455850(Float value)
{
    MaxStrokeExtent = value;
}

// FUNCTION: 0x0094CB70
void GFxConstShapeWithStyles::vf01_00948970(GRectF *__restrict out) const
{
    out->Left = RectBound.Left;
    out->Top = RectBound.Top;
    out->Right = RectBound.Right;
    out->Bottom = RectBound.Bottom;
}

// FUNCTION: 0x0094CB90
void GFxConstShapeWithStyles::vf02_00455850(const GRectF *in)
{
    RectBound = *in;
}

// FUNCTION: 0x0094CBD0
void *GFxConstShapeWithStyles::vf09_004137B0()
{
    if (!pCachedMeshesS9g)
        pCachedMeshesS9g = new GTL::garray<GFxMeshSet *>;
    return pCachedMeshesS9g;
}

// FUNCTION: 0x0094CC10
void GFxConstShapeWithStyles::Read(GFxLoadProcess *p, GFxTagType tagType, UInt lenInBytes, bool withStyle)
{
    GFxFillStyleArray fillStyles;
    GFxLineStyleArray lineStyles;
    GFxConstShapeNoStyles::Read(p, tagType, lenInBytes, withStyle, &fillStyles, &lineStyles, NULL);
    UInt i = 0;
    if (fillStyles.size())
    {
        FillStylesNum = (UInt)fillStyles.size();
        pFillStyles = (GFxFillStyle *)GALLOC(FillStylesNum * sizeof(GFxFillStyle));
        if (i < FillStylesNum)
        {
            GFxFillStyle *dst = pFillStyles;
            SPInt delta = (SPInt)&fillStyles[0] - (SPInt)pFillStyles;
            do
            {
                if (dst)
                    ::new (dst) GFxFillStyle(*(GFxFillStyle *)((SPInt)dst + delta));
                ++i;
                ++dst;
            } while (i < FillStylesNum);
        }
    }
    i = 0;
    if (lineStyles.size())
    {
        LineStylesNum = (UInt)lineStyles.size();
        pLineStyles = (GFxLineStyle *)GALLOC(LineStylesNum * sizeof(GFxLineStyle));
        if (i < LineStylesNum)
        {
            GFxLineStyle *dst = pLineStyles;
            SPInt delta = (SPInt)&lineStyles[0] - (SPInt)pLineStyles;
            do
            {
                if (dst)
                    ::new (dst) GFxLineStyle(*(GFxLineStyle *)((SPInt)dst + delta));
                ++i;
                ++dst;
            } while (i < LineStylesNum);
        }
    }
}

// FUNCTION: 0x0094CD30
GFxShapeWithStyles::GFxShapeWithStyles(UInt pageSize)
    : GFxShapeNoStyles(pageSize), StyleAllocator(0x1FE2), MaxStrokeExtent(100.0f)
{
    _ReadWriteBarrier();
    Flags2C |= 0xC0;
    pCachedMeshesS9g = 0;
    RectBound.SetRect(0, 0, 0, 0);
}

// FUNCTION: 0x0094CD90
void GFxShapeWithStyles::vf14_00455850(Float amount)
{
    MaxStrokeExtent = amount;
}

// FUNCTION: 0x0094CDA0
Float GFxShapeWithStyles::vf15_00948960() const
{
    return MaxStrokeExtent;
}

// FUNCTION: 0x0094CDB0
const GFxFillStyle *GFxShapeWithStyles::vf10_00944580(UInt *count) const
{
    *count = FillStyles.size();
    return FillStyles.size() > 0 ? &FillStyles[0] : 0;
}

// Shared with every constant-zero virtual (0x004137B0).
UInt GFxShapeCharacterDef::GetVersion() const
{
    return 0;
}

// FUNCTION: 0x0094CDD0
const GFxLineStyle *GFxShapeWithStyles::vf11_00944580(UInt *count) const
{
    *count = LineStyles.size();
    return LineStyles.size() > 0 ? &LineStyles[0] : 0;
}

// FUNCTION: 0x0094CDF0
void GFxShapeWithStyles::vf13_00944590(const GFxFillStyle **fills, UInt *fillCount, const GFxLineStyle **lines,
                                       UInt *lineCount) const
{
    *fillCount = FillStyles.size();
    *lineCount = LineStyles.size();
    *fills = FillStyles.size() > 0 ? &FillStyles[0] : 0;
    *lines = LineStyles.size() > 0 ? &LineStyles[0] : 0;
}

// FUNCTION: 0x0094CE40
void GFxShapeWithStyles::vf12_009445C0(GFxDisplayParams *params) const
{
    params->FillStylesNum = (UInt)FillStyles.size();
    params->LineStylesNum = (UInt)LineStyles.size();
    params->pFillStyles = params->FillStylesNum > 0 ? &FillStyles[0] : NULL;
    params->pLineStyles = params->LineStylesNum > 0 ? &LineStyles[0] : NULL;
}

// FUNCTION: 0x0094CE80
void GFxShapeWithStyles::vf01_00948970(GRectF *__restrict out) const
{
    out->Left = RectBound.Left;
    out->Top = RectBound.Top;
    out->Right = RectBound.Right;
    out->Bottom = RectBound.Bottom;
}

// FUNCTION: 0x0094CEB0
void GFxShapeWithStyles::vf02_00455850(const GRectF *in)
{
    RectBound = *in;
}

void FUN_0094D0E0(void *arrayArg);

// === FROM GFxConstShapeWithStyles.cpp ===

void __cdecl FUN_0094D0E0(void *);

// FUNCTION: 0x0094CEF0
void *GFxShapeWithStyles::vf09_004137B0()
{
    if (!pCachedMeshesS9g)
        pCachedMeshesS9g = new GTL::garray<GFxMeshSet *>;
    return pCachedMeshesS9g;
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

// FUNCTION: 0x0094D0A0
void GFxShapeCharacterDef::SetToImage(GFxImageResource *image, bool bilinear)
{
    shape.SetToImage(image, bilinear);
}

// FUNCTION: 0x0094D0B0
bool GFxShapeCharacterDef::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    return shape.PointTestLocal(pt, testShape, pinst);
}

// FUNCTION: 0x0094D0C0
void GFxShapeCharacterDef::Display(GFxDisplayContext &context, GFxCharacter *inst)
{
    shape.Display(context, inst);
}

// FUNCTION: 0x0094D0D0
bool GFxConstShapeCharacterDef::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    return shape.PointTestLocal(pt, testShape, pinst);
}

// Destroys the entries and frees their array and its storage.
// FUNCTION: 0x0094D0E0
void FUN_0094D0E0(void *arrayArg)
{
    GTL::garray<void *> **array = static_cast<GTL::garray<void *> **>(arrayArg);
    if (*array)
    {
        unsigned count = (*array)->size();
        for (unsigned i = 0; i < count; ++i)
        {
            void *entry = (**array)[i];
            if (entry)
            {
                typedef void(__thiscall * Destroy)(void *, unsigned);
                (*(Destroy **)entry)[0](entry, 1);
            }
        }
        (*array)->clear();
        GTL::garray<void *> *p = *array;
        if (p)
        {
            p->~garray();
            GMemory::Free(p);
        }
        *array = 0;
    }
}

// FUNCTION: 0x0094D180
GFxConstShapeWithStyles::~GFxConstShapeWithStyles()
{
    FUN_0094D0E0(&pCachedMeshesS9g);
    for (UInt i = 0; i < FillStylesNum; ++i)
        pFillStyles[i].~GFxFillStyle();
    GMemory::Free(pFillStyles);
    for (UInt i = 0; i < LineStylesNum; ++i)
        pLineStyles[i].~GFxLineStyle();
    GMemory::Free(pLineStyles);
}

// FUNCTION: 0x0094D200
GFxShapeWithStyles::~GFxShapeWithStyles()
{
    FUN_0094D0E0(&pCachedMeshesS9g);
}

// FUNCTION: 0x0094D260 GFxConstShapeWithStyles::`scalar deleting destructor'

// FUNCTION: 0x0094D280 GFxShapeWithStyles::`scalar deleting destructor'

// FUNCTION: 0x00A55CB0
Float GFxConstShapeWithStyles::vf15_00948960() const
{
    return MaxStrokeExtent;
}

// FUNCTION: 0x00944440 GFxScale9GridInfo::MakeKey

// FUNCTION: 0x00947070 GPodBVector<GPointType,8>::allocateBlock

// FUNCTION: 0x00947160 GCompoundShape::GCompoundShape

// FUNCTION: 0x00947A50 std::garray<GFxPathPacker::Edge>::resize_impl
