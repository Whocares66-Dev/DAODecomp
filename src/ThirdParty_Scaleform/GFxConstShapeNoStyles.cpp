// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShape.h"
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxVirtualPathIterator.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFile.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxMesh.h"
#include "gfx/GStroker.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxScale9Grid.h"
#include "gfx/GRenderer.h"
#include <new>

extern const double g_gfxDefaultScale;

extern const float g_gfxDefaultCurveError;

#pragma inline_depth(0)
GRenderer::FillTexture *EmitGRenderer_FillTextureCtor(void *mem)
{
    return ::new (mem) GRenderer::FillTexture();
}

#pragma inline_depth()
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

// FUNCTION: 0x00944840
static UInt32 GFx_ComputeBernsteinHash(const void *bufArg, UInt sizeArg, UInt32 seedArg = 5381)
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

// Splits at an interior Y extremum before testing the two crossings.
// FUNCTION: 0x00945FE0
bool FUN_00945FE0(float x0, float y0, float x1, float y1, float x2, float y2, float x, float y)
{
    if (y1 >= y0 && y1 <= y2)
        return FUN_00944630(x0, y0, x1, y1, x2, y2, x, y);

    float t = y1 + y1 - y0 - y2;
    if (t == 0.0f)
        t = float(g_gfxDefaultScale);
    else
        t = (y1 - y0) / t;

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

// The exe shares these two with other identical functions (0x004431A0, 0x004137B0).
const UByte *GFxConstShapeNoStyles::vf16() const
{
    return pPaths;
}

UInt GFxConstShapeNoStyles::vf17() const
{
    return 0;
}

// FUNCTION: 0x009478A0 std::garray<GFxFillStyle>::resize_impl

// FUNCTION: 0x00947970 std::garray<GFxLineStyle>::resize_impl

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
