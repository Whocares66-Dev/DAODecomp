// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxEdgeAAGen.h"
#include "gfx/GFxEdgeAAGenerator_VertexCollector.h"
#include "gfx/GFxVertex.h"
#include "gfx/GFxStyles.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GTessellator.h"
#include <math.h>

// Corner colour propagation for one triangle (0x009EB390, 0x009EB820).
__declspec(noinline) void UpdateTriangleColors(GRenderer::VertexXY16iC32 &v1, GRenderer::VertexXY16iC32 &v2,
                                               GRenderer::VertexXY16iC32 &v3, int id1, int id2, int id3);

__declspec(noinline) void UpdateTriangleColors(GRenderer::VertexXY16iCF32 &v1, GRenderer::VertexXY16iCF32 &v2,
                                               GRenderer::VertexXY16iCF32 &v3, int id1, int id2, int id3);

float FUN_009EB050(short *, short *, short *);

__forceinline void blend(short *p, short *a, short *b)
{
    float t = FUN_009EB050(p, a, b);
    unsigned x = *(unsigned *)(a + 2), y = *(unsigned *)(b + 2);
    float blue = (float)(x & 255);
    float green = (float)((x >> 8) & 255);
    float red = (float)((x >> 16) & 255);
    unsigned r = (unsigned)(float)(red + t * ((float)((y >> 16) & 255) - red));
    unsigned g = (unsigned)(float)(green + t * ((float)((y >> 8) & 255) - green));
    unsigned bl = (unsigned)(float)(blue + t * ((float)(y & 255) - blue));
    *(unsigned *)(p + 2) |= ((r << 8 | g) << 8 | bl);
}

struct Vertex
{
    short x, y;
    unsigned color;
};

// Interpolates vertex colors for clipped vertices.
__forceinline void interpolate(Vertex *out, Vertex *a, Vertex *b)
{
    unsigned ac = a->color, bc = b->color;
    if (ac == bc)
    {
        out->color = ac;
        return;
    }
    float t = FUN_009EB050((short *)out, (short *)a, (short *)b);
    float a0 = (float)(unsigned char)ac;
    float a1 = (float)((unsigned char *)&a->color)[1];
    float a2 = (float)((unsigned char *)&a->color)[2];
    float a3 = (float)((unsigned char *)&a->color)[3];
    unsigned c3 = (unsigned)(float)(a3 + t * ((float)((unsigned char *)&b->color)[3] - a3));
    unsigned c2 = (unsigned)(float)(a2 + t * ((float)((unsigned char *)&b->color)[2] - a2));
    unsigned c1 = (unsigned)(float)(a1 + t * ((float)((unsigned char *)&b->color)[1] - a1));
    unsigned c0 = (unsigned)(float)(a0 + t * ((float)(unsigned char)bc - a0));
    out->color = (((c3 << 8) | c2) << 8 | c1) << 8 | c0;
}

__forceinline void interpolateShared(Vertex *out, Vertex *a, Vertex *b, unsigned &bc)
{
    unsigned ac = a->color;
    bc = b->color;
    if (ac == bc)
    {
        out->color = ac;
        return;
    }
    float t = FUN_009EB050((short *)out, (short *)a, (short *)b);
    float a0 = (float)(unsigned char)ac;
    float a1 = (float)((unsigned char *)&a->color)[1];
    float a2 = (float)((unsigned char *)&a->color)[2];
    float a3 = (float)((unsigned char *)&a->color)[3];
    unsigned c3 = (unsigned)(float)(a3 + t * ((float)((unsigned char *)&b->color)[3] - a3));
    unsigned c2 = (unsigned)(float)(a2 + t * ((float)((unsigned char *)&b->color)[2] - a2));
    unsigned c1 = (unsigned)(float)(a1 + t * ((float)((unsigned char *)&b->color)[1] - a1));
    unsigned c0 = (unsigned)(float)(a0 + t * ((float)(unsigned char)bc - a0));
    out->color = (((c3 << 8) | c2) << 8 | c1) << 8 | c0;
}

// From src/ThirdParty_Scaleform/0x009EB020_FUN_009EB020.cpp
// FUNCTION: 0x009EB020
void GFxEdgeAAGenerator::ProcessAndSortEdges(GCoordType width, GEdgeAA::AA_Method aaMethod)
{
    EdgeAA.ProcessEdges(width, aaMethod);
    if (UsingTextures)
        EdgeAA.SortTrianglesByStyle();
}

static __forceinline float upper(float x, float hi)
{
    return x < hi ? x : hi;
}

static __forceinline float lower(float x, float lo)
{
    return x < lo ? lo : x;
}

static __forceinline float clamp(float x, float lo, float hi)
{
    return lower(upper(x, hi), lo);
}

// Computes the clamped projection of a point onto a segment.
// From src/ThirdParty_Scaleform/0x009EB050_FUN_009EB050.cpp
// FUNCTION: 0x009EB050
float FUN_009EB050(short *p, short *a, short *b)
{
    float result = 0.5f;
    float dx = (float)(int)b[0] - (float)(int)a[0];
    float dy = (float)(int)b[1] - (float)(int)a[1];
    float len = dx * dx + dy * dy;
    if (fabs(len) > 0.0001)
    {
        float py = (float)(int)p[1] - (float)(int)a[1];
        float px = (float)(int)p[0] - (float)(int)a[0];
        float dot = py * dy + px * dx;
        float t = dot / len;
        result = clamp(t, 0.0f, 1.0f);
    }
    return result;
}

// FUNCTION: 0x009EB170 GEdgeAA::GEdgeAA

// FUNCTION: 0x009EB1E0
GFxEdgeAAGenerator::GFxEdgeAAGenerator(GTessellator &tess, const GFxFillStyle *pfills, UPInt fillsNum)
{
    DefFactorRGB = 0x00000000;

    pFills = pfills;
    FillsNum = fillsNum;
    if (pFills && FillsNum == 0)
        pFills = 0;

    UsingTextures = 0;

    UInt i;
    for (i = 0; i < tess.GetNumVertices(); i++)
        EdgeAA.AddVertex(tess.GetVertex(i));

    int fillSize = pFills ? (int)FillsNum : 0;

    for (i = 0; i < tess.GetNumMonotones(); i++)
    {
        const GTessellator::MonotoneType &m = tess.GetMonotone(i);
        int style = (int)m.style - 1;
        if ((style < fillSize) && (pFills[style].GetType() != 0))
        {
            style |= StyleTextureBit;
            UsingTextures = 1;
        }

        tess.TriangulateMonotone(i);

        UInt triangleCount = tess.GetNumTriangles();
        UInt triangle;
        for (triangle = 0; triangle < triangleCount; triangle++)
        {
            const GTessellator::TriangleType &t = tess.GetTriangle(triangle);
            EdgeAA.AddTriangle(t.v1, t.v2, t.v3, style);
        }
    }
}

// FUNCTION: 0x009EB350
GFxEdgeAAGenerator::~GFxEdgeAAGenerator()
{
}

// From src/ThirdParty_Scaleform/0x009EB390_FUN_009EB390.cpp
// FUNCTION: 0x009EB390
void UpdateTriangleColors(GRenderer::VertexXY16iC32 &v1, GRenderer::VertexXY16iC32 &v2, GRenderer::VertexXY16iC32 &v3,
                          int id1, int id2, int id3)
{
    if (id1 & 0xc0000000)
    {
        if (id2 & 0xc0000000)
        {
            if (!(id3 & 0xc0000000))
            {
                v1.Color |= v3.Color & 0xffffff;
                v2.Color |= v3.Color & 0xffffff;
            }
        }
        else if (id3 & 0xc0000000)
        {
            v1.Color |= v2.Color & 0xffffff;
            v3.Color |= v2.Color & 0xffffff;
        }
        else
            blend(&v1.x, &v2.x, &v3.x);
    }
    else if (id2 & 0xc0000000)
    {
        if (id3 & 0xc0000000)
        {
            v2.Color |= v1.Color & 0xffffff;
            v3.Color |= v1.Color & 0xffffff;
        }
        else
            blend(&v2.x, &v1.x, &v3.x);
    }
    else if (id3 & 0xc0000000)
        blend(&v3.x, &v1.x, &v2.x);
}

// From src/ThirdParty_Scaleform/0x009EB820_FUN_009EB820.cpp
// FUNCTION: 0x009EB820
void UpdateTriangleColors(GRenderer::VertexXY16iCF32 &v1, GRenderer::VertexXY16iCF32 &v2,
                          GRenderer::VertexXY16iCF32 &v3, int id1, int id2, int id3)
{
    unsigned cachedColor;
    if (id1 & 0xc0000000)
    {
        if (id2 & 0xc0000000)
        {
            if (!(id3 & 0xc0000000))
            {
                v1.Color = v3.Color;
                v2.Color = v3.Color;
            }
        }
        else if (id3 & 0xc0000000)
        {
            v1.Color = v2.Color;
            v3.Color = v2.Color;
        }
        else
            interpolateShared(reinterpret_cast<Vertex *>(&v1), reinterpret_cast<Vertex *>(&v2),
                              reinterpret_cast<Vertex *>(&v3), cachedColor);
    }
    else if (id2 & 0xc0000000)
    {
        if (id3 & 0xc0000000)
        {
            v2.Color = v1.Color;
            v3.Color = v1.Color;
        }
        else
            interpolateShared(reinterpret_cast<Vertex *>(&v2), reinterpret_cast<Vertex *>(&v1),
                              reinterpret_cast<Vertex *>(&v3), cachedColor);
    }
    else if (id3 & 0xc0000000)
        interpolate(reinterpret_cast<Vertex *>(&v3), reinterpret_cast<Vertex *>(&v1), reinterpret_cast<Vertex *>(&v2));
}

// FUNCTION: 0x009EBDC0
void GFxEdgeAAGenerator::UpdateEdgeAATriangleColors(GFxVertexArray *pvertices)
{
    GRenderer::VertexFormat vf = pvertices->GetFormat();
    UInt i;

    if (!pvertices->GetSize())
        return;

    switch (vf)
    {
    case GRenderer::Vertex_XY16iC32: {
        GRenderer::VertexXY16iC32 *prawVertices = (GRenderer::VertexXY16iC32 *)pvertices->GetVertexPtr(0);
        for (i = 0; i < EdgeAA.GetNumTriangles(); i++)
        {
            const GEdgeAA::TriangleType &t = EdgeAA.GetTriangle(i);
            UpdateTriangleColors(prawVertices[t.v1], prawVertices[t.v2], prawVertices[t.v3], EdgeAA.GetVertex(t.v1).id,
                                 EdgeAA.GetVertex(t.v2).id, EdgeAA.GetVertex(t.v3).id);
        }
    }
    break;

    case GRenderer::Vertex_XY16iCF32: {
        GRenderer::VertexXY16iCF32 *prawVertices = (GRenderer::VertexXY16iCF32 *)pvertices->GetVertexPtr(0);
        for (i = 0; i < EdgeAA.GetNumTriangles(); i++)
        {
            const GEdgeAA::TriangleType &t = EdgeAA.GetTriangle(i);
            UpdateTriangleColors(prawVertices[t.v1], prawVertices[t.v2], prawVertices[t.v3], EdgeAA.GetVertex(t.v1).id,
                                 EdgeAA.GetVertex(t.v2).id, EdgeAA.GetVertex(t.v3).id);
        }
    }
    break;

    default:
        break;
    }
}

// FUNCTION: 0x009EBF50
void GFxEdgeAAGenerator::AddTrianglesAndUpdateColors(GFxVertexArray *pvertices, GFxMesh *pmesh)
{
    UInt i;
    for (i = 0; i < EdgeAA.GetNumTriangles(); i++)
    {
        const GEdgeAA::TriangleType &t = EdgeAA.GetTriangle(i);
        pmesh->AddTriangle((UInt16)t.v1, (UInt16)t.v2, (UInt16)t.v3);
    }
    UpdateEdgeAATriangleColors(pvertices);
}

// FUNCTION: 0x009EC010
bool GFxEdgeAAGenerator::GenerateSolidMesh(GFxVertexArray *pvertices, GFxMesh *pmesh, Float scaleMultiplier)
{
    pvertices->Resize(EdgeAA.GetNumVertices());

    int fillsSize = pFills ? (int)FillsNum : 0;

    UInt i;
    for (i = 0; i < EdgeAA.GetNumVertices(); i++)
    {
        const GEdgeAA::VertexType &v = EdgeAA.GetVertex(i);
        GFxVertexRef cv = pvertices->GetVertexRef(i);

        cv.InitVertex(v.x * scaleMultiplier, v.y * scaleMultiplier);

        if (v.id == -1)
        {
            cv.SetFactor(DefFactorRGB);
        }
        else
        {
            int id = v.id & ~StyleTextureBit;
            if (id >= fillsSize)
                cv.SetColor(0xFFFFFFFF);
            else if (pFills[id].GetType() == 0)
                cv.SetColor(GetProcessedColor(id));
            cv.SetFactor(DefFactorRGB | 0xFF000000);
        }
    }

    AddTrianglesAndUpdateColors(pvertices, pmesh);
    return 1;
}

// FUNCTION: 0x009EC160
bool GFxEdgeAAGenerator::GenerateSolidMesh(GFxVertexArray *pvertices, GFxMesh *pmesh, const GRenderer::Matrix &mat)
{
    pvertices->Resize(EdgeAA.GetNumVertices());

    int fillsSize = pFills ? (int)FillsNum : 0;
    UInt i;
    GPointF pt;

    for (i = 0; i < EdgeAA.GetNumVertices(); i++)
    {
        const GEdgeAA::VertexType &v = EdgeAA.GetVertex(i);
        GFxVertexRef cv = pvertices->GetVertexRef(i);

        mat.Transform(&pt, GPointF(v.x, v.y));

        if (fabsf(pt.x) > 32767.0f)
            pt.x = (pt.x > 32767.0f) ? 32767.0f : -32768.0f;
        if (fabsf(pt.y) > 32767.0f)
            pt.y = (pt.y > 32767.0f) ? 32767.0f : -32768.0f;

        cv.InitVertex(pt.x, pt.y, 0);

        if (v.id == -1)
        {
            cv.SetFactor(DefFactorRGB);
        }
        else
        {
            int id = v.id & ~StyleTextureBit;
            if (id >= fillsSize)
                cv.SetColor(0xFFFFFFFF);
            else if (pFills[id].GetType() == 0)
                cv.SetColor(GetProcessedColor(id));
            cv.SetFactor(DefFactorRGB | 0xFF000000);
        }
    }

    AddTrianglesAndUpdateColors(pvertices, pmesh);
    return 1;
}

// FUNCTION: 0x009EC340
UInt GFxEdgeAAGenerator_VertexCollector::AssignFactor(UInt index, UInt32 factor)
{
    GFxVertexRef vertex = NewVertices[index];
    if (UsedVertices[index] == ~0u)
    {
        UsedVertices[index] = index;
        vertex.SetFactor(factor);
        return index;
    }
    if (vertex.GetFactor() == factor)
        return index;
    while (UsedVertices[index] != index)
    {
        index = UsedVertices[index];
        if (NewVertices[index].GetFactor() == factor)
            return index;
    }
    vertex = NewVertices[index];
    UInt32 color = vertex.GetColor();
    Float x, y;
    vertex.GetXY(&x, &y);
    UsedVertices[index] = NewVertices.GetSize();
    UInt next = NewVertices.GetSize();
    UsedVertices.push_back(next);
    vertex = NewVertices.AppendVertex();
    vertex.InitVertex(x, y, color);
    vertex.SetFactor(factor);
    return next;
}

// Shared ICF stub (0x004621C0).
UInt GFxEdgeAAGenerator::GetVertexCount() const
{
    return EdgeAA.GetNumVertices();
}

// FUNCTION: 0x009EC480
GFxEdgeAAGenerator_VertexCollector::GFxEdgeAAGenerator_VertexCollector(GFxVertexArray *vertices, UInt count)
    : NewVertices(*vertices)
{
    NewVertices.Resize(count);
    UsedVertices.resize(count);
    for (UInt i = 0; i < UsedVertices.size(); ++i)
        UsedVertices[i] = ~0u;
}

// Batches edge-AA triangles by fill and assigns factors to their shared vertices.
// FUNCTION: 0x009EC4E0
UInt GFxEdgeAAGenerator::GenerateTexturedMeshes(GFxVertexArray *vertices, GTL::garray<GFxMesh> *meshes, Float scale)
{
    GFxEdgeAAGenerator_VertexCollector collector(vertices, EdgeAA.GetNumVertices());
    bool hasColor = false;
    for (UInt i = 0; i < EdgeAA.GetNumVertices(); ++i)
    {
        const GEdgeAA::VertexType &src = EdgeAA.GetVertex(i);
        GFxVertexRef dst = (*vertices)[i];
        dst.InitVertex(src.x * scale, src.y * scale);
        if (src.id == -1)
            dst.SetFactor(0);
        else
        {
            int fill = src.id & ~StyleTextureBit;
            if (fill >= (int)FillsNum)
                dst.SetColor(~0u);
            else if (pFills[fill].IsSolidFill())
            {
                GColor color = pFills[fill].GetColor();
                UInt32 original = color.Raw;
                color.SetBlue((UByte)(original >> 16));
                color.SetRed((UByte)original);
                dst.SetColor(color.Raw);
                hasColor = true;
            }
            dst.SetFactor(0xff000000);
        }
    }
    UpdateEdgeAATriangleColors(vertices);
    int lastStyle1 = -1, lastStyle2 = -1, lastStyle3 = -1;
    UInt meshCount = 0;
    for (UInt i = 0; i < EdgeAA.GetNumTriangles(); ++i)
    {
        const GEdgeAA::TriangleType &tri = EdgeAA.GetTriangle(i);
        const GEdgeAA::VertexType &corner1 = EdgeAA.GetVertex(tri.v1);
        const GEdgeAA::VertexType &corner2 = EdgeAA.GetVertex(tri.v2);
        const GEdgeAA::VertexType &corner3 = EdgeAA.GetVertex(tri.v3);
        bool texture1 = ((corner1.id & StyleTextureBit) && corner1.id != -1);
        bool texture2 = ((corner2.id & StyleTextureBit) && corner2.id != -1);
        bool texture3 = ((corner3.id & StyleTextureBit) && corner3.id != -1);
        bool textured = texture1 | texture2 | texture3;
        if ((lastStyle1 != corner1.id && texture1) || (lastStyle2 != corner2.id && texture2) ||
            (lastStyle3 != corner3.id && texture3) || i == 0)
        {
            GRenderer::GouraudFillType type = GRenderer::GFill_Color;
            if (textured)
            {
                type = hasColor ? GRenderer::GFill_1TextureColor : GRenderer::GFill_1Texture;
                if (texture1 && texture2 && texture3 && (corner3.id != corner2.id || corner3.id != corner1.id))
                    type = GRenderer::GFill_2Texture;
            }
            bool reuseMesh = false;
            if (type == GRenderer::GFill_1TextureColor || type == GRenderer::GFill_1Texture ||
                type == GRenderer::GFill_2Texture)
            {
                bool lastStyle1IsTexture = ((lastStyle1 & StyleTextureBit) && lastStyle1 != -1);
                if (lastStyle3 == corner3.id &&
                    (lastStyle1 == corner1.id || corner1.id == corner3.id ||
                     (type == GRenderer::GFill_1TextureColor && (!texture1 || !lastStyle1IsTexture))))
                {
                    if (texture2)
                    {
                        if (corner2.id == corner3.id || corner2.id == corner1.id)
                        {
                            bool lastStyle2IsTexture = (lastStyle2 & StyleTextureBit) && lastStyle2 != -1;
                            if (!lastStyle2IsTexture)
                                reuseMesh = true;
                            else if (lastStyle2 == corner3.id || lastStyle2 == corner1.id ||
                                     type != GRenderer::GFill_2Texture)
                                reuseMesh = true;
                        }
                    }
                    else if (!lastStyle1IsTexture && lastStyle1 == lastStyle3)
                        reuseMesh = true;
                }
            }
            // A reused mesh still advances the style history for the next triangle.
            lastStyle1 = corner1.id;
            lastStyle2 = corner2.id;
            lastStyle3 = corner3.id;
            if (!reuseMesh)
            {
                meshes->resize(meshes->size() + 1);
                ++meshCount;
                meshes->back().SetGouraudFillType(type);
                switch (type)
                {
                case GRenderer::GFill_1Texture:
                case GRenderer::GFill_1TextureColor: {
                    UInt primary = (lastStyle3 == -1 ? ~0u : (lastStyle3 & ~StyleTextureBit));
                    meshes->back().SetEdgeAAStyles(1, primary, ~0u, ~0u);
                    break;
                }
                case GRenderer::GFill_2Texture: {
                    int second = lastStyle3 == lastStyle2 ? lastStyle1 : lastStyle2;
                    UInt secondary = (second == -1 ? ~0u : (second & ~StyleTextureBit));
                    UInt primary = (lastStyle3 == -1 ? ~0u : (lastStyle3 & ~StyleTextureBit));
                    meshes->back().SetEdgeAAStyles(2, primary, secondary, ~0u);
                    break;
                }
                default:
                    meshes->back().SetEdgeAAStyles(0, ~0u, ~0u, ~0u);
                }
            }
        }
        if (textured)
        {
            UInt index1 = tri.v1, index2 = tri.v2, index3 = tri.v3;
            UInt32 factor1 = collector[index1].GetFactor() & 0xff000000;
            UInt32 factor2 = collector[index2].GetFactor() & 0xff000000;
            UInt32 factor3 = collector[index3].GetFactor() & 0xff000000;
            if (texture3)
            {
                factor3 |= 0xffffff;
                if (corner2.id == corner3.id || corner2.id == -1)
                {
                    factor2 |= 0xffffff;
                    if (corner1.id == corner2.id || corner1.id == -1)
                        factor1 |= 0xffffff;
                }
                else if (corner1.id == corner3.id || corner1.id == -1)
                    factor1 |= 0xffffff;
            }
            index1 = collector.AssignFactor(index1, factor1);
            index2 = collector.AssignFactor(index2, factor2);
            index3 = collector.AssignFactor(index3, factor3);
            meshes->back().AddTriangle((UInt16)index1, (UInt16)index2, (UInt16)index3);
        }
        else
        {
            UInt index1 = tri.v1, index2 = tri.v2, index3 = tri.v3;
            meshes->back().AddTriangle((UInt16)index1, (UInt16)index2, (UInt16)index3);
        }
    }
    return meshCount;
}
