// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMesh.h"
#include "gfx/GFxEdgeAAGen.h"
#include "gfx/GTessellator.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxRenderConfig.h"

// FUNCTION: 0x009D3B10
void GFxMeshSet::AddTessellatedShape(const GCompoundShape &shape,
                                     const GFxFillStyle* pfills,
                                     UPInt fillsNum,
                                     GFxDisplayContext* context,
                                     const GFxRenderConfig& rconfig)
{
    UInt            i, j;
    GTessellator    tess;
    MeshSubShape    subShape;

    subShape.Texture9GridIdx = ~0U;

    tess.SetFillRule(shape.IsNonZeroFill() ? GTessellator::FillNonZero : GTessellator::FillEvenOdd);

    tess.SetDirOptimization(true);
    tess.SetCoherenceOptimization(OptimizeTriangles);
    tess.SetMonotoneOptimization(OptimizeTriangles);
    tess.SetPilotTriangulation(OptimizeTriangles);

    tess.Monotonize(shape, 1);

    if (tess.GetNumVertices() > 0xFFFE)
    {
        return;
    }

    tess.SortMonotonesByStyle();

#ifndef GFC_NO_FXPLAYER_EDGEAA
    bool useEdgeAA = 0;
    bool hasVF_CF32 = rconfig.HasVertexFormat(GRenderer::Vertex_XY16iCF32);

    if (rconfig.IsUsingEdgeAA() && !EdgeAADisabled)
    {
        useEdgeAA = 1;
        if (AllowCxformAddAlpha && rconfig.HasCxformAddAlpha() && !hasVF_CF32)
            useEdgeAA = 0;
        else if (!rconfig.IsEdgeAATextured())
            for (i = 0; i < fillsNum; i++)
                if (pfills[i].GetType() != GFxFill_Solid)
                {
                    useEdgeAA = 0;
                    break;
                }
    }

    if (useEdgeAA)
    {
        useEdgeAA = 0;

        GFxEdgeAAGenerator aaGen(tess, pfills, fillsNum);
        GFxVertexArray     newVertices;
        UInt               meshCount = 0;

        aaGen.ProcessAndSortEdges(ScreenPixelSize * -0.5f, GEdgeAA::AA_AllEdges);

        if ((Vertices.GetSize() + aaGen.GetVertexCount()) <= 0xFFFE)
        {
            if (Vertices.GetFormat() != GRenderer::Vertex_None)
            {
                newVertices.SetFormat(Vertices.GetFormat());
            }
            else
            {
                GRenderer::VertexFormat vf = GRenderer::Vertex_XY16iC32;

                if (hasVF_CF32)
                {
                    if (AllowCxformAddAlpha)
                        vf = GRenderer::Vertex_XY16iCF32;
                    else
                    {
                        for (UPInt i = 0; i < fillsNum; i++)
                            if (pfills[i].GetType() != 0)
                            {
                                vf = GRenderer::Vertex_XY16iCF32;
                                break;
                            }
                    }

                    if (vf == GRenderer::Vertex_XY16iCF32)
                        AllowCxformAddAlpha = 1;
                }
                newVertices.SetFormat(vf);
            }

            if (!aaGen.IsUsingTextures() || (newVertices.GetFormat() == GRenderer::Vertex_XY16iC32))
            {
                Meshes.resize(Meshes.size() + 1);
                meshCount++;
                aaGen.GenerateSolidMesh(&newVertices, &Meshes.back(), ScaleMultiplier);
            }
            else
            {
                meshCount = aaGen.GenerateTexturedMeshes(&newVertices, &Meshes, ScaleMultiplier);
            }

            if (context)
            {
                UInt count = 0;
                for (count = 0; count < meshCount; count++)
                    context->AddTessTriangles(Meshes[Meshes.size() - 1 - count].GetTriangleCount());
            }

            if (Vertices.GetSize() + newVertices.GetSize() > 0xFFFE)
            {
                Meshes.resize(Meshes.size() - meshCount);
            }
            else
            {
                subShape.VertexStartIndex   = Vertices.GetSize();
                subShape.VertexCount        = newVertices.GetSize();
                subShape.MeshCount          = meshCount;

                if (Vertices.GetFormat() == GRenderer::Vertex_None)
                    Vertices.SetFormat(newVertices.GetFormat());
                Vertices.AppendVertices(newVertices);
                useEdgeAA = 1;
            }
        }
        else
        {
            EdgeAAFailed = 1;
        }
    }

    if (useEdgeAA)
        EdgeAA = 1;
#endif

    if (!IsUsingEdgeAA())
    {
        subShape.VertexStartIndex   = Vertices.GetSize();
        subShape.VertexCount        = tess.GetNumVertices();

        if (Vertices.GetFormat() == GRenderer::Vertex_None)
            Vertices.SetFormat(GRenderer::Vertex_XY16i);

        Vertices.Resize(subShape.VertexStartIndex + subShape.VertexCount);

        if (Vertices.GetSize() == subShape.VertexStartIndex + subShape.VertexCount)
        {
            for (i = 0, j = subShape.VertexStartIndex; i < subShape.VertexCount; i++, j++)
            {
                const GPointType& pt = tess.GetVertex(i);
                Vertices.GetVertexRef(j).InitVertex(pt.x * ScaleMultiplier, pt.y * ScaleMultiplier);
            }
        }
        else
        {
            return;
        }

        for (i = 0; i < tess.GetNumMonotones(); i++)
        {
            const GTessellator::MonotoneType& m = tess.GetMonotone(i);
            int style = (int)m.style - 1;

            tess.TriangulateMonotone(i);

            if ((i == 0) || ((int)Meshes.back().GetStyle() != style))
            {
                Meshes.resize(Meshes.size() + 1);
                subShape.MeshCount++;
            }

            Meshes.back().AddTriangles(style, tess);

            if (context)
                context->AddTessTriangles(tess.GetNumTriangles());
        }
    }

    GTL::garray<bool> pathsMatched;
    pathsMatched.resize(shape.GetNumPaths());
    for (i = 0; i < shape.GetNumPaths(); i++)
        pathsMatched[i] = 0;

    for (i = 0; i < shape.GetNumPaths(); i++)
    {
        if (pathsMatched[i])
            continue;
        const GCompoundShape::SPath& p = shape.GetPath(i);

        if (p.GetLineStyle() >= 0 && p.GetNumVertices() > 1)
        {
            Strokes.resize(Strokes.size() + 1);
            subShape.StrokeCount++;
            Strokes.back().SetEdgeAADisabled(EdgeAADisabled);
            Strokes.back().AddShapePathVertices(shape, i, ScaleMultiplier);

            for (j = i + 1; j < shape.GetNumPaths(); j++)
            {
                const GCompoundShape::SPath& p2 = shape.GetPath(j);
                if (p2.GetLineStyle() == p.GetLineStyle())
                {
                    pathsMatched[j] = 1;

                    if (p2.GetLineStyle() >= 0 && p2.GetNumVertices() > 1)
                    {
                        Strokes.back().AddShapePathVertices(shape, j, ScaleMultiplier);
                    }
                }
            }
        }
    }

    Shapes.push_back(subShape);
}
