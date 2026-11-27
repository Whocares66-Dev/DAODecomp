// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacterDef.h"
#include "gfx/GFxMorphCharacter.h"
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxMesh.h"
#include "gfx/GMath.h"

// FUNCTION: 0x0095BBB0
void GFxMorphCharacterDef::Display(GFxDisplayContext &context, GFxCharacter* inst)
{
    Float ratio = inst->GetRatio();

    // Lerp bounds
    GRectF r;
    r.SetLerp(pShape1->Bound, pShape2->Bound, ratio);
    shape.Bound = r;
    shape.Flags2C |= 0x10;

    // Lerp fill styles
    if (ratio != LastRatio)
    {
        for (UPInt i = 0, n = shape.FillStyles.size(); i < n; ++i)
        {
            GFxFillStyle& fs = shape.FillStyles[i];
            const GFxFillStyle& fs1 = Shape1FillStyles[i];
            const GFxFillStyle& fs2 = Shape2FillStyles[i];
            fs.SetLerp(fs1, fs2, ratio);
        }
    }

    // Lerp line styles
    if (ratio != LastRatio)
    {
        for (UPInt i = 0, n = shape.LineStyles.size(); i < n; ++i)
        {
            GFxLineStyle& ls = shape.LineStyles[i];
            const GFxLineStyle& ls1 = Shape1LineStyles[i];
            const GFxLineStyle& ls2 = Shape2LineStyles[i];
            ls.StyleFlags = ls1.StyleFlags;
            ls.Width = (UInt16)gfrnd(gflerp((Float)ls1.GetWidth(), (Float)ls2.GetWidth(), ratio));
            ls.Color = GColor::Blend(ls1.Color, ls2.Color, ratio);
            if (ls1.HasComplexFill())
            {
                const GFxFillStyle* pcf1 = ls1.GetComplexFill();
                const GFxFillStyle* pcf2 = ls2.GetComplexFill();
                if (ls.pComplexFill)
                    ls.pComplexFill->SetLerp(*pcf1, *pcf2, ratio);
                else
                {
                    GFxFillStyle* pcf = new GFxFillStyle();
                    pcf->SetLerp(*pcf1, *pcf2, ratio);
                    ls.pComplexFill = pcf;
                }
            }
        }
    }

    // Lerp paths
    Float x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    UInt edgesCount1 = 0, edgesCount2 = 0;
    UInt fill0 = 0, fill1 = 0, line = 0;
    GFxSwfPathData::PathsIterator piter1 = pShape1->GetNativePathsIterator();
    GFxSwfPathData::PathsIterator piter2 = pShape2->GetNativePathsIterator();
    GFxSwfPathData::EdgesIterator eiter1, eiter2;
    UPInt pathIdx = 0;

    while (!piter1.IsFinished() || !piter2.IsFinished())
    {
        if (edgesCount1 == 0)
        {
            eiter1 = piter1.GetEdgesIterator();
            edgesCount1 = eiter1.GetEdgesCount();
            eiter1.GetMoveXY(&x1, &y1);
            piter1.GetStyles(&fill0, &fill1, &line);
        }
        if (edgesCount2 == 0)
        {
            eiter2 = piter2.GetEdgesIterator();
            edgesCount2 = eiter2.GetEdgesCount();
            eiter2.GetMoveXY(&x2, &y2);
        }

        Path& path = Paths[pathIdx];
        path.Fill0 = fill0;
        path.Fill1 = fill1;
        path.Line = line;
        path.Ax = gflerp(x1, x2, ratio);
        path.Ay = gflerp(y1, y2, ratio);

        for (UPInt i = 0, n = path.Edges.size(); i < n; ++i)
        {
            GFxSwfPathData::EdgesIterator::Edge e1, e2;
            if (!eiter1.IsFinished())
            {
                eiter1.GetEdge(&e1, true);
                if (!eiter2.IsFinished())
                    eiter2.GetEdge(&e2, true);
                else
                    e2 = e1;
            }
            else if (!eiter2.IsFinished())
            {
                eiter2.GetEdge(&e2, true);
                e1 = e2;
            }
            else
            {
                e1.Cx = e1.Cy = e1.Ax = e1.Ay = 0;
                e1.Curve = false;
                e2 = e1;
            }
            Edge& dst = path.Edges[i];
            dst.Cx = gflerp(e1.Cx, e2.Cx, ratio);
            dst.Cy = gflerp(e1.Cy, e2.Cy, ratio);
            dst.Ax = gflerp(e1.Ax, e2.Ax, ratio);
            dst.Ay = gflerp(e1.Ay, e2.Ay, ratio);
        }

        ++pathIdx;
        if (edgesCount1 == edgesCount2)
        {
            edgesCount1 = 0;
            edgesCount2 = 0;
        }
        else if (edgesCount1 < edgesCount2)
        {
            edgesCount2 -= edgesCount1;
            edgesCount1 = 0;
        }
        else
        {
            edgesCount1 -= edgesCount2;
            edgesCount2 = 0;
        }
    }

    GRenderer::Matrix mat;
    GRenderer::Cxform cx;
    inst->GetWorldMatrix(&mat);
    inst->GetWorldCxform(&cx);
    Float pixelScale = context.GetPixelScale();
    Float screenPixelSize = (Float)(20.0 / mat.GetMaxScale() / pixelScale);
    GPtr<GFxScale9GridInfo> s9g;
    if (inst->DoesScale9GridExist())
        s9g = *inst->GetScale9GridInfo(context.GetPixelScale());

    GFxMeshSet* pmesh = pMesh;
    const GFxRenderConfig& rconfig = *context.GetRenderConfig();
    bool rebuild = (pmesh == 0);
    bool edgeAADisabled = (inst->GetClipDepth() > 0);
    bool useEdgeAA = rconfig.IsUsingEdgeAA() &&
        (rconfig.IsEdgeAATextured() || !(shape.Flags2C & 1)) &&
        !edgeAADisabled && context.MaskRenderCount == 0;
    if (pmesh && pmesh->IsUsingEdgeAA() != useEdgeAA)
        rebuild = true;

    Float s9gKey[GFxScale9GridInfo::KeySize];
    if (s9g)
    {
        s9g->MakeKey(s9gKey);
        if (!pmesh || !pmesh->Scale9GridFits(s9gKey))
            rebuild = true;
    }

    if (ratio != LastRatio || rebuild)
    {
        delete pMesh;
        LastRatio = ratio;
        pMesh = new GFxMeshSet(screenPixelSize, Float(screenPixelSize * 0.75), (inst->GetClipDepth() > 0), true);
        vf21_0095CF80(pMesh, pMesh->GetCurveError(), context, s9g);
        if (s9g)
            pMesh->SetScale9GridKey(s9gKey, 0);
    }

    GFxDisplayParams params(context, mat, cx, inst->GetActiveBlendMode(), shape.FillStyles, shape.LineStyles);
    pMesh->Display(params, s9g.GetPtr() != NULL);
}
