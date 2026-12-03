// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUTF8Util.h"
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeWithStyles.h"
#include "gfx/GMath2D.h"
#include "gfx/GRenderer.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxTextLineBuffer.h"
#include "gfx/GFxShapeCharacterDef.h"
#include <new>

template __declspec(noinline) void GTL::garray_base<
    GFxTextLineBuffer::Line *, GTL::garray<GFxTextLineBuffer::Line *> >::insert(UPInt,
                                                                                GFxTextLineBuffer::Line *const &);

#ifdef GFC_BUILD_DEBUG

#endif

const GFxTextLineBuffer::Line *GFxTextLineBuffer::GetLine(UInt lineIdxArg) const
{
    if (lineIdxArg >= Lines.size())
        return NULL;
    const GFxTextLineBuffer::Line *lineVar = Lines[lineIdxArg];
    return lineVar;
}

template <class Matrix> static Float GFx_CalcHeightRatio_Helper(const Matrix &matrix)
{
    Matrix mat2(matrix);
    mat2.M_[0][2] = 0;
    mat2.M_[1][2] = 0;
    GPointF p01 = mat2.Transform(GPointF(0, 1));
    GPointF p10 = mat2.Transform(GPointF(1, 0));
    return fabsf(GMath2D::CalcLinePointDistance(0, 0, p10.x, p10.y, p01.x, p01.y));
}

#if defined(GFC_BUILD_DEBUG) && (defined(DEBUG_LINE_WIDTHS) || defined(DEBUG_VIS_RECT))
static void DrawRect(GRenderer *prenderer, const GRenderer::Matrix &mat, const GRectF &rect, GColor color)
{
    GRenderer::Cxform colorCxform;
    colorCxform.M_[0][0] = (1.0f / 255.0f) * color.GetRed();
    colorCxform.M_[1][0] = (1.0f / 255.0f) * color.GetGreen();
    colorCxform.M_[2][0] = (1.0f / 255.0f) * color.GetBlue();
    colorCxform.M_[3][0] = (1.0f / 255.0f) * color.GetAlpha();
    prenderer->SetCxform(colorCxform);

    GPointF coords[4];
    static const UInt16 indices[6] = {0, 1, 2, 2, 1, 3};

    GRenderer::Matrix m(mat);
    GRectF newRect;
    GFx_RecalculateRectToFit16Bit(m, rect, &newRect);
    prenderer->SetMatrix(m);

    coords[0] = newRect.TopLeft();
    coords[1] = newRect.TopRight();
    coords[2] = newRect.BottomLeft();
    coords[3] = newRect.BottomRight();

    const SInt16 icoords[18] = {

        (SInt16)coords[0].x, (SInt16)coords[0].y, (SInt16)coords[1].x, (SInt16)coords[1].y,
        (SInt16)coords[2].x, (SInt16)coords[2].y, (SInt16)coords[3].x, (SInt16)coords[3].y};

    prenderer->FillStyleColor(GColor(255, 255, 255, 255));
    prenderer->SetVertexData(icoords, 9, GRenderer::Vertex_XY16i);

    prenderer->SetIndexData(indices, 6, GRenderer::Index_16);
    prenderer->DrawIndexedTriList(0, 0, 6, 0, 2);

    prenderer->SetVertexData(0, 0, GRenderer::Vertex_None);
    prenderer->SetIndexData(0, 0, GRenderer::Index_None);
}
#endif
// The function below uses the older SDK shape layout (GFxShapeCharacterDef /
// GFxConstShapeNoStyles); the exe uses GFxShapeBase and its derived classes.
// Kept for reference, not compiled.
#if 0

#endif

void GFxTextLineBuffer::SetHScrollOffset(UInt offsetArg)
{
    Geom.HScrollOffset = offsetArg;
}

#ifdef GFC_BUILD_DEBUG
void GFxTextLineBuffer::Dump() const
{
    printf("Dumping lines...\n");
    printf("VisibleRect: { %f, %f, {%f, %f}}\n", Geom.VisibleRect.Left, Geom.VisibleRect.Top, Geom.VisibleRect.Width(),
           Geom.VisibleRect.Height());
    ConstIterator linesIt = Begin();
    UInt i = 0;
    for (; !linesIt.IsFinished(); ++linesIt)
    {
        const Line &line = *linesIt;
        printf("Line[%d]\n", i++);
        printf("   TextPos = %d, NumGlyphs = %d, Len = %d\n", line.GetTextPos(), line.GetNumGlyphs(),
               line.GetTextLength());
        printf("   Bounds = { %f, %f, {%f, %f}}\n", line.GetOffsetX(), line.GetOffsetY(), Float(line.GetWidth()),
               Float(line.GetHeight()));
    }
    printf("...end\n\n");
}

void GFxTextLineBuffer::CheckIntegrity() const
{
    ConstIterator linesIt = Begin();
    UInt nextpos = 0;
    for (; !linesIt.IsFinished(); ++linesIt)
    {
        const Line &line = *linesIt;
        UInt l = 0;
        GlyphIterator git = const_cast<Line &>(line).Begin();
        for (; !git.IsFinished(); ++git)
        {
            const GFxTextLineBuffer::GlyphEntry &glyph = git.GetGlyph();
            l += glyph.GetLength();
        }
        if (!(line.GetTextPos() == nextpos || line.GetTextPos() == nextpos + 1))
        {
            Dump();
            GASSERT(0);
        }
        nextpos = line.GetTextPos() + l;
    }
}
#endif
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxRandom.h"
#include <windows.h>
#include "GFxResource.h" // verified class header (tools/adopt.py)
#include <string.h>
#include <stddef.h>

class ScaleformWrapper
{
  public:
    void FUN_0099ED30(int);
};

struct Ref
{
    int unk0;
    ScaleformWrapper *unk4;
    int unk8;
    struct Shared *unkC;
    int unk10;
    GFxResource *unk14;
    GFxResource *unk18;
};

struct Shared
{
    int unk0, unk4;
    LONG unk8;
};

struct Entry
{
    short unk0, unk2, unk4;
    unsigned short flags;
};

struct Object
{
    int unk0, unk4;
    void **unk8;
};

// Releases resources described by the flag entries and advances the
// accompanying pointers.

struct DataInit
{
    char data[0x64];
    DataInit();
};

void *__fastcall FUN_009CED80(void *);

// Initializes a Scaleform data structure and its embedded blocks.

int __cdecl FUN_0090B0D0(char *, size_t, const char *, ...);

struct RCPtr
{
    char *data;
    void FUN_0090F6E0(const char *);
};

// Formats an integer in the requested radix and assigns the result.

class GASNumberObject
{
  public:
    char pad0[0x30];
    double value;
    float FUN_00983A20(int value);
    void vfunction2(int a, GASNumberObject *b);
};

struct ScaleformObject
{
    int pad0[12];
    double unk30;
    void FUN_009B2FF0(int param1, int param2);
};

int FUN_009B2E20(double value, int param1, int param2);

// FUNCTION: 0x00922FC0 GFxTextHighlightInfo::GetTextColor
// FUNCTION: 0x00923000 GFxTextHighlightInfo::GetUnderlineColor

// FUNCTION: 0x00972550 GFxTextLineBuffer::GlyphEntry::GetFontSize

// FUNCTION: 0x009725B0 GFxTextLineBuffer::GlyphIterator::operator++

// FUNCTION: 0x00972610 GFxTextLineBuffer::Line::GetBaseLineOffset

// FUNCTION: 0x00973DE0 GFxTextLineBuffer::GlyphIterator::GlyphIterator

// FUNCTION: 0x00973E40 GFxTextLineBuffer::GlyphIterator::GlyphIterator

// FUNCTION: 0x009745D0 GFxTextLineBuffer::Line::Begin

// FUNCTION: 0x00974610 GFxTextLineBuffer::Line::Begin

// FUNCTION: 0x00990840 GFxTextLineBuffer::GlyphEntry::SetFontSize
void (GFxTextLineBuffer::GlyphEntry::*EmitSetGlyphFontSize)(Float) = &GFxTextLineBuffer::GlyphEntry::SetFontSize;

// FUNCTION: 0x009908E0 GFxTextLineBuffer::Line::SetBaseLineOffset
void (GFxTextLineBuffer::Line::*EmitSetLineBaseline)(Float) = &GFxTextLineBuffer::Line::SetBaseLineOffset;

// FUNCTION: 0x00990C20 GFxTextLineBuffer::Line::GetDescent
Float (GFxTextLineBuffer::Line::*EmitGetLineDescent)() const = &GFxTextLineBuffer::Line::GetDescent;

// FUNCTION: 0x009AF220 GFxTextLineBuffer::LineYOffsetComparator::Compare
// FUNCTION: 0x009AF3F0 std::find_lower_bound<GFxTextLineBuffer::LineIndexComparator,std::garray<GFxTextLineBuffer::Line *>,unsigned int>
// FUNCTION: 0x009AF480 std::find_lower_bound<GFxTextLineBuffer::LineYOffsetComparator,std::garray<GFxTextLineBuffer::Line *>,float>
// FUNCTION: 0x009AF820 std::find_nearest_index_in_sorted_array<GFxTextLineBuffer::LineIndexComparator,std::garray<GFxTextLineBuffer::Line *>,unsigned int>
// FUNCTION: 0x009AF850 std::find_nearest_index_in_sorted_array<GFxTextLineBuffer::LineYOffsetComparator,std::garray<GFxTextLineBuffer::Line *>,float>

// FUNCTION: 0x009AF2A0
GFxTextLineBuffer::Line *GFxTextLineBuffer::TextLineAllocator::AllocLine(UInt sizeArg,
                                                                         GFxTextLineBuffer::LineType lineTypeArg)
{

    Line *lineVar = (Line *)GALLOC(sizeArg);
    lineVar->SetMemSize(sizeArg);
    if (lineTypeArg == Line8)
        lineVar->InitLine8();
    else
        lineVar->InitLine32();
    return lineVar;
}

// FUNCTION: 0x009AF320
GFxTextLineBuffer::GFxFormatDataEntry *GFxTextLineBuffer::Line::GetFormatData() const
{
    UByte *pVar = reinterpret_cast<UByte *>(GetGlyphs() + GetNumGlyphs());

    size_t piVar = ((size_t)pVar);
    size_t deltaVar = ((piVar + sizeof(GFxFormatDataEntry *) - 1) & ~(sizeof(GFxFormatDataEntry *) - 1)) - piVar;
    return reinterpret_cast<GFxFormatDataEntry *>(pVar + deltaVar);
}

// FUNCTION: 0x009AF350
bool GFxTextLineBuffer::Line::HasNewLine() const
{
    UInt nVar = GetNumGlyphs();
    if (nVar > 0)
    {
        GlyphEntry *glyphsVar = GetGlyphs();
        return glyphsVar[nVar - 1].IsNewLineChar() && !glyphsVar[nVar - 1].IsEOFChar();
    }
    return false;
}

// FUNCTION: 0x009AF390
UInt GFxTextLineBuffer::CalcLineSize(UInt glyphCountArg, UInt formatDataElementsCountArg,
                                     GFxTextLineBuffer::LineType lineTypeArg)
{
    UInt szVar;
    if (lineTypeArg == Line8)
        szVar = LineData8::GetLineStructSize();
    else
        szVar = LineData32::GetLineStructSize();
    szVar += sizeof(UInt32);
    szVar += sizeof(GlyphEntry) * glyphCountArg;

    szVar = (szVar + sizeof(GFxFormatDataEntry) - 1) & ~(sizeof(GFxFormatDataEntry) - 1);
    szVar += sizeof(GFxFormatDataEntry) * formatDataElementsCountArg;
    return szVar;
}

// FUNCTION: 0x009AF3C0
void GFxTextLineBuffer::ResetCache()
{
    if (pCacheManager)
        pCacheManager->ReleaseBatchPackage(pBatchPackage);
    pBatchPackage = 0;
}

// FUNCTION: 0x009AF3E0
void GFxTextLineBuffer::SetFirstVisibleLine(UInt lineArg)
{
    Geom.FirstVisibleLinePos = lineArg;
    InvalidateCache();
}

// FUNCTION: 0x009AF4E0
GFxTextLineBuffer::Line *GFxTextLineBuffer::GetLine(UInt lineIdxArg)
{
    if (lineIdxArg >= Lines.size())
        return NULL;
    GFxTextLineBuffer::Line *lineVar = Lines[lineIdxArg];
    InvalidateCache();
    return lineVar;
}

// FUNCTION: 0x009AF500
UInt GFxTextLineBuffer::GetVScrollOffsetInTwips() const
{
    Float yOffsetVar = 0;
    if (Geom.FirstVisibleLinePos != 0)
    {

        ConstIterator visItVar = BeginVisible(0);
        ConstIterator linesItVar = Begin();
        if (!visItVar.IsFinished() && !linesItVar.IsFinished())
        {
            yOffsetVar = visItVar->GetOffsetY() - linesItVar->GetOffsetY();
            GASSERT(yOffsetVar >= 0);
        }
    }
    return UInt(yOffsetVar);
}

// FUNCTION: 0x009AF570
bool GFxTextLineBuffer::IsLineVisible(UInt lineIndexArg, Float yOffsetArg) const
{
    const Line &lineVar = *Lines[lineIndexArg];
    if (lineIndexArg == Geom.FirstVisibleLinePos)
    {

        return (lineVar.GetOffsetY() + yOffsetArg <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER / 2);
    }

    return lineIndexArg > Geom.FirstVisibleLinePos &&
           (lineVar.GetOffsetY() + lineVar.GetHeight() + yOffsetArg <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER / 2);
}

// FUNCTION: 0x009AF610
bool GFxTextLineBuffer::IsPartiallyVisible(Float yOffsetArg) const
{
    if (Geom.FirstVisibleLinePos < size())
    {
        const Line &lineVar = *Lines[Geom.FirstVisibleLinePos];
        if (lineVar.GetWidth() != 0 && lineVar.GetHeight() != 0)
        {
            Float lyVar = lineVar.GetOffsetY();
            if ((lyVar + yOffsetArg <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER / 2) &&
                (lyVar + lineVar.GetHeight() + yOffsetArg > Geom.VisibleRect.Height() + GFX_TEXT_GUTTER / 2))
                return true;
        }
    }
    return false;
}

// FUNCTION: 0x009AF6D0
SInt GFxTextLineBuffer::GetMinLineHeight() const
{
    if (size() == 0)
        return 0;
    ConstIterator itVar = Begin();
    SInt minHVar = GFC_MAX_SINT;
    for (; !itVar.IsFinished(); ++itVar)
    {
        const Line &lineVar = *itVar;
        SInt hVar = lineVar.GetHeight();
        if (hVar < minHVar)
            minHVar = hVar;
    }
    return minHVar;
}

// Moves the matrix to the rectangle's origin and scales down a rectangle larger
// than 32767 in either dimension; returns the (clamped) rectangle at the
// origin.
// FUNCTION: 0x009AF720
void GFx_RecalculateRectToFit16Bit(GRenderer::Matrix &matrixArg, const GRectF &srcRectArg, GRectF *destRectArg)
{
    matrixArg.PrependTranslation(srcRectArg.Left, srcRectArg.Top);

    Float xscaleVar = 1, widthVar = srcRectArg.Width();
    if (widthVar > 32767)
    {
        xscaleVar = widthVar / 32767;
        widthVar = 32767;
    }
    Float yscaleVar = 1, heightVar = srcRectArg.Height();
    if (heightVar > 32767)
    {
        yscaleVar = heightVar / 32767;
        heightVar = 32767;
    }
    matrixArg.PrependScaling(xscaleVar, yscaleVar);
    GASSERT(destRectArg);
    destRectArg->Top = destRectArg->Left = 0;
    destRectArg->SetWidth(widthVar);
    destRectArg->SetHeight(heightVar);
}

// FUNCTION: 0x009AF880 GFxLineBufferGeometry::GFxLineBufferGeometry

#pragma inline_depth(0)

void ConstructLineBufferGeometry(void *storage)
{
    ::new (storage) GFxLineBufferGeometry;
}

#pragma inline_depth()

// FUNCTION: 0x009AF8E0
bool GFxTextLineBuffer::DrawMask(GFxDisplayContext &contextArg, const GRenderer::Matrix &matArg, const GRectF &rectArg,
                                 GRenderer::SubmitMaskMode maskModeArg)
{
    GRenderer *rendererVar = contextArg.GetRenderer();

#ifndef DEBUG_MASK
    rendererVar->BeginSubmitMask(maskModeArg);
#else
    GUNUSED(maskModeArg);
#endif

    GPointF coordsVar[4];
    static const UInt16 indices[6] = {0, 1, 2, 2, 1, 3};

#ifdef DEBUG_MASK
    GRenderer::Cxform colorCxform;
    GColor color(255, 0, 0, 128);
    colorCxform.M_[0][0] = (1.0f / 255.0f) * color.GetRed();
    colorCxform.M_[1][0] = (1.0f / 255.0f) * color.GetGreen();
    colorCxform.M_[2][0] = (1.0f / 255.0f) * color.GetBlue();
    colorCxform.M_[3][0] = (1.0f / 255.0f) * color.GetAlpha();
    rendererVar->SetCxform(colorCxform);
#endif
    Matrix mVar(matArg);
    GRectF newRectVar;
    GFx_RecalculateRectToFit16Bit(mVar, rectArg, &newRectVar);
    rendererVar->SetMatrix(mVar);

    coordsVar[0] = newRectVar.TopLeft();
    coordsVar[1] = newRectVar.TopRight();
    coordsVar[2] = newRectVar.BottomLeft();
    coordsVar[3] = newRectVar.BottomRight();

    GRenderer::VertexXY16i icoordsVar[4];
    icoordsVar[0].x = (SInt16)coordsVar[0].x;
    icoordsVar[0].y = (SInt16)coordsVar[0].y;
    icoordsVar[1].x = (SInt16)coordsVar[1].x;
    icoordsVar[1].y = (SInt16)coordsVar[1].y;
    icoordsVar[2].x = (SInt16)coordsVar[2].x;
    icoordsVar[2].y = (SInt16)coordsVar[2].y;
    icoordsVar[3].x = (SInt16)coordsVar[3].x;
    icoordsVar[3].y = (SInt16)coordsVar[3].y;

    rendererVar->FillStyleColor(GColor(255, 255, 255, 255));
    rendererVar->SetVertexData(icoordsVar, 4, GRenderer::Vertex_XY16i);

    rendererVar->SetIndexData(indices, 6, GRenderer::Index_16);
    rendererVar->DrawIndexedTriList(0, 0, 6, 0, 2);

    rendererVar->SetVertexData(0, 0, GRenderer::Vertex_None);
    rendererVar->SetIndexData(0, 0, GRenderer::Index_None);

#ifndef DEBUG_MASK
    rendererVar->EndSubmitMask();
#endif
    return true;
}

// FUNCTION: 0x009AFA30
void GFxTextLineBuffer::DrawUnderline(Float offxArg, Float offyArg, Float singleUnderlineHeightArg,
                                      Float singlePointWidthArg, const GRectF &hscrolledViewRectArg, SInt lineLengthArg,
                                      GFxTextHighlightInfo::UnderlineStyle styleArg, UInt32 colorArg,
                                      const Matrix &globalMatrixDirArg, const Matrix &globalMatrixInvArg)
{

    GPointF topLeftVar = hscrolledViewRectArg.ClampPoint(GPointF(offxArg, offyArg));
    GPointF bottomRightVar;
    if (styleArg == GFxTextHighlightInfo::Underline_Thick || styleArg == GFxTextHighlightInfo::Underline_Thick)
    {
        bottomRightVar =
            hscrolledViewRectArg.ClampPoint(GPointF(offxArg + lineLengthArg, offyArg + singleUnderlineHeightArg * 2));
    }
    else
        bottomRightVar =
            hscrolledViewRectArg.ClampPoint(GPointF(offxArg + lineLengthArg, offyArg + singleUnderlineHeightArg));
    bottomRightVar.x = floorf(bottomRightVar.x + 0.5f);
    bottomRightVar.y = floorf(bottomRightVar.y + 0.5f);

    if (!pUnderlineDrawing)
        pUnderlineDrawing = *new GFxDrawingContext;
    pUnderlineDrawing->SetFill(colorArg);
    Float dashLenVar = (styleArg == GFxTextHighlightInfo::Underline_Dotted) ? 2.f : 1.f;
    switch (styleArg)
    {
    case GFxTextHighlightInfo::Underline_Single:
    case GFxTextHighlightInfo::Underline_Thick:
        pUnderlineDrawing->MoveTo(topLeftVar.x, topLeftVar.y);
        pUnderlineDrawing->LineTo(bottomRightVar.x, topLeftVar.y);
        pUnderlineDrawing->LineTo(bottomRightVar.x, bottomRightVar.y);
        pUnderlineDrawing->LineTo(topLeftVar.x, bottomRightVar.y);
        pUnderlineDrawing->LineTo(topLeftVar.x, topLeftVar.y);
        pUnderlineDrawing->AddPath();
        break;
    case GFxTextHighlightInfo::Underline_Dotted:
    case GFxTextHighlightInfo::Underline_DitheredSingle: {
        for (Float xVar = topLeftVar.x; xVar < bottomRightVar.x; xVar += singlePointWidthArg * dashLenVar * 2)
        {

            GPointF pVar(xVar, bottomRightVar.y);
            pVar = globalMatrixDirArg.Transform(pVar);
            pVar.x = floorf(pVar.x + 0.5f);
            pVar.y = floorf(pVar.y + 0.5f);
            pVar = globalMatrixInvArg.Transform(pVar);
            pVar.x = floorf(pVar.x + 0.5f);
            pVar.y = floorf(pVar.y + 0.5f);
            xVar = pVar.x;

            pUnderlineDrawing->MoveTo(pVar.x, topLeftVar.y);
            pUnderlineDrawing->LineTo(pVar.x + singlePointWidthArg * dashLenVar, topLeftVar.y);
            pUnderlineDrawing->LineTo(pVar.x + singlePointWidthArg * dashLenVar, bottomRightVar.y);
            pUnderlineDrawing->LineTo(pVar.x, bottomRightVar.y);
            pUnderlineDrawing->LineTo(pVar.x, topLeftVar.y);
            pUnderlineDrawing->AddPath();
        }
        break;
    }
    case GFxTextHighlightInfo::Underline_DitheredThick:

        for (int iVar = 0; iVar < 2; ++iVar)
        {
            for (Float xVar = topLeftVar.x + iVar * singlePointWidthArg; xVar < bottomRightVar.x;
                 xVar += singlePointWidthArg * 2)
            {

                GPointF pVar(xVar, topLeftVar.y);
                pVar = globalMatrixDirArg.Transform(pVar);
                pVar.x = floorf(pVar.x + 0.5f);
                pVar.y = floorf(pVar.y + 0.5f);
                pVar = globalMatrixInvArg.Transform(pVar);
                pVar.x = floorf(pVar.x + 0.5f);
                pVar.y = floorf(pVar.y + 0.5f);
                xVar = pVar.x;

                pUnderlineDrawing->MoveTo(pVar.x, pVar.y);
                pUnderlineDrawing->LineTo(pVar.x + singlePointWidthArg, pVar.y);
                pUnderlineDrawing->LineTo(pVar.x + singlePointWidthArg, pVar.y + singleUnderlineHeightArg);
                pUnderlineDrawing->LineTo(pVar.x, pVar.y + singleUnderlineHeightArg);
                pUnderlineDrawing->LineTo(pVar.x, pVar.y);
                pUnderlineDrawing->AddPath();
            }
            topLeftVar.y += singleUnderlineHeightArg;
        }
        break;
    default:
        GASSERT(0);
    }
}

// FUNCTION: 0x009B00E0
GFxTextLineBuffer::Iterator GFxTextLineBuffer::FindLineByTextPos(UPInt textPosArg)
{
    static LineIndexComparator cmp;
    SPInt iVar = GTL::find_nearest_index_in_sorted_array(Lines, (UInt)textPosArg, cmp);
    if (iVar != -1)
    {
        Line *lineVar = Lines[(UInt)iVar];
        UInt textPosArg = lineVar->GetTextPos();
        if (textPosArg >= textPosArg && textPosArg <= textPosArg + lineVar->GetTextLength())
            return Iterator(*this, (UInt)iVar);
    }
    return Iterator();
}

// FUNCTION: 0x009B0180
GFxTextLineBuffer::Iterator GFxTextLineBuffer::FindLineAtYOffset(Float yoffArg)
{

    LineYOffsetComparator cmpVar;
    SPInt iVar = GTL::find_nearest_index_in_sorted_array(Lines, yoffArg, cmpVar);
    if (iVar != -1)
    {
        Line *lineVar = Lines[(UInt)iVar];
        if (yoffArg >= lineVar->GetOffsetY() &&
            yoffArg < lineVar->GetOffsetY() + lineVar->GetHeight() + lineVar->GetLeading())
        {
            return Iterator(*this, (UInt)iVar);
        }
    }
    return Iterator();
}

// FUNCTION: 0x009B03A0
void GFxTextLineBuffer::ReleasePartOfLine(GlyphEntry *glyphsArg, UInt nArg, GFxFormatDataEntry *nextFormatDataArg)
{
    for (UInt iVar = 0; iVar < nArg; ++iVar, ++glyphsArg)
    {
        GlyphEntry *glyphVar = glyphsArg;
        if (glyphVar->IsNextFormat())
        {
            if (glyphVar->IsFmtHasFont())
            {
                GFxFontHandle *fontVar = nextFormatDataArg->pFont;
                fontVar->Release();
                ++nextFormatDataArg;
            }
            if (glyphVar->IsFmtHasColor())
            {
                ++nextFormatDataArg;
            }
            if (glyphVar->IsFmtHasImage())
            {
                GFxTextImageDesc *imageVar = nextFormatDataArg->pImage;
                imageVar->Release();
                ++nextFormatDataArg;
            }
        }
    }
}

// FUNCTION: 0x009B0470
void GFxTextLineBuffer::GlyphInserter::ResetTo(const GlyphInserter &savedPosArg)
{
    GASSERT(savedPosArg.GlyphIndex <= GlyphIndex);
    if (savedPosArg.GlyphIndex < GlyphIndex && GlyphsCount > 0)
    {

        GlyphEntry *glyphsVar = savedPosArg.pGlyphs + savedPosArg.GlyphIndex;
        UInt nVar = GlyphIndex - savedPosArg.GlyphIndex;
        GFxFormatDataEntry *nextFormatDataVar =
            reinterpret_cast<GFxFormatDataEntry *>(savedPosArg.pNextFormatData + savedPosArg.FormatDataIndex);
        ReleasePartOfLine(glyphsVar, nVar, nextFormatDataVar);
    }
    operator=(savedPosArg);
}

// FUNCTION: 0x009B04D0
void GFxTextLineBuffer::Line::Release()
{
    if (!IsInitialized())
        return;

    GlyphEntry *glyphsVar = GetGlyphs();
    UInt nVar = GetNumGlyphs();
    GFxFormatDataEntry *nextFormatDataVar = GetFormatData();
    ReleasePartOfLine(glyphsVar, nVar, nextFormatDataVar);
    SetNumGlyphs(0);
#ifdef GFC_BUILD_DEBUG
    memset(((UByte *)this) + sizeof(MemSize), 0xf0, GetMemSize() - sizeof(MemSize));
#endif
}

// FUNCTION: 0x009B0530
void GFxTextLineBuffer::TextLineAllocator::FreeLine(GFxTextLineBuffer::Line *trArg)
{

    if (trArg)
    {
        trArg->Release();
        GFREE(trArg);
    }
}

// FUNCTION: 0x009B0550
void GFxTextLineBuffer::GlyphIterator::UpdateDesc()
{
    pImage = NULL;
    if (!IsFinished())
    {
        if (pGlyphs->IsNextFormat())
        {
            if (pGlyphs->IsFmtHasFont())
            {
                pFontHandle = pNextFormatData->pFont;
                ++pNextFormatData;
            }
            if (pGlyphs->IsFmtHasColor())
            {
                OrigColor = Color = pNextFormatData->Color;
                ++pNextFormatData;
            }
            if (pGlyphs->IsFmtHasImage())
            {
                pImage = pNextFormatData->pImage;
                ++pNextFormatData;
            }
        }
        if (pGlyphs->IsUnderline())
        {
            UnderlineStyle = GFxTextHighlightInfo::Underline_Single;
            UnderlineColor = Color;
        }
        else
            UnderlineStyle = GFxTextHighlightInfo::Underline_None;

        if (!HighlighterIter.IsFinished())
        {

            const GFxTextHighlightDesc &hdVar = *HighlighterIter;

            Color = OrigColor;
            if ((pGlyphs->GetLength() > 0 || pGlyphs->IsWordWrapSeparator()))
            {
                if (hdVar.Info.HasTextColor())
                    Color = hdVar.Info.GetTextColor().ToColor32();

                if (hdVar.Info.HasUnderlineStyle())
                    UnderlineStyle = hdVar.Info.GetUnderlineStyle();
                if (hdVar.Info.HasUnderlineColor())
                    UnderlineColor = hdVar.Info.GetUnderlineColor().ToColor32();
                else
                    UnderlineColor = Color;
            }
        }
        else
        {
            if (pGlyphs->IsUnderline())
            {
                UnderlineColor = Color;
                UnderlineStyle = GFxTextHighlightInfo::Underline_Single;
            }
        }
    }
}

// From src/ThirdParty_Scaleform/0x009B06C0_FUN_009B06C0.cpp
// FUNCTION: 0x009B06C0 GArrayDataBase<int>::InsertAt
template void GArrayDataBase<int>::InsertAt(UPInt, const int &);

extern GFxRandom::Generator g_gfxRandomGenerator;

// FUNCTION: 0x009B0710
GFxTextLineBuffer::Line *GFxTextLineBuffer::InsertNewLine(UInt lineIdxArg, UInt glyphCountArg,
                                                          UInt formatDataElementsCountArg,
                                                          GFxTextLineBuffer::LineType lineTypeArg)
{
    UInt szVar = CalcLineSize(glyphCountArg, formatDataElementsCountArg, lineTypeArg);
    Line *lineVar = LineAllocator.AllocLine(szVar, lineTypeArg);
    Line *insertionValue = lineVar;
    if (!insertionValue)
        return insertionValue;

    lineVar->SetNumGlyphs(glyphCountArg);
    Lines.insert(lineIdxArg, insertionValue);
    return lineVar;
}

// FUNCTION: 0x009B0780
void GFxTextLineBuffer::Display(GFxDisplayContext &contextArg, const Matrix &matrixArg, const Cxform &cxformArg,
                                bool nextFrameArg, const GFxTextFieldParam &textFieldParamArg,
                                const GFxTextHighlighter *highlighterArg)
{
    GFxTextFieldParam aramVar(textFieldParamArg);

    GRenderer *rendererVar = contextArg.GetRenderer();

    bool dynamicCacheEnabledVar = false;
    bool hasUnderlineVar = false;

    Float maxRasterScaleVar = 1.25f;
    UInt steadyCountVar = 0;
    GFxFontCacheManager *fmVar = contextArg.pFontCacheManager;
    if (fmVar)
    {
        pCacheManager = fmVar->GetImplementation();
        dynamicCacheEnabledVar = fmVar->IsDynamicCacheEnabled();
        maxRasterScaleVar = fmVar->GetMaxRasterScale();
        steadyCountVar = fmVar->GetSteadyCount();
    }
    else
    {
        pCacheManager = 0;
    }

    Matrix matVar(matrixArg);
    matVar.PrependTranslation(-Float(Geom.HScrollOffset), 0);

    Float yOffsetVar = -Float(GetVScrollOffsetInTwips());

    Float heightRatioVar = GFx_CalcHeightRatio_Helper(matrixArg) * PixelsToTwips(contextArg.ViewportMatrix.M_[1][1]);

    if (heightRatioVar < 0.001f)
        heightRatioVar = 0.001f;

    if (steadyCountVar && !aramVar.TextParam.IsOptRead())
    {
        bool animationVar = (matrixArg != Geom.SourceTextMatrix);
        if (animationVar)
        {
            Geom.SteadyCount = 0;
            if (Geom.IsReadability())
            {
                InvalidateCache();
                Geom.ClearReadability();
            }
        }
        else
        {
            if (nextFrameArg)
            {
                Geom.SteadyCount++;
                if (Geom.SteadyCount > steadyCountVar)
                    Geom.SteadyCount = steadyCountVar;
            }
        }
        if (Geom.SteadyCount >= steadyCountVar)
        {
            aramVar.TextParam.SetOptRead(true);
            aramVar.ShadowParam.SetOptRead(true);
            if (!Geom.IsReadability())
            {
                InvalidateCache();
                Geom.SetReadability();
            }
        }
    }

    Matrix displayMatrixVar = matrixArg;
    bool matrixChangedVar = false;
    if (aramVar.TextParam.IsOptRead())
    {
        matrixChangedVar = Geom.SourceTextMatrix.M_[0][0] != matrixArg.M_[0][0] ||
                           Geom.SourceTextMatrix.M_[0][1] != matrixArg.M_[0][1] ||
                           Geom.SourceTextMatrix.M_[1][0] != matrixArg.M_[1][0] ||
                           Geom.SourceTextMatrix.M_[1][1] != matrixArg.M_[1][1] ||
                           Geom.ViewportMatrix != contextArg.ViewportMatrix;

        if (!matrixChangedVar)
        {
            GPointF translVar(
                GPointF(matrixArg.M_[0][2] - Geom.Translation.x, matrixArg.M_[1][2] - Geom.Translation.y));
            Float kxVar = contextArg.ViewportMatrix.M_[0][0];
            Float kyVar = contextArg.ViewportMatrix.M_[1][1];
            displayMatrixVar.M_[0][2] = Geom.Translation.x + floorf(translVar.x * kxVar + 0.5f) / kxVar;
            displayMatrixVar.M_[1][2] = Geom.Translation.y + floorf(translVar.y * kyVar + 0.5f) / kyVar;
        }
    }
    else
    {
        matrixChangedVar = Geom.ViewportMatrix != contextArg.ViewportMatrix;
        if (Geom.NeedsCheckPreciseScale() && heightRatioVar != Geom.HeightRatio)
        {
            matrixChangedVar = true;
        }
    }

    Geom.HeightRatio = heightRatioVar;
    Geom.SourceTextMatrix = matrixArg;
    Geom.ViewportMatrix = contextArg.ViewportMatrix;

    if (highlighterArg)
    {
        hasUnderlineVar = highlighterArg->HasUnderlineHighlight();
        if (!highlighterArg->IsValid())
            InvalidateCache();
    }

    if (IsCacheInvalid() || matrixChangedVar || LastHScrollOffset != Geom.HScrollOffset)
    {
        pUnderlineDrawing = NULL;
    }

    if (IsCacheInvalid() || aramVar != Param || matrixChangedVar || !pBatchPackage || !pCacheManager ||
        contextArg.MaskRenderCount > 0 || LastHScrollOffset != Geom.HScrollOffset ||
        !pCacheManager->VerifyBatchPackage(pBatchPackage, contextArg,
                                           aramVar.TextParam.IsOptRead() ? 0 : heightRatioVar))
    {
        ResetCache();
        ValidateCache();
    }

    LastHScrollOffset = Geom.HScrollOffset;

    UInt numGlyphsInBatchVar = 0;
    if (!pBatchPackage && contextArg.MaskRenderCount == 0)
    {
        ClearBatchHasUnderline();
        Iterator linesItVar = BeginVisible(yOffsetVar);
        Geom.ClearCheckPreciseScale();

        for (; linesItVar.IsVisible(); ++linesItVar)
        {
            GFxTextLineBuffer::Line &lineVar = *linesItVar;
            GFxTextLineBuffer::GlyphIterator glyphItVar = lineVar.Begin();
            for (; !glyphItVar.IsFinished(); ++glyphItVar)
            {
                GFxTextLineBuffer::GlyphEntry &glyphVar = glyphItVar.GetGlyph();
                glyphVar.ClearInBatch();

                if (glyphItVar.IsUnderline())
                    SetBatchHasUnderline();

                if (glyphVar.GetIndex() == ~0u || glyphVar.IsCharInvisible() || glyphItVar.HasImage())
                    continue;

                GFxFontResource *resolvedFontVar = glyphItVar.GetFont();
                GASSERT(resolvedFontVar);

                UInt fontSizeVar = (UInt)glyphVar.GetFontSize();
                if (fontSizeVar == 0)
                    continue;

                const GFxTextureGlyphData *tgdVar = resolvedFontVar->GetTextureGlyphData();
                bool useGlyphTexturesVar = false;
                if (tgdVar)
                {
                    Float textScreenHeightVar = heightRatioVar * fontSizeVar;
                    Float maxGlyphHeightVar = GFxFontPackParams::GetTextureGlyphMaxHeight(resolvedFontVar);
                    useGlyphTexturesVar = ((textScreenHeightVar <= maxGlyphHeightVar * maxRasterScaleVar) ||
                                           resolvedFontVar->GlyphShapesStripped());
                    Geom.SetCheckPreciseScale();
                }
                else if (dynamicCacheEnabledVar && pCacheManager)
                {
                    GRectF bVar;
                    useGlyphTexturesVar =
                        pCacheManager->GlyphFits(resolvedFontVar->GetGlyphBounds(glyphVar.GetIndex(), &bVar),
                                                 fontSizeVar, heightRatioVar, aramVar.TextParam, maxRasterScaleVar);
                }

                if (useGlyphTexturesVar)
                {
                    glyphVar.SetInBatch();
                    ++numGlyphsInBatchVar;
                }
                else
                    Geom.SetCheckPreciseScale();
            }
        }

        Param = aramVar;

        linesItVar = BeginVisible(yOffsetVar);
        GPointF offsetVar = Geom.VisibleRect.TopLeft();
        offsetVar.y += yOffsetVar;

        if (pCacheManager)
        {
            linesItVar.SetHighlighter(highlighterArg);
            pBatchPackage = pCacheManager->CreateBatchPackage(pBatchPackage, linesItVar, contextArg, offsetVar, &Geom,
                                                              aramVar, numGlyphsInBatchVar);
        }
        Geom.Translation.x = matrixArg.M_[0][2];
        Geom.Translation.y = matrixArg.M_[1][2];
    }

    bool maskAppliedVar = false;

    if (pCacheManager)
    {
        pCacheManager->DisplayBatchPackage(pBatchPackage, contextArg, displayMatrixVar, cxformArg);
    }

    if (!pCacheManager || pCacheManager->IsVectorRenderingRequired(pBatchPackage))
    {
        if (IsPartiallyVisible(yOffsetVar))
        {
            maskAppliedVar = ApplyMask(contextArg, matrixArg, Geom.VisibleRect);
        }

        GRenderer::Cxform finalCxformVar = cxformArg;
        GColor revColorVar(0u);
        Iterator linesItVar = BeginVisible(yOffsetVar);
        GRectF glyphBoundsVar;
        for (; linesItVar.IsVisible(); ++linesItVar)
        {
            Line &lineVar = *linesItVar;
            GPointF offsetVar = lineVar.GetOffset();
            offsetVar += Geom.VisibleRect.TopLeft();
            offsetVar.y += yOffsetVar + lineVar.GetBaseLineOffset();
            SInt advanceVar = 0;
            GlyphIterator glyphItVar = lineVar.Begin(highlighterArg);
            for (; !glyphItVar.IsFinished(); ++glyphItVar, offsetVar.x += advanceVar)
            {
                const GlyphEntry &glyphVar = glyphItVar.GetGlyph();

                advanceVar = glyphVar.GetAdvance();
                if (glyphVar.IsInBatch() ||
                    (glyphVar.IsCharInvisible() && !glyphItVar.IsUnderline() && !glyphItVar.HasImage()))
                    continue;

                Float scaleVar = 1.0f;
                Float approxSymWVar = 0;
                UInt indexVar = glyphVar.GetIndex();
                GFxTextImageDesc *imageVar = NULL;
                GFxFontResource *resolvedFontVar = NULL;
                GPtr<GFxShapeBase> glyphShapeVar;

                if (glyphItVar.HasImage())
                {
                    imageVar = glyphItVar.GetImage();
                    approxSymWVar = imageVar->GetScreenWidth();
                }
                else
                {
                    Float fontSizeVar = (Float)PixelsToTwips(glyphVar.GetFontSize());
                    scaleVar = fontSizeVar / 1024.0f;

                    resolvedFontVar = glyphItVar.GetFont();
                    GASSERT(resolvedFontVar);

                    if (pCacheManager)
                    {
                        if (indexVar != ~0u)
                            glyphShapeVar = *(GFxShapeBase *)pCacheManager->GetGlyphShape(
                                resolvedFontVar, indexVar, 0, glyphItVar.IsFauxBold(), glyphItVar.IsFauxItalic(),
                                contextArg.pLog);
                        if (glyphShapeVar)
                            approxSymWVar = glyphShapeVar->Bound.Right * scaleVar;
                    }
                    else
                    {
                        if (indexVar != ~0u)
                            glyphShapeVar = *(GFxShapeBase *)resolvedFontVar->GetGlyphShape(indexVar, 0);

                        if (!IsStaticText())
                        {
                            approxSymWVar = resolvedFontVar->GetGlyphBounds(indexVar, &glyphBoundsVar).Right * scaleVar;
                        }
                        else
                        {
                            approxSymWVar = 0;
                        }
                    }
                }
                Float adjoxVar = offsetVar.x - Geom.HScrollOffset;

                if (!IsStaticText())
                {
                    if (adjoxVar + approxSymWVar < Geom.VisibleRect.Left)
                        continue;

                    if (adjoxVar >= Geom.VisibleRect.Right)
                        break;
                }
                if (glyphItVar.IsUnderline())
                {
                    if (!glyphVar.IsNewLineChar())
                        hasUnderlineVar = true;
                    if (glyphVar.IsCharInvisible())
                        continue;
                }

                if (!maskAppliedVar && !IsStaticText() &&
                    ((adjoxVar < Geom.VisibleRect.Left && adjoxVar + approxSymWVar > Geom.VisibleRect.Left) ||
                     (adjoxVar < Geom.VisibleRect.Right && adjoxVar + approxSymWVar > Geom.VisibleRect.Right)))
                {
                    maskAppliedVar = ApplyMask(contextArg, matrixArg, Geom.VisibleRect);
                }

                Matrix mVar(matVar);
                mVar.PrependTranslation(offsetVar.x, offsetVar.y);

                if (imageVar)
                {
                    if (imageVar->pImageShape)
                    {
                        mVar *= imageVar->Matrix;

                        GFxDisplayParams aramsVar(contextArg, mVar, cxformArg, GRenderer::Blend_None);
                        imageVar->pImageShape->vf12_009445C0(&aramsVar);
                        imageVar->pImageShape->Display(aramsVar, false, 0);
                    }
                    continue;
                }

                GColor colorVar(glyphItVar.GetColor());
                if (colorVar != revColorVar)
                {
                    GRenderer::Cxform colorCxformVar;
                    colorCxformVar.M_[0][0] = (1.0f / 255.0f) * colorVar.GetRed();
                    colorCxformVar.M_[1][0] = (1.0f / 255.0f) * colorVar.GetGreen();
                    colorCxformVar.M_[2][0] = (1.0f / 255.0f) * colorVar.GetBlue();
                    colorCxformVar.M_[3][0] = (1.0f / 255.0f) * colorVar.GetAlpha();

                    finalCxformVar = cxformArg;
                    finalCxformVar.Concatenate(colorCxformVar);
                }

                mVar.PrependScaling(scaleVar);

                if (indexVar == ~0u)
                {
                    rendererVar->SetCxform(cxformArg);
                    rendererVar->SetMatrix(mVar);
                    GColor transformedColorVar = cxformArg.Transform(glyphItVar.GetColor());
                    rendererVar->LineStyleColor(transformedColorVar);

                    static const SInt16 EmptyCharBox[5 * 2] = {32, 32, 480, 32, 480, -656, 32, -656, 32, 32};

                    rendererVar->SetVertexData(EmptyCharBox, 5, GRenderer::Vertex_XY16i);
                    rendererVar->DrawLineStrip(0, 4);
                    rendererVar->SetVertexData(0, 0, GRenderer::Vertex_None);
                }
                else
                {
                    if (glyphShapeVar)
                    {
                        glyphShapeVar->Flags2C |= 8;
                        GFxDisplayParams aramsVar(contextArg, mVar, finalCxformVar, GRenderer::Blend_None);
                        aramsVar.FillStylesNum = 1;
                        aramsVar.pFillStyles = &DummyStyle;

                        glyphShapeVar->Display(aramsVar, false, 0);
                    }
                }
            }
        }
    }

    if ((hasUnderlineVar || HasBatchUnderline()) && !pUnderlineDrawing)
    {
        Iterator linesItVar = BeginVisible(yOffsetVar);

        GRectF hscrolledViewRectVar(Geom.VisibleRect);
        hscrolledViewRectVar.OffsetX(Float(Geom.HScrollOffset));

        for (; linesItVar.IsVisible(); ++linesItVar)
        {
            Line &lineVar = *linesItVar;
            GPointF offsetVar = lineVar.GetOffset();
            offsetVar += Geom.VisibleRect.TopLeft();

            bool newLineVar = true;

            Float offxVar = 0, offyVar = 0, singleUnderlineHeightVar = 0, singlePointWidthVar = 0;
            UInt32 lastColorVar = 0;
            SInt lineLengthVar = 0;
            UInt lastIndexVar = ~0u;
            GFxTextHighlightInfo::UnderlineStyle lastStyleVar = GFxTextHighlightInfo::Underline_None;

            Matrix globalMatrixDirVar;
            Matrix globalMatrixInvVar;
            SInt advanceVar = 0;
            GlyphIterator glyphItVar = lineVar.Begin(highlighterArg);
            for (UInt iVar = 0; !glyphItVar.IsFinished(); ++glyphItVar, offsetVar.x += advanceVar, ++iVar)
            {
                const GlyphEntry &glyphVar = glyphItVar.GetGlyph();

                advanceVar = glyphVar.GetAdvance();
                if (glyphItVar.IsUnderline() && !glyphItVar.HasImage() && !glyphVar.IsNewLineChar())
                {
                    Float adjoxVar = offsetVar.x - Geom.HScrollOffset;

                    if (adjoxVar >= Geom.VisibleRect.Right)
                        break;

                    if (adjoxVar + advanceVar < Geom.VisibleRect.Left)
                        continue;

                    if (newLineVar)
                    {
                        Float descentVar = Float(lineVar.GetHeight() - lineVar.GetBaseLineOffset());
                        offsetVar.y += yOffsetVar + lineVar.GetBaseLineOffset() + descentVar / 2;

                        globalMatrixDirVar = matVar;

                        globalMatrixDirVar.Append(contextArg.ViewportMatrix);
                        globalMatrixInvVar = globalMatrixDirVar;
                        globalMatrixInvVar.Invert();

                        GPointF offset1Var = globalMatrixDirVar.Transform(offsetVar);
                        offset1Var.x = floorf(offset1Var.x + 0.5f);
                        offset1Var.y = floorf(offset1Var.y + 0.5f);
                        offsetVar = globalMatrixInvVar.Transform(offset1Var);
                        offsetVar.x = floorf(offsetVar.x + 0.5f);
                        offsetVar.y = floorf(offsetVar.y + 0.5f);

                        offset1Var.x += 1;
                        offset1Var.y += 1;
                        offset1Var = globalMatrixInvVar.Transform(offset1Var);
                        offset1Var.x = floorf(offset1Var.x + 0.5f);
                        offset1Var.y = floorf(offset1Var.y + 0.5f);

                        singleUnderlineHeightVar = offset1Var.y - offsetVar.y;
                        singlePointWidthVar = offset1Var.x - offsetVar.x;
                        offxVar = offsetVar.x;
                        offyVar = offsetVar.y;

                        newLineVar = false;
                    }

                    UInt32 curColorVar = glyphItVar.GetUnderlineColor().ToColor32();
                    GFxTextHighlightInfo::UnderlineStyle curStyleVar = glyphItVar.GetUnderlineStyle();
                    if (lineLengthVar != 0 &&
                        (lastColorVar != curColorVar || lastIndexVar + 1 != iVar || curStyleVar != lastStyleVar))
                    {
                        DrawUnderline(offxVar, offyVar, singleUnderlineHeightVar, singlePointWidthVar,
                                      hscrolledViewRectVar, lineLengthVar, lastStyleVar, lastColorVar,
                                      globalMatrixDirVar, globalMatrixInvVar);

                        lineLengthVar = 0;
                        offxVar = offsetVar.x;
                    }
                    lineLengthVar += advanceVar;
                    lastColorVar = curColorVar;
                    lastIndexVar = iVar;
                    lastStyleVar = curStyleVar;
                }
            }
            if (lineLengthVar != 0)
            {
                DrawUnderline(offxVar, offyVar, singleUnderlineHeightVar, singlePointWidthVar, hscrolledViewRectVar,
                              lineLengthVar, lastStyleVar, lastColorVar, globalMatrixDirVar, globalMatrixInvVar);
            }
        }
    }
    if (pUnderlineDrawing)
        pUnderlineDrawing->Display(contextArg, matVar, cxformArg, GRenderer::Blend_None, false);

    if (maskAppliedVar)
    {
        RemoveMask(contextArg, matrixArg, Geom.VisibleRect);
    }
}

// FUNCTION: 0x009B23F0
void GFxTextLineBuffer::Scale(Float scaleFactorArg)
{
    Iterator itVar = Begin();
    for (; !itVar.IsFinished(); ++itVar)
    {
        Line &lineVar = *itVar;
        GASSERT(lineVar.IsData32());

        Float newLeadingVar = Float(lineVar.GetLeading()) * scaleFactorArg;
        Float newWVar = Float(lineVar.GetWidth()) * scaleFactorArg;
        Float newHVar = Float(lineVar.GetHeight()) * scaleFactorArg;
        lineVar.SetLeading(SInt(newLeadingVar));
        lineVar.SetDimensions(SInt(newWVar), SInt(newHVar));
        lineVar.SetBaseLineOffset(lineVar.GetBaseLineOffset() * scaleFactorArg);
        lineVar.SetOffsetX(lineVar.GetOffsetX() * scaleFactorArg);
        lineVar.SetOffsetY(lineVar.GetOffsetY() * scaleFactorArg);

        GlyphIterator gitVar = lineVar.Begin();
        for (; !gitVar.IsFinished(); ++gitVar)
        {
            GlyphEntry &geVar = gitVar.GetGlyph();
            Float newAdvVar = Float(geVar.GetAdvance()) * scaleFactorArg;
            geVar.SetAdvance(SInt(newAdvVar));
            geVar.SetFontSize(geVar.GetFontSize() * scaleFactorArg);
        }
    }
    InvalidateCache();
}

// FUNCTION: 0x009B27E0
void GFxTextLineBuffer::RemoveLines(UInt lineIdxArg, UInt numArg)
{
    Iterator itVar = Begin() + lineIdxArg;
    for (UInt iVar = 0; iVar < numArg && !itVar.IsFinished(); ++itVar, ++iVar)
    {
        LineAllocator.FreeLine(itVar.GetPtr());
    }
    Lines.removeMultiple(lineIdxArg, numArg);
}

// FUNCTION: 0x009B28A0
GFxTextLineBuffer::GFxTextLineBuffer()
{
    DummyStyle.SetColor(0xFFFFFFFF);
    Geom.VisibleRect.Clear();
    pBatchPackage = 0;
    pCacheManager = 0;
    LastHScrollOffset = ~0u;
}

// FUNCTION: 0x009B2970
GFxTextLineBuffer::~GFxTextLineBuffer()
{
    if (pCacheManager)
        pCacheManager->ReleaseBatchPackage(pBatchPackage);
    ClearLines();
}
