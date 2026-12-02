// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxEdgeAAGen.h"
#include "gfx/GFxVertex.h"
#include "gfx/GFxStyles.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GTessellator.h"
#include <math.h>

// Corner colour propagation for one triangle (0x009EB390, 0x009EB820).
void UpdateTriangleColors(GRenderer::VertexXY16iC32 &v1, GRenderer::VertexXY16iC32 &v2, GRenderer::VertexXY16iC32 &v3,
                          int id1, int id2, int id3);
void UpdateTriangleColors(GRenderer::VertexXY16iCF32 &v1, GRenderer::VertexXY16iCF32 &v2,
                          GRenderer::VertexXY16iCF32 &v3, int id1, int id2, int id3);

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
