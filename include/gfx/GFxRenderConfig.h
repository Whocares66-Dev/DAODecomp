#ifndef INC_GFXRENDERERINFO_H
#define INC_GFXRENDERERINFO_H

#include "GFxLoader.h"

#include "GRenderer.h"

class GRenderer;

class GFxRenderConfig : public GFxState
{
  protected:
    GPtr<GRenderer> pRenderer;
    Float MaxCurvePixelError;
    UInt32 RenderFlags;

    Float StrokerAAWidth;

    UInt32 RendererCapBits;
    UInt32 RendererVtxFmts;

  public:
    enum RenderFlagType
    {

        RF_StrokeNormal = 0x00,
        RF_StrokeCorrect = 0x01,
        RF_StrokeHairline = 0x02,
        RF_StrokeMask = 0x03,

        RF_Dynamic_Tessellation = 0x04,

        RF_EdgeAA = 0x10,

        RF_OptimizeTriangles = 0x20,

        RF_NoViewCull = 0x100
    };

    GFxRenderConfig();

    GFxRenderConfig(UInt rendererFlags, UInt rendererCapBits, UInt rendererVtxFmts);

    GFxRenderConfig(GRenderer *prenderer, UInt rendererFlags = 0);
    GFxRenderConfig(const GFxRenderConfig &src);

    GFxRenderConfig &operator=(const GFxRenderConfig &src);

    inline bool IsUsingEdgeAA() const
    {
        return (RenderFlags & RF_EdgeAA) && (RendererCapBits & GRenderer::Cap_FillGouraud);
    }
    inline bool IsEdgeAATextured() const
    {
        return (RendererCapBits & GRenderer::Cap_FillGouraudTex) != 0;
    }
    inline bool IsOptimizingTriangles() const
    {
        return (RenderFlags & RF_OptimizeTriangles) != 0;
    }
    inline bool HasCxformAddAlpha() const
    {
        return (RendererCapBits & GRenderer::Cap_CxformAdd) != 0;
    }
    inline bool HasVertexFormat(int vArg) const
    {
        return (RendererVtxFmts & (1 << vArg)) != 0;
    }
    inline bool DoDynamicTessellation() const
    {
        return (RenderFlags & RF_Dynamic_Tessellation) != 0;
    }

    inline RenderFlagType GetStrokeRenderFlags() const
    {
        return (RenderFlagType)(RenderFlags & RF_StrokeMask);
    }

    inline UInt32 GetRendererCapBits() const
    {
        return RendererCapBits;
    }

    void SetRenderer(GRenderer *prenderer);
    inline GRenderer *GetRenderer() const
    {
        return pRenderer.GetPtr();
    }

    void SetRenderFlags(UInt32 flagsArg)
    {
        RenderFlags = flagsArg;
    }
    inline UInt32 GetRenderFlags() const
    {
        return RenderFlags;
    }

    inline void SetMaxCurvePixelError(Float ixelErrorArg)
    {
        MaxCurvePixelError = GTL::gclamp<Float>(ixelErrorArg, 1e-6f, 1e6f);
    }
    inline Float GetMaxCurvePixelError() const
    {
        return MaxCurvePixelError;
    }

    inline Float GetStrokerAAWidth() const
    {
        return StrokerAAWidth;
    }
    inline void SetStrokerAAWidth(Float aawidthArg)
    {
        StrokerAAWidth = aawidthArg;
    }
};

inline void GFxSharedState::SetRenderConfig(GFxRenderConfig *riArg)
{
    SetState(GFxState::State_RenderConfig, riArg);
}
inline GPtr<GFxRenderConfig> GFxSharedState::GetRenderConfig() const
{
    return GPtr<GFxRenderConfig>(static_cast<GFxRenderConfig *>(GetStateAddRef(GFxState::State_RenderConfig)),
                                 GPtr<GFxRenderConfig>::Adopt);
}

inline void GFxSharedState::SetRenderConfig(GRenderer *rendererArg, Float maxErrorArg, UInt rendererFlagsArg)
{
    GPtr<GFxRenderConfig> config(new GFxRenderConfig(rendererArg, rendererFlagsArg), GPtr<GFxRenderConfig>::Adopt);
    if (config)
        config->SetMaxCurvePixelError(maxErrorArg);
    SetState(GFxState::State_RenderConfig, config.GetPtr());
}

inline GPtr<GRenderer> GFxSharedState::GetRenderer() const
{
    GPtr<GFxRenderConfig> pVar = GetRenderConfig();
    return pVar ? pVar->GetRenderer() : 0;
}

class GFxRenderStats : public GFxState
{
  protected:
    UInt32 TessTriangles;

  public:
    GFxRenderStats() : GFxState(State_RenderStats)
    {
        TessTriangles = 0;
    }

    GFxRenderStats(const GFxRenderStats &srcArg) : GFxState(State_RenderStats)
    {
        TessTriangles = srcArg.TessTriangles;
    }
    GFxRenderStats &operator=(const GFxRenderStats &srcArg)
    {
        TessTriangles = srcArg.TessTriangles;
        return *this;
    }

    inline UInt GetTessStatistics()
    {
        UInt triCountVar = TessTriangles;
        TessTriangles = 0;
        return triCountVar;
    }

    void AddTessTriangles(UInt countArg)
    {
        TessTriangles += countArg;
    }
};

inline void GFxSharedState::SetRenderStats(GFxRenderStats *rsArg)
{
    SetState(GFxState::State_RenderStats, rsArg);
}
inline GPtr<GFxRenderStats> GFxSharedState::GetRenderStats() const
{
    return GetTypedState<GFxRenderStats>(GFxState::State_RenderStats);
}

#endif
