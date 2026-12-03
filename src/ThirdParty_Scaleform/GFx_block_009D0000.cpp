// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMesh.h"
#include "gfx/GTessellator.h"
#include "gfx/GCompoundShape.h"
#include <math.h>
#include <string.h>

extern const float DAT_00B55020;

static __forceinline Float absval(Float x)
{
    return x >= 0.0f ? x : -x;
}

static __forceinline Float maxval(Float x, Float y)
{
    return x < y ? y : x;
}

// From src/ThirdParty_Scaleform/0x009D0730_FUN_009D0730.cpp
// FUNCTION: 0x009D0730
void GFxMesh::SetEdgeAAStyles(UInt count, UInt style0, UInt style1, UInt style2)
{
    StyleCount = count;
    Styles[0] = style0;
    Styles[1] = style1;
    Styles[2] = style2;
}

// From src/ThirdParty_Scaleform/0x009D0750_FUN_009D0750.cpp
// FUNCTION: 0x009D0750
void GFxCachedStroke::BoundCheckPoint(GPointF *ppt, Float sx, Float sy)
{
    GUNUSED2(sx, sy);
    if (fabs(ppt->x) > 32767.0)
        ppt->x = ppt->x > 32767.0f ? 32767.0f : -32768.0f;
    if (fabs(ppt->y) > 32767.0)
        ppt->y = ppt->y > 32767.0f ? 32767.0f : -32768.0f;
}

// From src/ThirdParty_Scaleform/0x009D0900_FUN_009D0900.cpp
// FUNCTION: 0x009D0900
bool GFxMeshSet::Scale9GridFits(const Float *key) const
{
    if (!Scale9GridKey)
        return false;
    return memcmp(Scale9GridKey, key, GFxScale9GridInfo::KeySize * sizeof(Float)) == 0;
}

// From src/ThirdParty_Scaleform/0x009D0B40_FUN_009D0B40.cpp
// FUNCTION: 0x009D0B40
void GFxMeshSet::SetShapeBounds(const GRectF &r, Float strokeExtent)
{
    Float a = absval(r.Bottom);
    Float b = absval(r.Top);
    Float c = maxval(a, b);
    Float d = absval(r.Right);
    Float e = absval(r.Left);
    Float f = maxval(d, e);
    Float z = maxval(c, f);
    if (z < 0.01f)
    {
        (volatile Float &)ScaleMultiplier = 1.0f;
        ScaleMultiplierInv = 1.0f / (volatile Float &)ScaleMultiplier;
        return;
    }
    Float m = (Float)(strokeExtent + strokeExtent + 50.0 + 20.0);
    m = (Float)(m < 2000.0 ? (double)DAT_00B55020 : (double)m);
    z += m;
    (volatile Float &)ScaleMultiplier = (Float)(32766.0 / z);
    ScaleMultiplierInv = 1.0f / (volatile Float &)ScaleMultiplier;
}

// From src/ThirdParty_Scaleform/0x009D1A40_FUN_009D1A40.cpp
// FUNCTION: 0x009D1A40
void GFxMesh::AddTriangles(UInt style, const GTessellator &sourceTess)
{
    UPInt baseIdx = TriangleIndices.size();
    if (baseIdx == 0)
    {
        Styles[0] = style;
        StyleCount = 1;
    }
    UInt numTris = sourceTess.GetNumTriangles();
    TriangleIndices.resize(baseIdx + numTris * 3);
    for (UInt i = 0; i < numTris; ++i)
    {
        const GTessellator::TriangleType &t = sourceTess.GetTriangle(i);
        TriangleIndices[baseIdx++] = (UInt16)t.v1;
        TriangleIndices[baseIdx++] = (UInt16)t.v2;
        TriangleIndices[baseIdx++] = (UInt16)t.v3;
    }
}

// From src/ThirdParty_Scaleform/0x009D1B50_FUN_009D1B50.cpp
// FUNCTION: 0x009D1B50
void GFxCachedStroke::AddShapePathVertices(const GCompoundShape &shape, UInt pathIndex, Float scaleMultiplier)
{
    const GCompoundShape::SPath &path = shape.GetPath(pathIndex);
    UPInt baseIdx = Coords.size();
    if (baseIdx == 0)
        Style = path.GetLineStyle();
    UInt numVerts = path.GetNumVertices();
    UInt n = numVerts * 2;
    Coords.resize(baseIdx + n);
    for (UInt i = 0; i < numVerts; ++i)
    {
        Coords[baseIdx + i * 2] = (SInt16)(path.GetVertex(i).x * scaleMultiplier);
        Coords[baseIdx + i * 2 + 1] = (SInt16)(path.GetVertex(i).y * scaleMultiplier);
    }
    CoordCounts.push_back(n);
}
