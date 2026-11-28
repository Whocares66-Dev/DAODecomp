// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRenderer.h"
#include "gfx/GImage.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxScale9Grid.h"

// FUNCTION: 0x009CEB60
GFxFillStyle::~GFxFillStyle()
{
    if (IsGradientFill() && pGradientData)
        pGradientData->Release();
}

// FUNCTION: 0x009CED80
GFxFillStyle::GFxFillStyle()
{
    Type = GFxFill_Solid;
    FillFlags = FF_HasAlpha;
    RawColor = 0;
}

// FUNCTION: 0x009D06B0 GFxFillStyle::Apply
void GFxFillStyle::Apply(const GFxDisplayContext &dcArg, Float scaleMultiplierArg,
                         const GRenderer::Matrix *s9gImgAdjustArg) const
{
    GRenderer *rendererVar = dcArg.GetRenderer();

    if (Type == GFxFill_Solid)
    {

        rendererVar->FillStyleColor(GColor(RawColor));
    }
    else
    {
        GRenderer::FillTexture ftVar;
        ftVar.pTexture = 0;

        GetFillTexture(&ftVar, dcArg, scaleMultiplierArg, s9gImgAdjustArg);
        if (ftVar.pTexture)
            rendererVar->FillStyleBitmap(&ftVar);
    }
}
