// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxFontCacheManager.h"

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
