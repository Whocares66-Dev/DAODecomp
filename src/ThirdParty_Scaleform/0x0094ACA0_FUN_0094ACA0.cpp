// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxMesh.h"
#include "gfx/GStroker.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxScale9Grid.h"

bool FUN_00945FE0(Float x1, Float y1, Float x2, Float y2, Float x3, Float y3, Float x, Float y);

// FUNCTION: 0x0094ACA0
bool GFxConstShapeNoStyles::PointInShape(GFxSwfPathData::PathsIterator& it, const GFxScale9GridInfo* s9g, Float x, Float y) const
{
    UInt lineStylesNum = 0;
    const GFxLineStyle* plineStyles = vf11_00944580(&lineStylesNum);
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
        const GCompoundShape::SPath& path = cs.GetPath(i);
        const GFxLineStyle& style = plineStyles[path.GetLineStyle()];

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
