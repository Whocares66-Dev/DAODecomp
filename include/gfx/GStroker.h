#ifndef INC_GSTROKER_H
#define INC_GSTROKER_H

#include "GCompoundShape.h"

struct GStrokeVertexType;
class GStrokePath;
class GStroker;
class GStrokerTypes;

const GCoordType G_StrokeVertexDistEpsilon = (GCoordType)1e-4;
const GCoordType G_StrokeCurveToleranceK = (GCoordType)0.25;
const GCoordType G_IntersectionEpsilonStroker = (GCoordType)1e-2;

struct GStrokeVertexType
{
    GCoordType x;
    GCoordType y;
    GCoordType dist;

    GStrokeVertexType()
    {
    }
    GStrokeVertexType(GCoordType x_Arg, GCoordType y_Arg) : x(x_Arg), y(y_Arg), dist(0)
    {
    }

    bool CalcDistance(const GStrokeVertexType &valArg)
    {
        dist = GMath2D::CalcDistance(*this, valArg);
        return dist > G_StrokeVertexDistEpsilon;
    }
};

class GStrokePath
{
  public:
    typedef GPodBVector<GStrokeVertexType> ContainerType;

    GStrokePath() : Closed(false)
    {
    }

    void RemoveAll()
    {
        Path.removeAll();
        Closed = false;
    }

    void AddVertex(const GStrokeVertexType &v);

    void ClosePath(bool forceClosing);

    unsigned GetNumVertices() const
    {
        return Path.size();
    }

    const GStrokeVertexType &GetVertexPrev(unsigned iArg) const
    {
        if (iArg == 0)
            iArg += Path.size();
        return Path[iArg - 1];
    }

    const GStrokeVertexType &GetVertex(unsigned iArg) const
    {
        return Path[iArg];
    }

    GStrokeVertexType &GetVertex(unsigned iArg)
    {
        return Path[iArg];
    }

    const GStrokeVertexType &GetVertexNext(unsigned iArg) const
    {
        if (++iArg >= Path.size())
            iArg -= Path.size();
        return Path[iArg];
    }

    const GStrokeVertexType &GetVertexForw(unsigned iArg) const
    {
        iArg += 2;
        if (iArg >= Path.size())
            iArg -= Path.size();
        return Path[iArg];
    }

    bool IsClosed() const
    {
        return Closed;
    }

  private:
    ContainerType Path;
    bool Closed;

    GStrokePath(const GStrokePath &)
    {
        Closed = false;
    }
};

GINLINE void GStrokePath::AddVertex(const GStrokeVertexType &v)
{
    if (Path.size() > 1)
    {
        if (!Path[Path.size() - 2].CalcDistance(Path[Path.size() - 1]))
        {
            Path.removeLast();
        }
    }
    Path.add(v);
}

class GStrokerTypes
{
  public:
    enum LineCapType
    {
        ButtCap,
        SquareCap,
        RoundCap
    };

    enum LineJoinType
    {
        MiterJoin,
        MiterBevelJoin,
        MiterRoundJoin,
        RoundJoin,
        BevelJoin
    };
};

class GStroker : public GStrokerTypes
{
  public:
    GStroker()
        : Width(GCoordType(1.0)), WidthAbs(GCoordType(1.0)), LineJoin(RoundJoin), StartLineCap(RoundCap),
          EndLineCap(RoundCap), MiterLimit(GCoordType(4.0))
    {
    }

    void SetWidth(GCoordType vArg)
    {
        Width = vArg / 2;
        WidthAbs = (Width < 0) ? -Width : Width;
    }
    GCoordType GetWidth() const
    {
        return Width * 2;
    }

    void SetLineJoin(LineJoinType vArg)
    {
        LineJoin = vArg;
    }
    LineJoinType GetLineJoin() const
    {
        return LineJoin;
    }

    void SetLineCap(LineCapType vArg)
    {
        StartLineCap = EndLineCap = vArg;
    }
    void SetStartLineCap(LineCapType vArg)
    {
        StartLineCap = vArg;
    }
    void SetEndLineCap(LineCapType vArg)
    {
        EndLineCap = vArg;
    }

    LineCapType GetStartLineCap() const
    {
        return StartLineCap;
    }
    LineCapType GetEndLineCap() const
    {
        return EndLineCap;
    }

    void SetMiterLimit(GCoordType vArg)
    {
        MiterLimit = vArg;
    }
    GCoordType GetMiterLimit() const
    {
        return MiterLimit;
    }

    void GenerateStroke(const GCompoundShape::SPath &srcPathArg, GCompoundShape &dstShapeArg)
    {
        generateEquidistant(srcPathArg, dstShapeArg, true);
    }

    void GenerateStroke(const GCompoundShape &srcShapeArg, int srcStyleArg, GCompoundShape &dstShapeArg)
    {
        generateEquidistant(srcShapeArg, srcStyleArg, dstShapeArg, true);
    }

    void GenerateContour(const GCompoundShape::SPath &srcPathArg, GCompoundShape &dstShapeArg)
    {
        generateEquidistant(srcPathArg, dstShapeArg, false);
    }

    void GenerateContour(const GCompoundShape &srcShapeArg, int srcStyleArg, GCompoundShape &dstShapeArg)
    {
        generateEquidistant(srcShapeArg, srcStyleArg, dstShapeArg, false);
    }

  private:
    GStroker(const GStroker &)
        : Width(GCoordType(1.0)), WidthAbs(GCoordType(1.0)), LineJoin(RoundJoin), StartLineCap(RoundCap),
          EndLineCap(RoundCap), MiterLimit(GCoordType(4.0))
    {
    }

    const GStroker &operator=(const GStroker &)
    {
        return *this;
    }

    void calcArc(GCompoundShape &dstShape, GCoordType x, GCoordType y, GCoordType dx1, GCoordType dy1, GCoordType dx2,
                 GCoordType dy2);

    void calcMiter(GCompoundShape &dstShape, const GStrokeVertexType &v0, const GStrokeVertexType &v1,
                   const GStrokeVertexType &v2, GCoordType dx1, GCoordType dy1, GCoordType dx2, GCoordType dy2,
                   LineJoinType lineJoin, GCoordType miterLimit, GCoordType epsilon, GCoordType dbevel);

    void calcCap(GCompoundShape &dstShape, const GStrokeVertexType &v0, const GStrokeVertexType &v1, GCoordType len,
                 LineCapType cap);

    void calcJoin(GCompoundShape &dstShape, const GStrokeVertexType &v0, const GStrokeVertexType &v1,
                  const GStrokeVertexType &v2, GCoordType len1, GCoordType len2);

    void generateEquidistant(GCompoundShape &dstShape, bool bothSides);

    void generateEquidistant(const GCompoundShape::SPath &srcPath, GCompoundShape &dstShape, bool bothSides);

    void generateEquidistant(const GCompoundShape &srcShape, int srcStyle, GCompoundShape &dstShape, bool bothSides);

    GCoordType Width;
    GCoordType WidthAbs;
    LineJoinType LineJoin;
    LineCapType StartLineCap;
    LineCapType EndLineCap;
    GCoordType MiterLimit;

    GStrokePath Path;
};

#endif
