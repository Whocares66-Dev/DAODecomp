// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShape.h"

static __forceinline int HasShapeEdge(UByte record, UByte endOfShape, UByte edgeMask)
{
    if (record == endOfShape)
        return 0;
    if (record & edgeMask)
        return 1;
    return 0;
}

// FUNCTION: 0x00944BD0
GFxSwfPathData::PathsIterator::PathsIterator(const PathsIterator &other)
    : Stream(other.Stream), Fill0(other.Fill0), Fill1(other.Fill1), Line(other.Line), Record(other.Record),
      PathsCount(other.PathsCount), ShapesCount(other.ShapesCount), MoveX(other.MoveX), MoveY(other.MoveY),
      FillBase(other.FillBase), LineBase(other.LineBase), CurFillStylesNum(other.CurFillStylesNum),
      CurLineStylesNum(other.CurLineStylesNum), NumFillBits(other.NumFillBits), NumLineBits(other.NumLineBits),
      CurEdgesCount(other.CurEdgesCount), CurPathsCount(other.CurPathsCount), Ax(other.Ax), Ay(other.Ay), Cx(other.Cx),
      Cy(other.Cy), Dx(other.Dx), Dy(other.Dy), Sfactor(other.Sfactor), PathFlags(other.PathFlags)
{
}

// FUNCTION: 0x00945810
void GFxSwfPathData::EdgesIterator::GetMoveXY(Float *x, Float *y)
{
    *x = Float(pPathIter->MoveX);
    *y = Float(pPathIter->MoveY);
    if (pPathIter->PathFlags & 0x80)
    {
        *x = *x * pPathIter->Sfactor;
        *y = pPathIter->Sfactor * *y;
    }
}

// FUNCTION: 0x00945840
void GFxSwfPathData::EdgesIterator::GetEdge(Edge *out, bool midpoint)
{
    switch (pPathIter->Record)
    {
    case PathsIterator::Rec_CurveEdge:
        out->Cx = (float)(pPathIter->Cx + pPathIter->MoveX);
        out->Cy = (float)(pPathIter->Cy + pPathIter->MoveY);
        pPathIter->MoveX += pPathIter->Cx + pPathIter->Ax;
        pPathIter->MoveY += pPathIter->Cy + pPathIter->Ay;
        out->Ax = (float)pPathIter->MoveX;
        out->Ay = (float)pPathIter->MoveY;
        if (pPathIter->PathFlags & 0x80)
        {
            out->Cx = pPathIter->Sfactor * out->Cx;
            out->Cy = pPathIter->Sfactor * out->Cy;
            out->Ax = pPathIter->Sfactor * out->Ax;
            out->Ay = pPathIter->Sfactor * out->Ay;
        }
        out->Curve = true;
        ++EdgeIndex;
        pPathIter->ReadNext();
        return;
    case PathsIterator::Rec_StraightEdge:
        out->Ax = (float)(pPathIter->Dx + pPathIter->MoveX);
        out->Ay = (float)(pPathIter->Dy + pPathIter->MoveY);
        if (midpoint)
        {
            out->Cx = (float)(pPathIter->MoveX + pPathIter->Dx * 0.5);
            out->Cy = (float)(pPathIter->Dy * 0.5 + pPathIter->MoveY);
            if (pPathIter->PathFlags & 0x80)
            {
                out->Cx = pPathIter->Sfactor * out->Cx;
                out->Cy = pPathIter->Sfactor * out->Cy;
                out->Ax = pPathIter->Sfactor * out->Ax;
                out->Ay = pPathIter->Sfactor * out->Ay;
            }
            out->Curve = true;
        }
        else
        {
            if (pPathIter->PathFlags & 0x80)
            {
                out->Ax = pPathIter->Sfactor * out->Ax;
                out->Ay = pPathIter->Sfactor * out->Ay;
            }
            out->Curve = false;
        }
        pPathIter->MoveX += pPathIter->Dx;
        pPathIter->MoveY += pPathIter->Dy;
    }
    ++EdgeIndex;
    pPathIter->ReadNext();
}

// FUNCTION: 0x009459B0
void GFxSwfPathData::EdgesIterator::GetPlainEdge(PlainEdge *edge)
{
    SInt32 *point = edge->Data;
    switch (pPathIter->Record)
    {
    case PathsIterator::Rec_StraightEdge:
        *point++ = pPathIter->Dx;
        *point++ = pPathIter->Dy;
        pPathIter->MoveX += pPathIter->Dx;
        pPathIter->MoveY += pPathIter->Dy;
        break;
    case PathsIterator::Rec_CurveEdge:
        *point++ = pPathIter->Cx;
        *point++ = pPathIter->Cy;
        *point++ = pPathIter->Ax;
        *point++ = pPathIter->Ay;
        pPathIter->MoveX += pPathIter->Cx + pPathIter->Ax;
        pPathIter->MoveY += pPathIter->Cy + pPathIter->Ay;
        break;
    }
    edge->Size = point - edge->Data;
    ++EdgeIndex;
    pPathIter->ReadNext();
}

// FUNCTION: 0x00946A30
void GFxSwfPathData::PathsIterator::ReadNextEdge()
{
    while (!IsFinished())
    {
        ReadNext();
        if (Record != Rec_NonEdge)
            break;
    }
}

// FUNCTION: 0x00946A50
GFxSwfPathData::EdgesIterator::EdgesIterator(GFxSwfPathData::PathsIterator &athIterArg) : pPathIter(&athIterArg)
{
    EdgeIndex = 0;
    if (!(pPathIter->Record & PathsIterator::Rec_EdgeMask) && !pPathIter->IsFinished())
        pPathIter->ReadNextEdge();
}

// FUNCTION: 0x00946A80
UInt GFxSwfPathData::EdgesIterator::CalcEdgesCount()
{
    PlainEdge edge;
    while (HasShapeEdge(pPathIter->Record, PathsIterator::Rec_EndOfShape, PathsIterator::Rec_EdgeMask))
        GetPlainEdge(&edge);
    return EdgeIndex;
}

// FUNCTION: 0x009475D0
void GFxSwfPathData::PathsIterator::SkipComplex()
{
    EdgesIterator edges(*this);
    while (!edges.IsFinished())
    {
        switch (Record)
        {
        case Rec_StraightEdge:
            MoveX += Dx;
            MoveY += Dy;
            break;
        case Rec_CurveEdge:
            MoveX += Cx + Ax;
            MoveY += Cy + Ay;
            break;
        }
        ++edges.EdgeIndex;
        ReadNext();
    }
}

// FUNCTION: 0x00947650
UInt GFxSwfPathData::PathsIterator::GetEdgesCount() const
{
    PathsIterator itVar(*this);
    return EdgesIterator(itVar).CalcEdgesCount();
}

// FUNCTION: 0x00947680
UInt GFxSwfPathData::EdgesIterator::GetEdgesCount() const
{
    PathsIterator paths(*pPathIter);
    EdgesIterator edges(paths);
    return edges.CalcEdgesCount();
}
