// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxVirtualPathIterator.h"
#include "gfx/GMath2D.h"
#include <string.h>

static UInt32 GFx_ComputeBernsteinHash(const void *bufArg, UInt sizeArg, UInt32 seedArg = 5381)
{
    const UByte *dataVar = (const UByte *)bufArg;
    UInt32 hashVar = seedArg;
    while (sizeArg)
    {
        sizeArg--;
        hashVar = ((hashVar << 5) + hashVar) ^ (UInt)dataVar[sizeArg];
    }
    return hashVar;
}

// FUNCTION: 0x00945AD0
void GFxShapeNoStyles::vf18(UInt *shapes, UInt *paths) const
{
    if (shapes)
        *shapes = Paths.ShapesCount;
    if (paths)
        *paths = Paths.PathsCount;
}

// FUNCTION: 0x00947E20
UInt32 GFxShapeNoStyles::ComputeGeometryHash() const
{
    UInt32 hash = 5381;
    UInt shapesCnt = 0, pathsCnt = 0;
    vf18(&shapesCnt, &pathsCnt);
    hash = GFx_ComputeBernsteinHash(&shapesCnt, sizeof(shapesCnt), hash);
    hash = GFx_ComputeBernsteinHash(&pathsCnt, sizeof(pathsCnt), hash);
    GFxPathData::PathsIterator pit = GFxPathData::PathsIterator(this);

    while (!pit.IsFinished())
    {
        UInt styles[3];
        pit.GetStyles(&styles[0], &styles[1], &styles[2]);

        GFxPathData::EdgesIterator eit = pit.GetEdgesIterator();

        Float mx[2];
        eit.GetMoveXY(&mx[0], &mx[1]);
        hash = GFx_ComputeBernsteinHash(&styles, sizeof(styles), hash);
        hash = GFx_ComputeBernsteinHash(&mx, sizeof(mx), hash);

        while (!eit.IsFinished())
        {
            GFxPathData::EdgesIterator::PlainEdge edge;
            eit.GetPlainEdge(&edge);
            hash = GFx_ComputeBernsteinHash(&edge.Data, edge.Size * sizeof(SInt32), hash);
        }
        pit.AdvanceBy(eit);
    }
    return hash;
}

// FUNCTION: 0x00947F50
bool GFxShapeNoStyles::FUN_00947F50(const GFxShapeBase &other) const
{
    UInt shapes = 0, paths = 0;
    vf18(&shapes, &paths);
    UInt otherShapes = 0, otherPaths = 0;
    other.vf18(&otherShapes, &otherPaths);
    if (shapes != otherShapes || paths != otherPaths)
        return false;

    GFxPathData::PathsIterator left(this), right(&other);
    while (!left.IsFinished())
    {
        if (right.IsFinished())
            return false;

        UInt leftStyles[3], rightStyles[3];
        left.GetStyles(&leftStyles[0], &leftStyles[1], &leftStyles[2]);
        right.GetStyles(&rightStyles[0], &rightStyles[1], &rightStyles[2]);
        if (memcmp(leftStyles, rightStyles, sizeof(leftStyles)) != 0)
            return false;

        GFxPathData::EdgesIterator leftEdges(left), rightEdges(right);
        Float leftX, leftY, rightX, rightY;
        leftEdges.GetMoveXY(&leftX, &leftY);
        rightEdges.GetMoveXY(&rightX, &rightY);
        if (leftX != rightX || leftY != rightY || leftEdges.GetEdgesCount() != rightEdges.GetEdgesCount())
            return false;

        while (!leftEdges.IsFinished())
        {
            if (rightEdges.IsFinished())
                return false;
            GFxPathData::EdgesIterator::PlainEdge a, b;
            leftEdges.GetPlainEdge(&a);
            rightEdges.GetPlainEdge(&b);
            if (a.Size != b.Size || memcmp(a.Data, b.Data, a.Size * sizeof(a.Data[0])) != 0)
                return false;
        }
        left.AdvanceBy(leftEdges);
        right.AdvanceBy(rightEdges);
    }
    return true;
}

// FUNCTION: 0x009482B0
void GFxShapeNoStyles::FUN_009482B0(GRectF *r) const
{
    r->Left = 1e10f;
    r->Top = 1e10f;
    r->Right = -1e10f;
    r->Bottom = -1e10f;

    GFxPathData::PathsIterator it = GFxPathData::PathsIterator(this);
    while (!it.IsFinished())
    {
        if (it.IsNewShape())
        {
            it.Skip();
            continue;
        }

        GFxPathData::EdgesIterator edgesIt = it.GetEdgesIterator();
        Float ax, ay;
        edgesIt.GetMoveXY(&ax, &ay);
        r->ExpandToPoint(ax, ay);

        while (!edgesIt.IsFinished())
        {
            GFxPathData::EdgesIterator::Edge edge;
            edgesIt.GetEdge(&edge);
            if (edge.Curve)
            {
                Float t, x, y;
                t = GMath2D::CalcQuadCurveExtremum(ax, edge.Cx, edge.Ax);
                if (t > 0 && t < 1)
                {
                    GMath2D::CalcPointOnQuadCurve(ax, ay, edge.Cx, edge.Cy, edge.Ax, edge.Ay, t, &x, &y);
                    r->ExpandToPoint(x, y);
                }
                t = GMath2D::CalcQuadCurveExtremum(ay, edge.Cy, edge.Ay);
                if (t > 0 && t < 1)
                {
                    GMath2D::CalcPointOnQuadCurve(ax, ay, edge.Cx, edge.Cy, edge.Ax, edge.Ay, t, &x, &y);
                    r->ExpandToPoint(x, y);
                }
            }
            r->ExpandToPoint(edge.Ax, edge.Ay);
            ax = edge.Ax;
            ay = edge.Ay;
        }
        it.AdvanceBy(edgesIt);
    }
}

// Virtual slot 7: forwards to GFxShapeNoStyles::ComputeGeometryHash().
// FUNCTION: 0x00948C70
UInt32 GFxShapeNoStyles::vf07() const
{
    return ComputeGeometryHash();
}

// Virtual slot 8: forwards to the packed-shape geometry comparison helper.
// FUNCTION: 0x00948C80
bool GFxShapeNoStyles::vf08(const GFxShapeBase &other) const
{
    return FUN_00947F50(other);
}

// Virtual slot 5: forwards to the packed-shape bounds computation helper.
// FUNCTION: 0x00948C90
void GFxShapeNoStyles::ComputeBound(GRectF *out) const
{
    FUN_009482B0(out);
}

// Returns the address of the shape's PathsInfo block (+0x3C).

// FUNCTION: 0x0094C380
GFxShapeNoStyles::GFxShapeNoStyles(UInt pageSize) : PathAllocator(pageSize), Paths()
{
}

// FUNCTION: 0x0094C3B0
const UByte *GFxShapeNoStyles::vf16() const
{
    return reinterpret_cast<const UByte *>(&Paths);
}

// Inlined into the deleting destructor 0x0094C3C0: the path allocator, then the
// shape base.
GFxShapeNoStyles::~GFxShapeNoStyles()
{
}

// FUNCTION: 0x00948CA0
GFxShapeBase::PathsIterator *GFxShapeNoStyles::GetPathsIterator() const
{
    return new GFxVirtualPathIterator<GFxShapeNoStyles, GFxPathData>(this);
}
// FUNCTION: 0x009444F0 GMath2D::CalcPointOnQuadCurve
// FUNCTION: 0x00947120 GFxPathData::PathsIterator::Skip
