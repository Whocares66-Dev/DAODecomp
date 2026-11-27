// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxFontCacheManager.h"

// From src/ThirdParty_Scaleform/0x00972640_FUN_00972640.cpp
// FUNCTION: 0x00972640
void GFxFontCacheManagerImpl::Init(const GFxFontCacheManager::TextureConfig& config)
{
    Cache.Init(config.TextureWidth,
               config.TextureHeight,
               config.MaxNumTextures,
               config.MaxSlotHeight,
               config.SlotPadding,
               config.TexUpdWidth,
               config.TexUpdHeight);
}

// From src/ThirdParty_Scaleform/0x00972670_FUN_00972670.cpp
// FUNCTION: 0x00972670 GFxFontCacheManagerImpl::snapFontSizeToRamp
UInt GFxFontCacheManagerImpl::snapFontSizeToRamp(UInt fontSize) const
{
    fontSize = fontSize + ((fontSize + 3) >> 2);
    fontSize = (fontSize <= 255) ? FontSizeRamp[FontSizeMap[fontSize] + 1] : 255;
    return fontSize;
}

void GFxFontCacheManagerImpl::UnlockAllGlyphs()
{
    static UInt (GFxFontCacheManagerImpl::* volatile p)(UInt) const =
        &GFxFontCacheManagerImpl::snapFontSizeToRamp;
    (void)p;
}

// FUNCTION: 0x00973830 find_index_core
template ptrdiff_t GFxFontCacheManagerImpl::VectorGlyphCacheType::container::find_index_core<GFxFontCacheManagerImpl::VectorGlyphKey>(
    const GFxFontCacheManagerImpl::VectorGlyphKey&, size_t) const;

// Clips a glyph BitmapDesc's screen coordinates and interpolates its texture coordinates against a visible rectangle.
// FUNCTION: 0x009747A0
static __declspec(noinline) bool GFx_ClipBitmapDesc(GFxBatchPackageData::BitmapDesc* bdArg, const GRectF& visibleRectArg)
{
    GRectF clippedVar = bdArg->Coords;
    clippedVar.Intersect(visibleRectArg);
    if (clippedVar.IsEmpty())
    {
        bdArg->Coords = visibleRectArg;
        bdArg->Coords.Right = bdArg->Coords.Left;
        bdArg->Coords.Bottom = bdArg->Coords.Top;
        bdArg->TextureCoords.Right = bdArg->TextureCoords.Left;
        bdArg->TextureCoords.Bottom = bdArg->TextureCoords.Top;
        return false;
    }

    if (clippedVar != bdArg->Coords)
    {
        GRectF clippedTextureVar = bdArg->TextureCoords;

        if (bdArg->Coords.Left != clippedVar.Left)
            clippedTextureVar.Left = bdArg->TextureCoords.Left +
                (clippedVar.Left - bdArg->Coords.Left) *
                bdArg->TextureCoords.Width() /
                bdArg->Coords.Width();

        if (bdArg->Coords.Top != clippedVar.Top)
            clippedTextureVar.Top = bdArg->TextureCoords.Top +
                (clippedVar.Top - bdArg->Coords.Top) *
                bdArg->TextureCoords.Height() /
                bdArg->Coords.Height();

        if (bdArg->Coords.Right != clippedVar.Right)
            clippedTextureVar.Right = bdArg->TextureCoords.Right -
                (bdArg->Coords.Right - clippedVar.Right) *
                bdArg->TextureCoords.Width() /
                bdArg->Coords.Width();

        if (bdArg->Coords.Bottom != clippedVar.Bottom)
            clippedTextureVar.Bottom = bdArg->TextureCoords.Bottom -
                (bdArg->Coords.Bottom - clippedVar.Bottom) *
                bdArg->TextureCoords.Height() /
                bdArg->Coords.Height();

        bdArg->Coords = clippedVar;
        bdArg->TextureCoords = clippedTextureVar;
    }
    return true;
}

bool EmitCall(GFxBatchPackageData::BitmapDesc* bdArg, const GRectF& visibleRectArg)
{
    return GFx_ClipBitmapDesc(bdArg, visibleRectArg);
}

// Copies a glyph shape to dst, optionally applying faux-bold contouring and faux-italic shear transform.
// FUNCTION: 0x00975150
void GFxFontCacheManagerImpl::copyAndTransformShape(GFxShapeNoStyles* dstArg,
    const GFxShapeBase* srcArg,
    GRectF* bboxArg,
    bool fauxBoldArg, bool fauxItalicArg)
{
    if (!srcArg)
        return;

    GFxPathPacker pathVar;
    Float fauxBoldWidthVar = FauxBoldRatio * 1024.0f;
    GPtr<GFxShapeNoStyles> fauxBoldShapeVar;
    if (fauxBoldArg)
    {
        fauxBoldShapeVar = *new GFxShapeNoStyles(ShapePageSize * 4);
        srcArg->MakeCompoundShape(&TmpShape1, 10.0f);
        TmpShape1.ScaleAndTranslate(1.0f, 1000.0f, 0.0f, 0.0f);
        Stroker.SetWidth(isOuterContourCW(TmpShape1) ? fauxBoldWidthVar : -fauxBoldWidthVar);
        Stroker.SetLineJoin(GStrokerTypes::MiterJoin);
        TmpShape2.RemoveAll();
        Stroker.GenerateContour(TmpShape1, -1, TmpShape2);
        UInt iVar, jVar;
        for (iVar = 0; iVar < TmpShape2.GetNumPaths(); ++iVar)
        {
            const GCompoundShape::SPath& path2Var = TmpShape2.GetPath(iVar);
            if (path2Var.GetNumVertices() > 2)
            {
                const GPointType& pVar = path2Var.GetVertex(0);
                pathVar.Reset();
                pathVar.SetFill0(1);
                pathVar.SetFill1(0);
                pathVar.SetMoveTo(SInt(pVar.x), SInt(pVar.y * 0.001f));
                for (jVar = 1; jVar < path2Var.GetNumVertices(); ++jVar)
                {
                    const GPointType& pVar = path2Var.GetVertex(jVar);
                    pathVar.LineToAbs(SInt(pVar.x), SInt(pVar.y * 0.001f));
                }
                fauxBoldShapeVar->AddPath(&pathVar);
            }
        }
        srcArg = fauxBoldShapeVar;
    }

    GPtr<GFxShapeBase::PathsIterator> pathsItVar = *srcArg->GetPathsIterator();
    GFxShapeBase::PathsIterator::StateInfo infoVar;

    GPointF p1Var, p2Var;

    while (pathsItVar->GetNext(&infoVar))
    {
        switch (infoVar.State)
        {
        case GFxShapeBase::PathsIterator::StateInfo::St_Setup:
            {
                Float axVar = infoVar.Setup.MoveX, ayVar = infoVar.Setup.MoveY;

                pathVar.Reset();
                pathVar.SetFill0(1);
                pathVar.SetFill1(0);

                p1Var.x = axVar;
                p1Var.y = ayVar;
                if (fauxItalicArg)
                    p1Var = ItalicMtx.Transform(p1Var);
                pathVar.SetMoveTo(SInt(p1Var.x), SInt(p1Var.y));
            }
            break;
        case GFxShapeBase::PathsIterator::StateInfo::St_Edge:
            if (infoVar.Edge.Curve)
            {
                p1Var.x = infoVar.Edge.Cx;
                p1Var.y = infoVar.Edge.Cy;
                p2Var.x = infoVar.Edge.Ax;
                p2Var.y = infoVar.Edge.Ay;
                if (fauxItalicArg)
                {
                    p1Var = ItalicMtx.Transform(p1Var);
                    p2Var = ItalicMtx.Transform(p2Var);
                }
                pathVar.CurveToAbs(SInt(p1Var.x), SInt(p1Var.y), SInt(p2Var.x), SInt(p2Var.y));
            }
            else
            {
                p1Var.x = infoVar.Edge.Ax;
                p1Var.y = infoVar.Edge.Ay;
                if (fauxItalicArg)
                    p1Var = ItalicMtx.Transform(p1Var);
                pathVar.LineToAbs(SInt(p1Var.x), SInt(p1Var.y));
            }
            break;
        case GFxShapeBase::PathsIterator::StateInfo::St_NewPath:
        case GFxShapeBase::PathsIterator::StateInfo::St_NewShape:
            dstArg->AddPath(&pathVar);
            break;
        default:
            break;
        }
    }

    if (fauxBoldArg || fauxItalicArg)
    {
        dstArg->ComputeBound(bboxArg);
    }
}
