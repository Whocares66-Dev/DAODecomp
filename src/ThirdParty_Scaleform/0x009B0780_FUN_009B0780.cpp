// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GUTF8Util.h"
#include "gfx/GRenderer.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxTextLineBuffer.h"
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeWithStyles.h"
#include "gfx/GMath2D.h"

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
            const GFxTextHighlightDesc& hdVar = *HighlighterIter;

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

GFxTextLineBuffer::GFxFormatDataEntry* GFxTextLineBuffer::Line::GetFormatData() const
{
    UByte* pVar = reinterpret_cast<UByte*>(GetGlyphs() + GetNumGlyphs());

    size_t piVar = ((size_t)pVar);
    size_t deltaVar = ((piVar + sizeof(GFxFormatDataEntry*) - 1) & ~(sizeof(GFxFormatDataEntry*) - 1)) - piVar;
    return reinterpret_cast<GFxFormatDataEntry*>(pVar + deltaVar);
}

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

void GFxTextLineBuffer::ResetCache()
{
    if (pCacheManager)
    pCacheManager->ReleaseBatchPackage(pBatchPackage);
    pBatchPackage = 0;
}

bool GFxTextLineBuffer::IsLineVisible(UInt lineIndexArg, Float yOffsetArg) const
{
    const Line& lineVar = *Lines[lineIndexArg];
    if (lineIndexArg == Geom.FirstVisibleLinePos)
    {
        return (lineVar.GetOffsetY() + yOffsetArg <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER/2);
    }

    return lineIndexArg > Geom.FirstVisibleLinePos &&
    (lineVar.GetOffsetY() + lineVar.GetHeight() + yOffsetArg <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER/2);
}

bool GFxTextLineBuffer::IsPartiallyVisible(Float yOffsetArg) const
{
    if (Geom.FirstVisibleLinePos < size())
    {
        const Line& lineVar = *Lines[Geom.FirstVisibleLinePos];
        if (lineVar.GetWidth() != 0 && lineVar.GetHeight() != 0)
        {
            Float lyVar = lineVar.GetOffsetY();
            if ((lyVar + yOffsetArg <= Geom.VisibleRect.Height() + GFX_TEXT_GUTTER/2) &&
            (lyVar + lineVar.GetHeight() + yOffsetArg > Geom.VisibleRect.Height() + GFX_TEXT_GUTTER/2))
            return true;
        }
    }
    return false;
}

template<class Matrix>
static Float GFx_CalcHeightRatio(const Matrix& matrix)
{
    Matrix mat2(matrix);
    mat2.M_[0][2] = 0;
    mat2.M_[1][2] = 0;
    GPointF p01 = mat2.Transform(GPointF(0,1));
    GPointF p10 = mat2.Transform(GPointF(1,0));
    return fabsf(GMath2D::CalcLinePointDistance(0, 0, p10.x, p10.y, p01.x, p01.y));
}

// FUNCTION: 0x009B0780
void GFxTextLineBuffer::Display(GFxDisplayContext &contextArg,
const Matrix& matrixArg, const Cxform& cxformArg,
bool nextFrameArg,
const GFxTextFieldParam& textFieldParamArg,
const GFxTextHighlighter* highlighterArg)
{
    GFxTextFieldParam aramVar(textFieldParamArg);

    GRenderer* rendererVar = contextArg.GetRenderer();

    bool dynamicCacheEnabledVar = false;
    bool hasUnderlineVar = false;

    Float maxRasterScaleVar = 1.25f;
    UInt steadyCountVar = 0;
    GFxFontCacheManager* fmVar = contextArg.pFontCacheManager;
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

    Float heightRatioVar = GFx_CalcHeightRatio(matrixArg) *
    PixelsToTwips(contextArg.ViewportMatrix.M_[1][1]);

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
            if(!Geom.IsReadability())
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
            GPointF translVar(GPointF(matrixArg.M_[0][2] - Geom.Translation.x,
            matrixArg.M_[1][2] - Geom.Translation.y));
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

    if (IsCacheInvalid() ||
    matrixChangedVar ||
    LastHScrollOffset != Geom.HScrollOffset)
    {
        pUnderlineDrawing = NULL;
    }

    if (IsCacheInvalid() ||
    aramVar != Param ||
    matrixChangedVar ||
    !pBatchPackage || !pCacheManager ||
    contextArg.MaskRenderCount > 0 ||
    LastHScrollOffset != Geom.HScrollOffset ||
    !pCacheManager->VerifyBatchPackage(pBatchPackage,
    contextArg,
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

        for(; linesItVar.IsVisible(); ++linesItVar)
        {
            GFxTextLineBuffer::Line& lineVar = *linesItVar;
            GFxTextLineBuffer::GlyphIterator glyphItVar = lineVar.Begin();
            for (; !glyphItVar.IsFinished(); ++glyphItVar)
            {
                GFxTextLineBuffer::GlyphEntry& glyphVar = glyphItVar.GetGlyph();
                glyphVar.ClearInBatch();

                if (glyphItVar.IsUnderline())
                SetBatchHasUnderline();

                if (glyphVar.GetIndex() == ~0u || glyphVar.IsCharInvisible() || glyphItVar.HasImage())
                continue;

                GFxFontResource* resolvedFontVar = glyphItVar.GetFont();
                GASSERT(resolvedFontVar);

                UInt fontSizeVar = (UInt)glyphVar.GetFontSize();
                if (fontSizeVar == 0)
                continue;

                const GFxTextureGlyphData* tgdVar = resolvedFontVar->GetTextureGlyphData();
                bool useGlyphTexturesVar = false;
                if (tgdVar)
                {
                    Float textScreenHeightVar = heightRatioVar * fontSizeVar;
                    Float maxGlyphHeightVar = GFxFontPackParams::GetTextureGlyphMaxHeight(resolvedFontVar);
                    useGlyphTexturesVar = ((textScreenHeightVar <= maxGlyphHeightVar * maxRasterScaleVar) ||
                    resolvedFontVar->GlyphShapesStripped());
                    Geom.SetCheckPreciseScale();
                }
                else
                if (dynamicCacheEnabledVar && pCacheManager)
                {
                    GRectF bVar;
                    useGlyphTexturesVar =
                    pCacheManager->GlyphFits(resolvedFontVar->GetGlyphBounds(glyphVar.GetIndex(), &bVar),
                    fontSizeVar,
                    heightRatioVar,
                    aramVar.TextParam,
                    maxRasterScaleVar);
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
            pBatchPackage = pCacheManager->CreateBatchPackage(pBatchPackage,
            linesItVar,
            contextArg,
            offsetVar,
            &Geom,
            aramVar,
            numGlyphsInBatchVar);
        }
        Geom.Translation.x = matrixArg.M_[0][2];
        Geom.Translation.y = matrixArg.M_[1][2];
    }

    bool maskAppliedVar = false;

    if (pCacheManager)
    {
        pCacheManager->DisplayBatchPackage(pBatchPackage,
        contextArg,
        displayMatrixVar,
        cxformArg);
    }

    if (!pCacheManager ||
    pCacheManager->IsVectorRenderingRequired(pBatchPackage))
    {
        if (IsPartiallyVisible(yOffsetVar))
        {
            maskAppliedVar = ApplyMask(contextArg, matrixArg, Geom.VisibleRect);
        }

        GRenderer::Cxform finalCxformVar = cxformArg;
        GColor revColorVar(0u);
        Iterator linesItVar = BeginVisible(yOffsetVar);
        GRectF glyphBoundsVar;
        for(; linesItVar.IsVisible(); ++linesItVar)
        {
            Line& lineVar = *linesItVar;
            GPointF offsetVar = lineVar.GetOffset();
            offsetVar += Geom.VisibleRect.TopLeft();
            offsetVar.y += yOffsetVar + lineVar.GetBaseLineOffset();
            SInt advanceVar = 0;
            GlyphIterator glyphItVar = lineVar.Begin(highlighterArg);
            for (; !glyphItVar.IsFinished(); ++glyphItVar, offsetVar.x += advanceVar)
            {
                const GlyphEntry& glyphVar = glyphItVar.GetGlyph();

                advanceVar = glyphVar.GetAdvance();
                if (glyphVar.IsInBatch() || (glyphVar.IsCharInvisible() && !glyphItVar.IsUnderline() && !glyphItVar.HasImage()))
                continue;

                Float scaleVar = 1.0f;
                Float approxSymWVar = 0;
                UInt indexVar = glyphVar.GetIndex();
                GFxTextImageDesc* imageVar = NULL;
                GFxFontResource* resolvedFontVar = NULL;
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
                        glyphShapeVar = *(GFxShapeBase*)pCacheManager->GetGlyphShape(resolvedFontVar, indexVar, 0,
                        glyphItVar.IsFauxBold(),
                        glyphItVar.IsFauxItalic(),
                        contextArg.pLog);
                        if (glyphShapeVar)
                        approxSymWVar = glyphShapeVar->Bound.Right * scaleVar;
                    }
                    else
                    {
                        if (indexVar != ~0u)
                        glyphShapeVar = *(GFxShapeBase*)resolvedFontVar->GetGlyphShape(indexVar, 0);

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

                    static const SInt16 EmptyCharBox[5 * 2] =
                    {
                        32, 32,
                        480, 32,
                        480, -656,
                        32, -656,
                        32, 32
                    };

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

        for(; linesItVar.IsVisible(); ++linesItVar)
        {
            Line& lineVar = *linesItVar;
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
                const GlyphEntry& glyphVar = glyphItVar.GetGlyph();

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
                        offsetVar.y += yOffsetVar + lineVar.GetBaseLineOffset() + descentVar/2;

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
                        DrawUnderline(offxVar, offyVar, singleUnderlineHeightVar, singlePointWidthVar, hscrolledViewRectVar,
                        lineLengthVar, lastStyleVar, lastColorVar, globalMatrixDirVar, globalMatrixInvVar);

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
