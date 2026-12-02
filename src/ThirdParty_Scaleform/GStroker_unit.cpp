// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GStroker.h"

// FUNCTION: 0x009CC7E0
void GStrokePath::ClosePath(bool forceClosingArg)
{
    Closed = false;

    if (forceClosingArg && Path.size())
    {
        AddVertex(Path[0]);
    }

    if (Path.size() > 1)
    {
        Closed = !Path[Path.size() - 1].CalcDistance(Path[0]);
    }

    while (Path.size() > 1)
    {
        if (Path[Path.size() - 2].CalcDistance(Path[Path.size() - 1]))
            break;
        GStrokeVertexType lastVtx = Path[Path.size() - 1];
        Path.removeLast();
        Path.removeLast();
        Path.add(lastVtx);
    }

    if (Closed)
    {
        while (Path.size() > 2)
        {
            if (Path[Path.size() - 1].CalcDistance(Path[0]))
                break;
            Path.removeLast();
        }
        if (Path.size() < 3)
        {
            Closed = false;
        }
    }
}

// FUNCTION: 0x009CCA40
void GStroker::calcArc(GCompoundShape &dstShapeArg, GCoordType xArg, GCoordType yArg, GCoordType dx1Arg,
                       GCoordType dy1Arg, GCoordType dx2Arg, GCoordType dy2Arg)
{
    GCoordType a1Var = (GCoordType)atan2(dy1Arg, dx1Arg);
    GCoordType a2Var = (GCoordType)atan2(dy2Arg, dx2Arg);
    GCoordType daVar =
        (GCoordType)acos(WidthAbs / (WidthAbs + G_StrokeCurveToleranceK * dstShapeArg.GetCurveTolerance())) * 2;

    dstShapeArg.AddVertex(xArg + dx1Arg, yArg + dy1Arg);

    if (a1Var > a2Var)
        a2Var += 2 * GMath2D::Pi;
    int nVar = int((a2Var - a1Var) / daVar);
    daVar = (a2Var - a1Var) / (nVar + 1);
    a1Var += daVar;

    int iVar;
    for (iVar = 0; iVar < nVar; iVar++)
    {
        dstShapeArg.AddVertex(xArg + (GCoordType)cos(a1Var) * WidthAbs, yArg + (GCoordType)sin(a1Var) * WidthAbs);
        a1Var += daVar;
    }

    dstShapeArg.AddVertex(xArg + dx2Arg, yArg + dy2Arg);
}

// FUNCTION: 0x009CCC40
void GStroker::calcMiter(GCompoundShape &dstShapeArg, const GStrokeVertexType &v0Arg, const GStrokeVertexType &v1Arg,
                         const GStrokeVertexType &v2Arg, GCoordType dx1Arg, GCoordType dy1Arg, GCoordType dx2Arg,
                         GCoordType dy2Arg, LineJoinType lineJoinArg, GCoordType miterLimitArg, GCoordType epsilonArg,
                         GCoordType dbevelArg)
{
    GCoordType xiVar = v1Arg.x;
    GCoordType yiVar = v1Arg.y;
    GCoordType diVar = 1;
    GCoordType limVar = WidthAbs * miterLimitArg;
    bool miterLimitExceededVar = true;
    bool intersectionFailedVar = true;

    if (GMath2D::CalcIntersection(v0Arg.x + dx1Arg, v0Arg.y + dy1Arg, v1Arg.x + dx1Arg, v1Arg.y + dy1Arg,
                                  v1Arg.x + dx2Arg, v1Arg.y + dy2Arg, v2Arg.x + dx2Arg, v2Arg.y + dy2Arg, &xiVar,
                                  &yiVar, epsilonArg))
    {

        diVar = GMath2D::CalcDistance(v1Arg.x, v1Arg.y, xiVar, yiVar);
        if (diVar <= limVar)
        {

            dstShapeArg.AddVertex(xiVar, yiVar);
            miterLimitExceededVar = false;
        }
        intersectionFailedVar = false;
    }
    else
    {

        GCoordType x2Var = v1Arg.x + dx1Arg;
        GCoordType y2Var = v1Arg.y + dy1Arg;
        if (((v0Arg.x - x2Var) * dy1Arg - (v0Arg.y - y2Var) * dx1Arg < 0.0) !=
            ((v2Arg.x - x2Var) * dy1Arg - (v2Arg.y - y2Var) * dx1Arg < 0.0))
        {

            dstShapeArg.AddVertex(v1Arg.x + dx1Arg, v1Arg.y + dy1Arg);
            miterLimitExceededVar = false;
        }
    }

    if (miterLimitExceededVar)
    {

        switch (lineJoinArg)
        {
        case MiterBevelJoin:

            dstShapeArg.AddVertex(v1Arg.x + dx1Arg, v1Arg.y + dy1Arg);
            dstShapeArg.AddVertex(v1Arg.x + dx2Arg, v1Arg.y + dy2Arg);
            break;

        case MiterRoundJoin:
            calcArc(dstShapeArg, v1Arg.x, v1Arg.y, dx1Arg, dy1Arg, dx2Arg, dy2Arg);
            break;

        default:

            if (intersectionFailedVar)
            {
                dstShapeArg.AddVertex(v1Arg.x + dx1Arg - dy1Arg * miterLimitArg,
                                      v1Arg.y + dy1Arg + dx1Arg * miterLimitArg);
                dstShapeArg.AddVertex(v1Arg.x + dx2Arg + dy2Arg * miterLimitArg,
                                      v1Arg.y + dy2Arg - dx2Arg * miterLimitArg);
            }
            else
            {
                GCoordType x1Var = v1Arg.x + dx1Arg;
                GCoordType y1Var = v1Arg.y + dy1Arg;
                GCoordType x2Var = v1Arg.x + dx2Arg;
                GCoordType y2Var = v1Arg.y + dy2Arg;
                diVar = (limVar - dbevelArg) / (diVar - dbevelArg);
                dstShapeArg.AddVertex(x1Var + (xiVar - x1Var) * diVar, y1Var + (yiVar - y1Var) * diVar);
                dstShapeArg.AddVertex(x2Var + (xiVar - x2Var) * diVar, y2Var + (yiVar - y2Var) * diVar);
            }
            break;
        }
    }
}

// FUNCTION: 0x009CD1F0
void GStroker::calcCap(GCompoundShape &dstShapeArg, const GStrokeVertexType &v0Arg, const GStrokeVertexType &v1Arg,
                       GCoordType lenArg, LineCapType capArg)
{
    GCoordType dx1Var = (v1Arg.y - v0Arg.y) / lenArg;
    GCoordType dy1Var = (v0Arg.x - v1Arg.x) / lenArg;
    GCoordType dx2Var = 0;
    GCoordType dy2Var = 0;

    dx1Var *= WidthAbs;
    dy1Var *= WidthAbs;

    if (capArg != RoundCap)
    {
        if (capArg == SquareCap)
        {
            dx2Var = dy1Var;
            dy2Var = dx1Var;
        }
        dstShapeArg.AddVertex(v0Arg.x - dx1Var + dx2Var, v0Arg.y - dy1Var - dy2Var);
        dstShapeArg.AddVertex(v0Arg.x + dx1Var + dx2Var, v0Arg.y + dy1Var - dy2Var);
    }
    else
    {
        GCoordType a1Var = (GCoordType)atan2(-dy1Var, -dx1Var);
        GCoordType a2Var = a1Var + GMath2D::Pi;
        GCoordType daVar =
            (GCoordType)acos(WidthAbs / (WidthAbs + G_StrokeCurveToleranceK * dstShapeArg.GetCurveTolerance())) * 2;
        int iVar;
        int nVar = int((a2Var - a1Var) / daVar);
        daVar = (a2Var - a1Var) / (nVar + 1);
        a1Var += daVar;

        dstShapeArg.AddVertex(v0Arg.x - dx1Var, v0Arg.y - dy1Var);
        for (iVar = 0; iVar < nVar; iVar++)
        {
            dstShapeArg.AddVertex(v0Arg.x + (GCoordType)cos(a1Var) * WidthAbs,
                                  v0Arg.y + (GCoordType)sin(a1Var) * WidthAbs);
            a1Var += daVar;
        }
        dstShapeArg.AddVertex(v0Arg.x + dx1Var, v0Arg.y + dy1Var);
    }
}

// FUNCTION: 0x009CD510
void GStroker::calcJoin(GCompoundShape &dstShapeArg, const GStrokeVertexType &v0Arg, const GStrokeVertexType &v1Arg,
                        const GStrokeVertexType &v2Arg, GCoordType len1Arg, GCoordType len2Arg)
{
    GCoordType dx1Var, dy1Var, dx2Var, dy2Var;
    GCoordType epsilonVar = (len1Arg + len2Arg) * G_IntersectionEpsilonStroker;

    dx1Var = WidthAbs * (v1Arg.y - v0Arg.y) / len1Arg;
    dy1Var = WidthAbs * (v0Arg.x - v1Arg.x) / len1Arg;
    dx2Var = WidthAbs * (v2Arg.y - v1Arg.y) / len2Arg;
    dy2Var = WidthAbs * (v1Arg.x - v2Arg.x) / len2Arg;

    if (GMath2D::CrossProduct(v0Arg, v1Arg, v2Arg) > 0)
    {

        GCoordType minLenVar = (len1Arg < len2Arg) ? len1Arg : len2Arg;
        calcMiter(dstShapeArg, v0Arg, v1Arg, v2Arg, dx1Var, dy1Var, dx2Var, dy2Var, MiterBevelJoin,
                  minLenVar / WidthAbs, epsilonVar, 0);
    }
    else
    {

        GCoordType dxVar = (dx1Var + dx2Var) / 2;
        GCoordType dyVar = (dy1Var + dy2Var) / 2;
        GCoordType dbevelVar = (GCoordType)sqrt(dxVar * dxVar + dyVar * dyVar);
        LineJoinType lineJoinVar = LineJoin;
        if (lineJoinVar == RoundJoin || lineJoinVar == BevelJoin)
        {

            if ((WidthAbs - dbevelVar) < dstShapeArg.GetCurveTolerance() * G_StrokeCurveToleranceK / 2)
            {
                if (GMath2D::CalcIntersection(v0Arg.x + dx1Var, v0Arg.y + dy1Var, v1Arg.x + dx1Var, v1Arg.y + dy1Var,
                                              v1Arg.x + dx2Var, v1Arg.y + dy2Var, v2Arg.x + dx2Var, v2Arg.y + dy2Var,
                                              &dxVar, &dyVar, epsilonVar))
                {
                    dstShapeArg.AddVertex(dxVar, dyVar);
                }
                else
                {
                    dstShapeArg.AddVertex(v1Arg.x + dx1Var, v1Arg.y + dy1Var);
                }
                return;
            }
        }

        switch (lineJoinVar)
        {
        case MiterJoin:
        case MiterBevelJoin:
        case MiterRoundJoin:
            calcMiter(dstShapeArg, v0Arg, v1Arg, v2Arg, dx1Var, dy1Var, dx2Var, dy2Var, lineJoinVar, MiterLimit,
                      epsilonVar, dbevelVar);
            break;

        case RoundJoin:
            calcArc(dstShapeArg, v1Arg.x, v1Arg.y, dx1Var, dy1Var, dx2Var, dy2Var);
            break;

        default:
            dstShapeArg.AddVertex(v1Arg.x + dx1Var, v1Arg.y + dy1Var);
            dstShapeArg.AddVertex(v1Arg.x + dx2Var, v1Arg.y + dy2Var);
            break;
        }
    }
}

// FUNCTION: 0x009CD990
void GStroker::generateEquidistant(GCompoundShape &dstShapeArg, bool bothSidesArg)
{
    if (Path.GetNumVertices() < 2)
        return;

    unsigned iVar;
    if (Path.IsClosed())
    {
        if (bothSidesArg || Width > 0)
        {
            dstShapeArg.BeginPath(0, -1, -1);
            for (iVar = 0; iVar < Path.GetNumVertices(); iVar++)
            {
                calcJoin(dstShapeArg, Path.GetVertexPrev(iVar), Path.GetVertex(iVar), Path.GetVertexNext(iVar),
                         Path.GetVertexPrev(iVar).dist, Path.GetVertex(iVar).dist);
            }
            dstShapeArg.ClosePath();
        }

        if (bothSidesArg || Width < 0)
        {
            dstShapeArg.BeginPath(0, -1, -1);
            for (int jVar = Path.GetNumVertices() - 1; jVar >= 0; jVar--)
            {
                calcJoin(dstShapeArg, Path.GetVertexNext(jVar), Path.GetVertex(jVar), Path.GetVertexPrev(jVar),
                         Path.GetVertex(jVar).dist, Path.GetVertexPrev(jVar).dist);
            }
            dstShapeArg.ClosePath();
        }
    }
    else
    {
        dstShapeArg.BeginPath(0, -1, -1);

        calcCap(dstShapeArg, Path.GetVertex(0), Path.GetVertex(1), Path.GetVertex(0).dist, StartLineCap);

        for (iVar = 1; iVar < Path.GetNumVertices() - 1; iVar++)
        {
            calcJoin(dstShapeArg, Path.GetVertexPrev(iVar), Path.GetVertex(iVar), Path.GetVertexNext(iVar),
                     Path.GetVertexPrev(iVar).dist, Path.GetVertex(iVar).dist);
        }

        calcCap(dstShapeArg, Path.GetVertex(Path.GetNumVertices() - 1), Path.GetVertex(Path.GetNumVertices() - 2),
                Path.GetVertex(Path.GetNumVertices() - 2).dist, EndLineCap);

        for (iVar = Path.GetNumVertices() - 2; iVar > 0; iVar--)
        {
            calcJoin(dstShapeArg, Path.GetVertexNext(iVar), Path.GetVertex(iVar), Path.GetVertexPrev(iVar),
                     Path.GetVertex(iVar).dist, Path.GetVertexPrev(iVar).dist);
        }

        dstShapeArg.ClosePath();
    }
}

// FUNCTION: 0x009CDD70
void GStroker::generateEquidistant(const GCompoundShape::SPath &srcPathArg, GCompoundShape &dstShapeArg,
                                   bool bothSidesArg)
{
    Path.RemoveAll();
    unsigned iVar;
    for (iVar = 0; iVar < srcPathArg.GetNumVertices(); iVar++)
    {
        const GPointType &vVar = srcPathArg.GetVertex(iVar);
        Path.AddVertex(GStrokeVertexType(vVar.x, vVar.y));
    }
    Path.ClosePath(!bothSidesArg);
    generateEquidistant(dstShapeArg, bothSidesArg);
}

// FUNCTION: 0x009CDE90
void GStroker::generateEquidistant(const GCompoundShape &srcShapeArg, int srcStyleArg, GCompoundShape &dstShapeArg,
                                   bool bothSidesArg)
{
    Path.RemoveAll();
    unsigned iVar, jVar;
    for (iVar = 0; iVar < srcShapeArg.GetNumPaths(); iVar++)
    {
        const GCompoundShape::SPath &srcPathVar = srcShapeArg.GetPath(iVar);
        if ((srcStyleArg < 0 || srcPathVar.GetLineStyle() == srcStyleArg) && srcPathVar.GetNumVertices())
        {
            bool mergeVar = false;
            if (Path.GetNumVertices())
            {
                const GStrokeVertexType &v0Var = Path.GetVertex(Path.GetNumVertices() - 1);
                const GPointType v1Var = srcPathVar.GetVertex(0);
                if (GMath2D::CalcDistance(v0Var, v1Var) <= G_StrokeVertexDistEpsilon)
                {
                    mergeVar = true;
                }
            }
            if (mergeVar)
            {
                for (jVar = 1; jVar < srcPathVar.GetNumVertices(); jVar++)
                {
                    const GPointType &vVar = srcPathVar.GetVertex(jVar);
                    Path.AddVertex(GStrokeVertexType(vVar.x, vVar.y));
                }
            }
            else
            {
                if (Path.GetNumVertices())
                {
                    Path.ClosePath(!bothSidesArg);
                    generateEquidistant(dstShapeArg, bothSidesArg);
                    Path.RemoveAll();
                }
                for (jVar = 0; jVar < srcPathVar.GetNumVertices(); jVar++)
                {
                    const GPointType &vVar = srcPathVar.GetVertex(jVar);
                    Path.AddVertex(GStrokeVertexType(vVar.x, vVar.y));
                }
            }
        }
    }
    if (Path.GetNumVertices() > 1)
    {
        Path.ClosePath(!bothSidesArg);
        generateEquidistant(dstShapeArg, bothSidesArg);
    }
}

// FUNCTION: 0x009CC770 GStrokeVertexType::CalcDistance
