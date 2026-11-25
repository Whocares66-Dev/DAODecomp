// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include <new>
#include "GFxImageResource.h"
#include "GFxResourceLib.h"
#include "GFxGradientData.h"
#include "GFxImageCreator.h"

// Creates or looks up a gradient image resource.
// FUNCTION: 0x009D0190
GFxImageResource* GFxGradientData::CreateImageResource(GFxResourceWeakLib* libArg, GFxGradientParams* paramsArg,
    GFxImageCreator* imageCreatorArg, GFxRenderConfig* rconfigArg, GFxLog* logArg, bool threadedLoadingArg)
{
    GFxResourceKey gradientKeyVar = CreateGradientKey();
    GFxImageResource* resVar = 0;
    GFxResourceLib::BindHandle bhVar;
    if (libArg->BindResourceKey(&bhVar, gradientKeyVar) == GFxResourceLib::RS_NeedsResolve)
    {
        GPtr<GImage> imageVar = *CreateGradientImage(paramsArg);
        if (imageVar)
        {
            GFxImageCreateInfo icreateInfoVar(imageVar, GFxResource::Use_Gradient, rconfigArg, logArg);
            icreateInfoVar.ThreadedLoading = threadedLoadingArg;
            GPtr<GImageInfoBase> imageInfoVar;
            if (imageCreatorArg)
                imageInfoVar = *(GImageInfoBase*)imageCreatorArg->CreateImage(*(GUI::ImageCreateInfo*)&icreateInfoVar);
            resVar = new GFxImageResource(imageInfoVar, gradientKeyVar, GFxResource::Use_Gradient);
            if (resVar)
                bhVar.ResolveResource(resVar);
        }
        if (!resVar)
            bhVar.CancelResolve("Failed to create gradient");
    }
    else
    {
        resVar = (GFxImageResource*) bhVar.WaitForResolve();
    }
    return resVar;
}
