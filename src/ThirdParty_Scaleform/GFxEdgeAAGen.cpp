// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxEdgeAAGen.h"
#include "gfx/GFxEdgeAAGenerator_VertexCollector.h"
#include "gfx/GFxVertex.h"
#include "gfx/GFxStyles.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GTessellator.h"
#include <math.h>

// FUNCTION: 0x009EB020
void GFxEdgeAAGenerator::ProcessAndSortEdges(GCoordType width, GEdgeAA::AA_Method aaMethod)
{
    EdgeAA.ProcessEdges(width, aaMethod);
    if (UsingTextures)
        EdgeAA.SortTrianglesByStyle();
}

// Computes the clamped projection of a point onto a segment.
// FUNCTION: 0x009EB050
float FUN_009EB050(short *p, short *a, short *b)
{
    float result = 0.5f;
    float dx = Float(b[0]) - a[0];
    float dy = Float(b[1]) - a[1];
    float lengthSquared = dx * dx + dy * dy;
    if (fabs(lengthSquared) > 0.0001)
    {
        float py = Float(p[1]) - a[1];
        float px = Float(p[0]) - a[0];
        float dot = py * dy + px * dx;
        float t = dot / lengthSquared;
        result = GTL::gclamp(t, 0.0f, 1.0f);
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

    UsingTextures = false;

    UInt i;
    for (i = 0; i < tess.GetNumVertices(); i++)
        EdgeAA.AddVertex(tess.GetVertex(i));

    int fillSize = pFills ? (int)FillsNum : 0;

    for (i = 0; i < tess.GetNumMonotones(); i++)
    {
        const GTessellator::MonotoneType &m = tess.GetMonotone(i);
        int style = (int)m.style - 1;
        if ((style < fillSize) && (pFills[style].GetType() != GFxFill_Solid))
        {
            style |= StyleTextureBit;
            UsingTextures = true;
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

// Round to single precision before truncating to an integer channel.
static inline UInt InterpolateChannel(Float from, Float to, Float t)
{
    return UInt(Float(from + t * (to - from)));
}

static const UInt kEdgeStyleMask = 0x80000000u | GFxEdgeAAGenerator::StyleTextureBit;

static GINLINE void blend(GRenderer::VertexXY16iC32 *p, GRenderer::VertexXY16iC32 *a, GRenderer::VertexXY16iC32 *b)
{
    Float t = FUN_009EB050(&p->x, &a->x, &b->x);
    UInt32 x = a->Color, y = b->Color;
    Float blue = x & 255;
    Float green = (x >> 8) & 255;
    Float red = (x >> 16) & 255;
    UInt32 r = InterpolateChannel(red, (y >> 16) & 255, t);
    UInt32 g = InterpolateChannel(green, (y >> 8) & 255, t);
    UInt32 bl = InterpolateChannel(blue, y & 255, t);
    p->Color |= ((r << 8 | g) << 8 | bl);
}

// Interpolates vertex colors for clipped vertices.
static GINLINE void interpolate(GRenderer::VertexXY16iCF32 *out, GRenderer::VertexXY16iCF32 *a,
                                GRenderer::VertexXY16iCF32 *b, UInt32 &bc)
{
    UInt32 ac = a->Color;
    bc = b->Color;
    if (ac == bc)
    {
        out->Color = ac;
        return;
    }
    Float t = FUN_009EB050(&out->x, &a->x, &b->x);
    const UByte *aChannels = (const UByte *)&a->Color;
    const UByte *bChannels = (const UByte *)&b->Color;
    Float blue = UByte(ac);
    Float green = aChannels[1];
    Float red = aChannels[2];
    Float alpha = aChannels[3];
    UInt32 outAlpha = InterpolateChannel(alpha, bChannels[3], t);
    UInt32 outRed = InterpolateChannel(red, bChannels[2], t);
    UInt32 outGreen = InterpolateChannel(green, bChannels[1], t);
    UInt32 outBlue = InterpolateChannel(blue, UByte(bc), t);
    out->Color = (((outAlpha << 8) | outRed) << 8 | outGreen) << 8 | outBlue;
}

// FUNCTION: 0x009EB390
void UpdateTriangleColors(GRenderer::VertexXY16iC32 &v1, GRenderer::VertexXY16iC32 &v2, GRenderer::VertexXY16iC32 &v3,
                          int id1, int id2, int id3)
{
    if (id1 & kEdgeStyleMask)
    {
        if (id2 & kEdgeStyleMask)
        {
            if (!(id3 & kEdgeStyleMask))
            {
                v1.Color |= v3.Color & GFC_RGB32_RGB_MASK;
                v2.Color |= v3.Color & GFC_RGB32_RGB_MASK;
            }
        }
        else if (id3 & kEdgeStyleMask)
        {
            v1.Color |= v2.Color & GFC_RGB32_RGB_MASK;
            v3.Color |= v2.Color & GFC_RGB32_RGB_MASK;
        }
        else
            blend(&v1, &v2, &v3);
    }
    else if (id2 & kEdgeStyleMask)
    {
        if (id3 & kEdgeStyleMask)
        {
            v2.Color |= v1.Color & GFC_RGB32_RGB_MASK;
            v3.Color |= v1.Color & GFC_RGB32_RGB_MASK;
        }
        else
            blend(&v2, &v1, &v3);
    }
    else if (id3 & kEdgeStyleMask)
        blend(&v3, &v1, &v2);
}

// FUNCTION: 0x009EB820
void UpdateTriangleColors(GRenderer::VertexXY16iCF32 &v1, GRenderer::VertexXY16iCF32 &v2,
                          GRenderer::VertexXY16iCF32 &v3, int id1, int id2, int id3)
{
    UInt32 cachedColor;
    if (id1 & kEdgeStyleMask)
    {
        if (id2 & kEdgeStyleMask)
        {
            if (!(id3 & kEdgeStyleMask))
            {
                v1.Color = v3.Color;
                v2.Color = v3.Color;
            }
        }
        else if (id3 & kEdgeStyleMask)
        {
            v1.Color = v2.Color;
            v3.Color = v2.Color;
        }
        else
            interpolate(&v1, &v2, &v3, cachedColor);
    }
    else if (id2 & kEdgeStyleMask)
    {
        if (id3 & kEdgeStyleMask)
        {
            v2.Color = v1.Color;
            v3.Color = v1.Color;
        }
        else
            interpolate(&v2, &v1, &v3, cachedColor);
    }
    else if (id3 & kEdgeStyleMask)
    {
        UInt32 color;
        interpolate(&v3, &v1, &v2, color);
    }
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
        GRenderer::VertexXY16iC32 *prawVertices = static_cast<GRenderer::VertexXY16iC32 *>(pvertices->GetVertexPtr(0));
        for (i = 0; i < EdgeAA.GetNumTriangles(); i++)
        {
            const GEdgeAA::TriangleType &t = EdgeAA.GetTriangle(i);
            UpdateTriangleColors(prawVertices[t.v1], prawVertices[t.v2], prawVertices[t.v3], EdgeAA.GetVertex(t.v1).id,
                                 EdgeAA.GetVertex(t.v2).id, EdgeAA.GetVertex(t.v3).id);
        }
    }
    break;

    case GRenderer::Vertex_XY16iCF32: {
        GRenderer::VertexXY16iCF32 *prawVertices =
            static_cast<GRenderer::VertexXY16iCF32 *>(pvertices->GetVertexPtr(0));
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
            else if (pFills[id].IsSolidFill())
                cv.SetColor(GetProcessedColor(id));
            cv.SetFactor(DefFactorRGB | GFC_RGB32_ALPHA_MASK);
        }
    }

    AddTrianglesAndUpdateColors(pvertices, pmesh);
    return true;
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
            else if (pFills[id].IsSolidFill())
                cv.SetColor(GetProcessedColor(id));
            cv.SetFactor(DefFactorRGB | GFC_RGB32_ALPHA_MASK);
        }
    }

    AddTrianglesAndUpdateColors(pvertices, pmesh);
    return true;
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
                dst.SetColor(GetProcessedColor(fill));
                hasColor = true;
            }
            dst.SetFactor(GFC_RGB32_ALPHA_MASK);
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
            UInt32 factor1 = collector[index1].GetFactor() & GFC_RGB32_ALPHA_MASK;
            UInt32 factor2 = collector[index2].GetFactor() & GFC_RGB32_ALPHA_MASK;
            UInt32 factor3 = collector[index3].GetFactor() & GFC_RGB32_ALPHA_MASK;
            if (texture3)
            {
                factor3 |= GFC_RGB32_RGB_MASK;
                if (corner2.id == corner3.id || corner2.id == -1)
                {
                    factor2 |= GFC_RGB32_RGB_MASK;
                    if (corner1.id == corner2.id || corner1.id == -1)
                        factor1 |= GFC_RGB32_RGB_MASK;
                }
                else if (corner1.id == corner3.id || corner1.id == -1)
                    factor1 |= GFC_RGB32_RGB_MASK;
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
