// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeNoStyles.h"

static UInt32 GFx_ComputeBernsteinHash(const void* bufArg, UInt sizeArg, UInt32 seedArg = 5381)
{
    const UByte* dataVar = (const UByte*) bufArg;
    UInt32 hashVar = seedArg;
    while (sizeArg)
    {
        sizeArg--;
        hashVar = ((hashVar << 5) + hashVar) ^ (UInt)dataVar[sizeArg];
    }
    return hashVar;
}

// FUNCTION: 0x00945AD0
void GFxShapeNoStyles::vf18(UInt* shapes, UInt* paths) const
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

// Virtual slot 7: forwards to GFxShapeNoStyles::ComputeGeometryHash().
// FUNCTION: 0x00948C70
UInt32 GFxShapeNoStyles::vf07() const
{
    return ComputeGeometryHash();
}

// Virtual slot 8: forwards to the packed-shape geometry comparison helper.
// FUNCTION: 0x00948C80
bool GFxShapeNoStyles::vf08(const GFxShapeBase& other) const
{
    return FUN_00947F50(other);
}

// Virtual slot 5: forwards to the packed-shape bounds computation helper.
// FUNCTION: 0x00948C90
void GFxShapeNoStyles::ComputeBound(GRectF* out) const
{
    FUN_009482B0(out);
}

// Returns the address of the shape's PathsInfo block (+0x3C).

// FUNCTION: 0x0094C380
GFxShapeNoStyles::GFxShapeNoStyles(UInt pageSize)
    : PathAllocator(pageSize), Paths()
{
}

// FUNCTION: 0x0094C3B0
const UByte* GFxShapeNoStyles::vf16() const
{
    return reinterpret_cast<const UByte*>(&Paths);
}
