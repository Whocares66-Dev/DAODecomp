#ifndef INC_GFXEDGEAAGEN_H
#define INC_GFXEDGEAAGEN_H

#include "GFxMesh.h"
#include "GEdgeAA.h"

#ifndef GFC_NO_FXPLAYER_EDGEAA

class GFxEdgeAAGenerator;
class GTessellator;

class GFxEdgeAAGenerator
{
    GEdgeAA EdgeAA;
    const GFxFillStyle *pFills;
    UPInt FillsNum;
    bool UsingTextures;
    UInt32 DefFactorRGB;

    // The fill's colour with red and blue swapped (GenerateSolidMesh 0x009EC010, 0x009EC160).
    UInt32 GetProcessedColor(int fillIndex) const
    {
        GColor c = pFills[fillIndex].GetColor();
        GColor nc = c;
        nc.SetBlue(c.GetRed());
        nc.SetRed(c.GetBlue());
        return nc.Raw;
    }

    void AddTrianglesAndUpdateColors(GFxVertexArray *pvertices, GFxMesh *pmesh);
    void UpdateEdgeAATriangleColors(GFxVertexArray *pvertices);

    GFxEdgeAAGenerator(const GFxEdgeAAGenerator &)
    {
        pFills = 0;
        FillsNum = 0;
    }

    const GFxEdgeAAGenerator &operator=(const GFxEdgeAAGenerator &)
    {
        return *this;
    }

  public:
    enum
    {
        StyleTextureBit = 0x40000000
    };

    GFxEdgeAAGenerator(GTessellator &tess, const GFxFillStyle *pfills = 0, UPInt fillsNum = 0);
    ~GFxEdgeAAGenerator();

    void SetDefaultFactorRGB(UInt32 factor)
    {
        DefFactorRGB = factor;
    }

    void ProcessAndSortEdges(GCoordType width, GEdgeAA::AA_Method aaMethod);

    bool IsUsingTextures() const
    {
        return UsingTextures;
    }

    UInt GetVertexCount() const;

    bool GenerateSolidMesh(GFxVertexArray *pvertices, GFxMesh *pmesh, Float scaleMultiplier);
    bool GenerateSolidMesh(GFxVertexArray *pvertices, GFxMesh *pmesh, const GRenderer::Matrix &mat);

    UInt GenerateTexturedMeshes(GFxVertexArray *pvertices, GTL::garray<GFxMesh> *pmeshes, Float scaleMultiplier);
};

#endif
#endif
