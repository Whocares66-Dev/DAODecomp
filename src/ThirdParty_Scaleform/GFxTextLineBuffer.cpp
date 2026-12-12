// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxTextLineBuffer.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxShapeWithStyles.h"
#include "gfx/GMath2D.h"
#include "gfx/GRenderer.h"

static const GRenderer::VertexXY16i s_emptyCharBox[] = {{32, 32}, {480, 32}, {480, -656}, {32, -656}, {32, 32}};

const GFxTextLineBuffer::Line *GFxTextLineBuffer::GetLine(UInt lineIdxArg) const
{
    if (lineIdxArg >= Lines.size())
        return NULL;
    return Lines[lineIdxArg];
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
        GlyphIterator git(line.GetGlyphs(), line.GetNumGlyphs(), line.GetFormatData());
        for (; !git.IsFinished(); ++git)
        {
            const GlyphEntry &glyph = git.GetGlyph();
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

// FUNCTION: 0x009AF220 GFxTextLineBuffer::LineYOffsetComparator::Compare

// FUNCTION: 0x009AF2A0
GFxTextLineBuffer::Line *GFxTextLineBuffer::TextLineAllocator::AllocLine(UInt size, LineType lineType)
{
    Line *line = static_cast<Line *>(GALLOC(size));
    line->SetMemSize(size);
    if (lineType == Line8)
        line->InitLine8();
    else
        line->InitLine32();
    return line;
}

// FUNCTION: 0x009AF320
GFxTextLineBuffer::GFxFormatDataEntry *GFxTextLineBuffer::Line::GetFormatData() const
{
    // Format entries follow the packed glyph array on a four-byte boundary.
    const UPInt glyphEnd = reinterpret_cast<UPInt>(GetGlyphs() + GetNumGlyphs());
    const UPInt mask = sizeof(GFxFormatDataEntry) - 1;
    return reinterpret_cast<GFxFormatDataEntry *>((glyphEnd + mask) & ~mask);
}

// FUNCTION: 0x009AF350
bool GFxTextLineBuffer::Line::HasNewLine() const
{
    const UInt count = GetNumGlyphs();
    if (count > 0)
    {
        const GlyphEntry &last = GetGlyphs()[count - 1];
        return last.IsNewLineChar() && !last.IsEOFChar();
    }
    return false;
}

// FUNCTION: 0x009AF390
UInt GFxTextLineBuffer::CalcLineSize(UInt glyphCount, UInt formatCount, LineType lineType)
{
    UInt size = (lineType == Line8) ? LineData8::GetLineStructSize() : LineData32::GetLineStructSize();
    size += sizeof(UInt32);
    size += sizeof(GlyphEntry) * glyphCount;

    const UInt mask = sizeof(GFxFormatDataEntry) - 1;
    size = (size + mask) & ~mask;
    return size + sizeof(GFxFormatDataEntry) * formatCount;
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

// FUNCTION: 0x009AF3F0 std::find_lower_bound<GFxTextLineBuffer::LineIndexComparator,std::garray<GFxTextLineBuffer::Line *>,unsigned int>

// FUNCTION: 0x009AF480 std::find_lower_bound<GFxTextLineBuffer::LineYOffsetComparator,std::garray<GFxTextLineBuffer::Line *>,float>

// FUNCTION: 0x009AF4E0
GFxTextLineBuffer::Line *GFxTextLineBuffer::GetLine(UInt lineIdxArg)
{
    if (lineIdxArg >= Lines.size())
        return NULL;
    Line *lineVar = Lines[lineIdxArg];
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
        return lineVar.GetOffsetY() + yOffsetArg <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER / 2;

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

// FUNCTION: 0x009AF820 std::find_nearest_index_in_sorted_array<GFxTextLineBuffer::LineIndexComparator,std::garray<GFxTextLineBuffer::Line *>,unsigned int>

// FUNCTION: 0x009AF850 std::find_nearest_index_in_sorted_array<GFxTextLineBuffer::LineYOffsetComparator,std::garray<GFxTextLineBuffer::Line *>,float>

// FUNCTION: 0x009AF880 GFxLineBufferGeometry::GFxLineBufferGeometry

// FUNCTION: 0x009AF8E0
bool GFxTextLineBuffer::DrawMask(GFxDisplayContext &context, const GRenderer::Matrix &matrix, const GRectF &rect,
                                 GRenderer::SubmitMaskMode maskMode)
{
    GRenderer *renderer = context.GetRenderer();

#ifndef DEBUG_MASK
    renderer->BeginSubmitMask(maskMode);
#else
    GUNUSED(maskMode);
#endif

    static const UInt16 indices[6] = {0, 1, 2, 2, 1, 3};

#ifdef DEBUG_MASK
    GRenderer::Cxform colorCxform;
    GColor color(255, 0, 0, 128);
    colorCxform.M_[0][0] = (1.0f / 255.0f) * color.GetRed();
    colorCxform.M_[1][0] = (1.0f / 255.0f) * color.GetGreen();
    colorCxform.M_[2][0] = (1.0f / 255.0f) * color.GetBlue();
    colorCxform.M_[3][0] = (1.0f / 255.0f) * color.GetAlpha();
    renderer->SetCxform(colorCxform);
#endif
    Matrix maskMatrix(matrix);
    GRectF maskRect;
    GFx_RecalculateRectToFit16Bit(maskMatrix, rect, &maskRect);
    renderer->SetMatrix(maskMatrix);

    const GPointF corners[] = {maskRect.TopLeft(), maskRect.TopRight(), maskRect.BottomLeft(), maskRect.BottomRight()};
    const GRenderer::VertexXY16i vertices[] = {{SInt16(corners[0].x), SInt16(corners[0].y)},
                                               {SInt16(corners[1].x), SInt16(corners[1].y)},
                                               {SInt16(corners[2].x), SInt16(corners[2].y)},
                                               {SInt16(corners[3].x), SInt16(corners[3].y)}};

    renderer->FillStyleColor(GColor(255, 255, 255, 255));
    renderer->SetVertexData(vertices, 4, GRenderer::Vertex_XY16i);

    renderer->SetIndexData(indices, 6, GRenderer::Index_16);
    renderer->DrawIndexedTriList(0, 0, 6, 0, 2);

    renderer->SetVertexData(0, 0, GRenderer::Vertex_None);
    renderer->SetIndexData(0, 0, GRenderer::Index_None);

#ifndef DEBUG_MASK
    renderer->EndSubmitMask();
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
    if (styleArg != GFxTextHighlightInfo::Underline_Thick)
        bottomRightVar =
            hscrolledViewRectArg.ClampPoint(GPointF(offxArg + lineLengthArg, offyArg + singleUnderlineHeightArg));
    else
        bottomRightVar =
            hscrolledViewRectArg.ClampPoint(GPointF(offxArg + lineLengthArg, offyArg + singleUnderlineHeightArg * 2));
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
GFxTextLineBuffer::Iterator GFxTextLineBuffer::FindLineByTextPos(UPInt textPos)
{
    static LineIndexComparator cmp;
    const SPInt index = GTL::find_nearest_index_in_sorted_array(Lines, textPos, cmp);
    if (index != -1)
    {
        const Line *line = Lines[UInt(index)];
        // Reject a line whose end wraps around its unsigned start position.
        const UInt start = line->GetTextPos();
        if (start <= start + line->GetTextLength())
            return Iterator(*this, UInt(index));
    }
    return Iterator();
}

// FUNCTION: 0x009B0180
GFxTextLineBuffer::Iterator GFxTextLineBuffer::FindLineAtYOffset(Float yOffset)
{
    LineYOffsetComparator cmp;
    const SPInt index = GTL::find_nearest_index_in_sorted_array(Lines, yOffset, cmp);
    if (index != -1)
    {
        const Line *line = Lines[UInt(index)];
        if (yOffset >= line->GetOffsetY() && yOffset < line->GetOffsetY() + line->GetHeight() + line->GetLeading())
        {
            return Iterator(*this, UInt(index));
        }
    }
    return Iterator();
}

// FUNCTION: 0x009B0260 GFx_CalcHeightRatio<GMatrix2D>
template <class Matrix> static Float GFx_CalcHeightRatio(const Matrix &matrix)
{
    Matrix mat2(matrix);
    mat2.M_[0][2] = 0;
    mat2.M_[1][2] = 0;
    GPointF p01 = mat2.Transform(GPointF(0, 1));
    GPointF p10 = mat2.Transform(GPointF(1, 0));
    return fabsf(GMath2D::CalcLinePointDistance(0, 0, p10.x, p10.y, p01.x, p01.y));
}

// FUNCTION: 0x009B03A0
void GFxTextLineBuffer::ReleasePartOfLine(GlyphEntry *glyph, UInt count, GFxFormatDataEntry *format)
{
    for (UInt i = 0; i < count; ++i, ++glyph)
    {
        if (!glyph->IsNextFormat())
            continue;

        if (glyph->IsFmtHasFont())
        {
            format->pFont->Release();
            ++format;
        }
        if (glyph->IsFmtHasColor())
            ++format;
        if (glyph->IsFmtHasImage())
        {
            format->pImage->Release();
            ++format;
        }
    }
}

// FUNCTION: 0x009B0470
void GFxTextLineBuffer::GlyphInserter::ResetTo(const GlyphInserter &saved)
{
    GASSERT(saved.GlyphIndex <= GlyphIndex);
    if (saved.GlyphIndex < GlyphIndex && GlyphsCount > 0)
    {
        GlyphEntry *glyphs = saved.pGlyphs + saved.GlyphIndex;
        const UInt count = GlyphIndex - saved.GlyphIndex;
        GFxFormatDataEntry *format = saved.pNextFormatData + saved.FormatDataIndex;
        ReleasePartOfLine(glyphs, count, format);
    }
    *this = saved;
}

// FUNCTION: 0x009B04D0
void GFxTextLineBuffer::Line::Release()
{
    if (!IsInitialized())
        return;

    GlyphEntry *glyphs = GetGlyphs();
    const UInt count = GetNumGlyphs();
    GFxFormatDataEntry *format = GetFormatData();
    ReleasePartOfLine(glyphs, count, format);
    SetNumGlyphs(0);
#ifdef GFC_BUILD_DEBUG
    void *data = IsData8() ? static_cast<void *>(&Data8) : &Data32;
    memset(data, 0xf0, GetMemSize() - sizeof(MemSize));
#endif
}

// FUNCTION: 0x009B0530
void GFxTextLineBuffer::TextLineAllocator::FreeLine(Line *line)
{
    if (!line)
        return;

    line->Release();
    GFREE(line);
}

// FUNCTION: 0x009B0550
void GFxTextLineBuffer::GlyphIterator::UpdateDesc()
{
    pImage = NULL;
    if (IsFinished())
        return;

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
        const GFxTextHighlightDesc &highlight = *HighlighterIter;

        Color = OrigColor;
        if (pGlyphs->GetLength() > 0 || pGlyphs->IsWordWrapSeparator())
        {
            if (highlight.Info.HasTextColor())
                Color = highlight.Info.GetTextColor().ToColor32();

            if (highlight.Info.HasUnderlineStyle())
                UnderlineStyle = highlight.Info.GetUnderlineStyle();
            if (highlight.Info.HasUnderlineColor())
                UnderlineColor = highlight.Info.GetUnderlineColor().ToColor32();
            else
                UnderlineColor = Color;
        }
    }
    else if (pGlyphs->IsUnderline())
    {
        UnderlineColor = Color;
        UnderlineStyle = GFxTextHighlightInfo::Underline_Single;
    }
}

// FUNCTION: 0x009B06C0 std::garray_base<GFxTextLineBuffer::Line *,std::garray<GFxTextLineBuffer::Line *> >::insert
template __declspec(noinline) void GTL::garray_base<
    GFxTextLineBuffer::Line *, GTL::garray<GFxTextLineBuffer::Line *> >::insert(UPInt,
                                                                                GFxTextLineBuffer::Line *const &);

// FUNCTION: 0x009B0710
GFxTextLineBuffer::Line *GFxTextLineBuffer::InsertNewLine(UInt lineIndex, UInt glyphCount, UInt formatCount,
                                                          LineType lineType)
{
    const UInt size = CalcLineSize(glyphCount, formatCount, lineType);
    Line *line = LineAllocator.AllocLine(size, lineType);
    if (!line)
        return NULL;

    line->SetNumGlyphs(glyphCount);
    Lines.insert(lineIndex, line);
    return line;
}

// FUNCTION: 0x009B0780
void GFxTextLineBuffer::Display(GFxDisplayContext &contextArg, const Matrix &matrixArg, const Cxform &cxformArg,
                                bool nextFrameArg, const GFxTextFieldParam &textFieldParamArg,
                                const GFxTextHighlighter *highlighterArg)
{
    GFxTextFieldParam params(textFieldParamArg);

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

    Float heightRatioVar = GFx_CalcHeightRatio(matrixArg) * PixelsToTwips(contextArg.ViewportMatrix.M_[1][1]);

    if (heightRatioVar < 0.001f)
        heightRatioVar = 0.001f;

    if (steadyCountVar && !params.TextParam.IsOptRead())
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
            params.TextParam.SetOptRead(true);
            params.ShadowParam.SetOptRead(true);
            if (!Geom.IsReadability())
            {
                InvalidateCache();
                Geom.SetReadability();
            }
        }
    }

    Matrix displayMatrixVar = matrixArg;
    bool matrixChangedVar = false;
    if (params.TextParam.IsOptRead())
    {
        matrixChangedVar = Geom.SourceTextMatrix.M_[0][0] != matrixArg.M_[0][0] ||
                           Geom.SourceTextMatrix.M_[0][1] != matrixArg.M_[0][1] ||
                           Geom.SourceTextMatrix.M_[1][0] != matrixArg.M_[1][0] ||
                           Geom.SourceTextMatrix.M_[1][1] != matrixArg.M_[1][1] ||
                           Geom.ViewportMatrix != contextArg.ViewportMatrix;

        if (!matrixChangedVar)
        {
            GPointF translation(matrixArg.M_[0][2] - Geom.Translation.x, matrixArg.M_[1][2] - Geom.Translation.y);
            Float kxVar = contextArg.ViewportMatrix.M_[0][0];
            Float kyVar = contextArg.ViewportMatrix.M_[1][1];
            displayMatrixVar.M_[0][2] = Geom.Translation.x + floorf(translation.x * kxVar + 0.5f) / kxVar;
            displayMatrixVar.M_[1][2] = Geom.Translation.y + floorf(translation.y * kyVar + 0.5f) / kyVar;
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

    if (IsCacheInvalid() || params != Param || matrixChangedVar || !pBatchPackage || !pCacheManager ||
        contextArg.MaskRenderCount > 0 || LastHScrollOffset != Geom.HScrollOffset ||
        !pCacheManager->VerifyBatchPackage(pBatchPackage, contextArg,
                                           params.TextParam.IsOptRead() ? 0 : heightRatioVar))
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
            Line &lineVar = *linesItVar;
            GlyphIterator glyphItVar = lineVar.Begin();
            for (; !glyphItVar.IsFinished(); ++glyphItVar)
            {
                GlyphEntry &glyphVar = glyphItVar.GetGlyph();
                glyphVar.ClearInBatch();

                if (glyphItVar.IsUnderline())
                    SetBatchHasUnderline();

                if (glyphVar.GetIndex() == ~0u || glyphVar.IsCharInvisible() || glyphItVar.HasImage())
                    continue;

                GFxFontResource *resolvedFontVar = glyphItVar.GetFont();
                GASSERT(resolvedFontVar);

                UInt fontSizeVar = UInt(glyphVar.GetFontSize());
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
                                                 fontSizeVar, heightRatioVar, params.TextParam, maxRasterScaleVar);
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

        Param = params;

        linesItVar = BeginVisible(yOffsetVar);
        GPointF offsetVar = Geom.VisibleRect.TopLeft();
        offsetVar.y += yOffsetVar;

        if (pCacheManager)
        {
            linesItVar.SetHighlighter(highlighterArg);
            pBatchPackage = pCacheManager->CreateBatchPackage(pBatchPackage, linesItVar, contextArg, offsetVar, &Geom,
                                                              params, numGlyphsInBatchVar);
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
        const GColor initialColor(0u);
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
                    Float fontSizeVar = PixelsToTwips(glyphVar.GetFontSize());
                    scaleVar = fontSizeVar / 1024.0f;

                    resolvedFontVar = glyphItVar.GetFont();
                    GASSERT(resolvedFontVar);

                    if (pCacheManager)
                    {
                        if (indexVar != ~0u)
                            glyphShapeVar =
                                *pCacheManager->GetGlyphShape(resolvedFontVar, indexVar, 0, glyphItVar.IsFauxBold(),
                                                              glyphItVar.IsFauxItalic(), contextArg.pLog);
                        if (glyphShapeVar)
                            approxSymWVar = glyphShapeVar->Bound.Right * scaleVar;
                    }
                    else
                    {
                        if (indexVar != ~0u)
                            glyphShapeVar = *resolvedFontVar->GetGlyphShape(indexVar, 0);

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

                        GFxDisplayParams displayParams(contextArg, mVar, cxformArg, GRenderer::Blend_None);
                        imageVar->pImageShape->vf12_009445C0(&displayParams);
                        imageVar->pImageShape->Display(displayParams, false, 0);
                    }
                    continue;
                }

                GColor colorVar(glyphItVar.GetColor());
                if (colorVar != initialColor)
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

                    rendererVar->SetVertexData(s_emptyCharBox, 5, GRenderer::Vertex_XY16i);
                    rendererVar->DrawLineStrip(0, 4);
                    rendererVar->SetVertexData(0, 0, GRenderer::Vertex_None);
                }
                else
                {
                    if (glyphShapeVar)
                    {
                        glyphShapeVar->Flags2C |= 8; // Use the non-zero winding rule for glyph fills.
                        GFxDisplayParams displayParams(contextArg, mVar, finalCxformVar, GRenderer::Blend_None);
                        displayParams.FillStylesNum = 1;
                        displayParams.pFillStyles = &DummyStyle;

                        glyphShapeVar->Display(displayParams, false, 0);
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
