// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GCompoundShape.h"
#include <math.h>

// FUNCTION: 0x00947070 GPodBVector<GPointType,8>::allocateBlock

#pragma inline_depth(0)
GCompoundShape *ConstructEmptyCompoundShape(GCompoundShape *storage)
{
    return ::new (storage) GCompoundShape;
}

#pragma inline_depth()
// FUNCTION: 0x00947160 GCompoundShape::GCompoundShape

// Stores the curve tolerance and the squared quarter of it used when flattening.
// FUNCTION: 0x009D5810
void GCompoundShape::SetCurveTolerance(GCoordType t)
{
    CurveTolerance = t;
    GCoordType quarter = t * 0.25;
    ToleranceSquare = quarter * quarter;
}

// FUNCTION: 0x009D5830
void GCompoundShape::RemoveAll()
{
    MinX = 1.0f;
    Vertices.clear();
    MinY = 1.0f;
    Paths.clear();
    CurrPath = 0;
    MaxX = 0.0f;
    MinStyle = 0x7fffffff;
    MaxY = 0.0f;
    MaxStyle = -0x7fffffff;
}

// Computes the bounds over the stored vertices.
// FUNCTION: 0x009D5860
void GCompoundShape::PerceiveBounds(GCoordType *x1, GCoordType *y1, GCoordType *x2, GCoordType *y2) const
{
    *x1 = 1.0f;
    *y1 = 1.0f;
    *x2 = 0.0f;
    *y2 = 0.0f;
    if (Vertices.size())
    {
        *x1 = *x2 = Vertices[0].x;
        *y1 = *y2 = Vertices[0].y;
        for (unsigned i = 1; i < Vertices.size(); ++i)
        {
            const GPointType &p = Vertices[i];
            if (p.x < *x1)
                *x1 = p.x;
            if (p.y < *y1)
                *y1 = p.y;
            if (p.x > *x2)
                *x2 = p.x;
            if (p.y > *y2)
                *y2 = p.y;
        }
    }
}

// FUNCTION: 0x009D5940
void GCompoundShape::ScaleAndTranslate(GCoordType kx, GCoordType ky, GCoordType dx, GCoordType dy)
{
    unsigned i = 0;
    if (i < Vertices.size())
    {
        do
        {
            GPointType &point = Vertices[i];
            float x = point.x * kx;
            point.x = x + dx;
            float y = point.y * ky;
            point.y = y + dy;
            ++i;
        } while (i < Vertices.size());
    }
}

// From src/ThirdParty_Scaleform/0x009D59B0_FUN_009D59B0.cpp
// FUNCTION: 0x009D59B0
void GCompoundShape::RemoveShortSegments(GCoordType maxLen)
{
    for (unsigned i = 0; i < Paths.size(); ++i)
    {
        SPath &path = Paths[i];
        if (path.GetNumVertices() > 2)
        {
            unsigned start = path.StartVertex;
            unsigned end = path.GetNumVertices() - 1;
            GPointType prev = Vertices[start];
            for (unsigned j = 1; j < end; ++j)
            {
                unsigned index = start + j;
                GPointType &p = Vertices[index];
                if (fabsf(p.x - prev.x) + fabsf(p.y - prev.y) >= maxLen)
                    prev = p;
                else
                    p = prev;
            }
            unsigned index = start + end;
            prev = Vertices[index];
            index = start + end - 1;
            GPointType &p = Vertices[index];
            if (fabsf(p.x - prev.x) + fabsf(p.y - prev.y) < maxLen)
                p = prev;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D5D20_FUN_009D5D20.cpp
// FUNCTION: 0x009D5D20
void GCompoundShape::ExpandPathBounds(const SPath &path, GCoordType *x1, GCoordType *y1, GCoordType *x2, GCoordType *y2)
{
    for (unsigned i = 0; i < path.GetNumVertices(); ++i)
    {
        const GPointType &pt = path.GetVertex(i);
        if (pt.x < *x1)
            *x1 = pt.x;
        if (pt.y < *y1)
            *y1 = pt.y;
        if (pt.x > *x2)
            *x2 = pt.x;
        if (pt.y > *y2)
            *y2 = pt.y;
    }
}

// FUNCTION: 0x009D5DC0
bool GCompoundShape::PointInShape(GCoordType x, GCoordType y, bool nonZero) const
{
    int styleCount = 0;
    for (unsigned i = 0; i < Paths.size(); ++i)
    {
        const SPath &path = Paths[i];
        int lStyle = path.GetLeftStyle();
        int rStyle = path.GetRightStyle();
        if (lStyle != rStyle && path.GetNumVertices() > 1)
        {
            for (unsigned j = 1; j < path.GetNumVertices(); ++j)
            {
                GPointType p1 = path.GetVertex(j - 1);
                GPointType p2 = path.GetVertex(j);
                if (p1.y != p2.y)
                {
                    int dir = 1;
                    if (p2.y < p1.y)
                    {
                        p1 = path.GetVertex(j);
                        p2 = path.GetVertex(j - 1);
                        dir = -1;
                    }
                    if (y >= p1.y && y < p2.y)
                    {
                        double cross = x;
                        cross -= p2.x;
                        cross *= p2.y - p1.y;
                        cross -= (p2.x - p1.x) * (y - p2.y);
                        if ((float)cross > 0.0f)
                        {
                            if (nonZero)
                            {
                                if (lStyle >= 0)
                                    styleCount += (lStyle + 1) * dir;
                                if (rStyle >= 0)
                                    styleCount -= (rStyle + 1) * dir;
                            }
                            else
                            {
                                if (lStyle >= 0)
                                    styleCount ^= 1;
                                if (rStyle >= 0)
                                    styleCount ^= 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return styleCount != 0;
}

// Starts a new path at the current vertex count and widens the style index range.
// FUNCTION: 0x009D5FB0
void GCompoundShape::BeginPath(int lStyle, int rStyle, int lineStyle)
{
    Paths.add(SPath(this, Vertices.size(), lStyle, rStyle, lineStyle));
    CurrPath = &Paths.last();
    if (lStyle >= 0)
    {
        if (lStyle < MinStyle)
            MinStyle = lStyle;
        if (lStyle > MaxStyle)
            MaxStyle = lStyle;
    }
    if (rStyle >= 0)
    {
        if (rStyle < MinStyle)
            MinStyle = rStyle;
        if (rStyle > MaxStyle)
            MaxStyle = rStyle;
    }
}

// FUNCTION: 0x009D6050
void GCompoundShape::BeginPath(int left, int right, int line, GCoordType x, GCoordType y)
{
    BeginPath(left, right, line);
    Vertices.push_back(GPointType(x, y));
    ++CurrPath->NumVertices;
}

// Repeats the path's first vertex at its end when it has more than one.
// FUNCTION: 0x009D60D0
void GCompoundShape::ClosePath()
{
    if (CurrPath && CurrPath->NumVertices > 1)
    {
        const GPointType &first = CurrPath->GetVertex(0);
        AddVertex(first.x, first.y);
    }
}

// Splits the quadratic curve at its midpoint until the control point lies close
// enough to the chord, then emits the end point.
// FUNCTION: 0x009D6150
void GCompoundShape::flattenQuadraticCurve(GCoordType x1, GCoordType y1, GCoordType x2, GCoordType y2, GCoordType x3,
                                           GCoordType y3)
{
    GCoordType mx12 = (x2 + x1) * 0.5;
    GCoordType my12 = (y2 + y1) * 0.5;
    GCoordType mx23 = (x3 + x2) * 0.5;
    GCoordType my23 = (y3 + y2) * 0.5;
    GCoordType chordX = x3 - x1;
    GCoordType chordY = y3 - y1;
    GCoordType dist = (GCoordType)fabs(chordY * (x2 - x3) - chordX * (y2 - y3));
    if (dist > G_CollinearCurveEpsilon)
    {
        if (dist * dist <= ToleranceSquare * (chordX * chordX + chordY * chordY))
        {
            Vertices.push_back(GPointType(x3, y3));
            ++CurrPath->NumVertices;
            return;
        }
        GCoordType midX = (mx12 + mx23) * 0.5;
        GCoordType midY = (my12 + my23) * 0.5;
        flattenQuadraticCurve(x1, y1, mx12, my12, midX, midY);
        flattenQuadraticCurve(midX, midY, mx23, my23, x3, y3);
        return;
    }
    Vertices.push_back(GPointType(x3, y3));
    ++CurrPath->NumVertices;
}

// FUNCTION: 0x009D63C0
void GCompoundShape::AddCurve(GCoordType cx, GCoordType cy, GCoordType ax, GCoordType ay)
{
    const GPointType &p = Vertices.last();
    if (GMath2D::AbsCrossProduct(p, GPointType(cx, cy), GPointType(ax, ay)) < G_CollinearCurveEpsilon)
        AddVertex(ax, ay);
    else
        flattenQuadraticCurve(p.x, p.y, cx, cy, ax, ay);
}
