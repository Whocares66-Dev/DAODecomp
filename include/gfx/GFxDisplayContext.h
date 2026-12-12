#ifndef INC_GFXDISPLAYCONTEXT_H
#define INC_GFXDISPLAYCONTEXT_H

#include "GRefCount.h"
#include "GFxResource.h"
#include "GFxResourceHandle.h"

#include "GFxRenderConfig.h"

#include "GFxLoader.h"

class GFxDisplayContext;

class GFxCharacter;

class GFxDisplayContext
{
  public:
    typedef GRenderer::Matrix Matrix;

    GPtr<GFxRenderConfig> pRenderConfig;
    GFxRenderConfig *GetRenderConfig() const
    {
        return pRenderConfig;
    }
    GRenderer *GetRenderer() const
    {
        return pRenderConfig->GetRenderer();
    }
    UInt32 GetRenderFlags() const
    {
        return pRenderConfig->GetRenderFlags();
    }

    GFxRenderStats *pRenderStats;

    GPtr<GFxGradientParams> pGradientParams;
    GPtr<GFxImageCreator> pImageCreator;
    GPtr<GFxFontCacheManager> pFontCacheManager;
    GPtr<GFxLog> pLog;

    GPtr<GFxResourceWeakLib> pWeakLib;

    GFxResourceBinding *pResourceBinding;

    Float PixelScale;

    Matrix ViewportMatrix;

    enum ContextConstants
    {
        Mask_MaxStackSize = 64,
    };

    UInt MaskRenderCount;

    UInt MaskStackIndexMax;
    UInt MaskStackIndex;
    GFxCharacter *MaskStack[Mask_MaxStackSize];

    GFxDisplayContext(const GFxSharedState *pstate, GFxResourceWeakLib *plib, GFxResourceBinding *pbinding,
                      Float pixelScale, const Matrix &viewportMatrix);
    ~GFxDisplayContext();

    void PushAndDrawMask(GFxCharacter *pmask); // 0x009D69C0
    void PopMask();

    Float GetPixelScale() const
    {
        return PixelScale;
    }

    void AddTessTriangles(UInt countArg)
    {
        if (pRenderStats)
            pRenderStats->AddTessTriangles(countArg);
    }

  private:
    void Init(const GFxSharedState *pstate, GFxResourceWeakLib *plib, GFxResourceBinding *pbinding, Float pixelScale,
              const Matrix &viewportMatrix); // 0x009D68A0
};

#endif
