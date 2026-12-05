// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxGradientData.h"
#include "gfx/GFxStyles.h"
#include <new>
#include "GFxImageResource.h"
#include "GFxResourceLib.h"
#include "GFxImageCreator.h"

#include "GFxGradientImageResourceCreator.h"

GFxGradientImageResourceCreator g_gfxGradientImageResourceCreator; // the gradient images' creator

// FUNCTION: 0x009CE240
GFxGradientData::~GFxGradientData()
{
    if (pRecords)
        GFREE(pRecords);
}

// From src/ThirdParty_Scaleform/0x009CE290_FUN_009CE290.cpp
// FUNCTION: 0x009CE290
GFxResourceData GFxGradientData::CreateGradientResourceData()
{
    return GFxResourceData(reinterpret_cast<GFxResourceData::DataInterface *>(&g_gfxGradientImageResourceCreator),
                           this);
}

// FUNCTION: 0x009CEFE0
GFxGradientData::GFxGradientData(GFxFillType type, UInt16 recordCount, bool linearRgb)
{
    SetRefCountMode(1);
    Type = (UByte)type;
    pRecords = 0;
    RecordCount = 0;
    SetRecordCount(recordCount);
    FocalRatio = 0.0f;
    LinearRGB = linearRgb;
}

// From src/ThirdParty_Scaleform/0x009D0190_FUN_009D0190.cpp
// FUNCTION: 0x009D0190
GFxImageResource *GFxGradientData::CreateImageResource(GFxResourceWeakLib *libArg, GFxGradientParams *paramsArg,
                                                       GFxImageCreator *imageCreatorArg, GFxRenderConfig *rconfigArg,
                                                       GFxLog *logArg, bool threadedLoadingArg)
{
    GFxResourceKey gradientKeyVar = CreateGradientKey();
    GFxImageResource *resVar = 0;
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
                imageInfoVar =
                    *(GImageInfoBase *)imageCreatorArg->CreateImage(*(GUI::ImageCreateInfo *)&icreateInfoVar);
            resVar = new GFxImageResource(imageInfoVar, gradientKeyVar, GFxResource::Use_Gradient);
            if (resVar)
                bhVar.ResolveResource(resVar);
        }
        if (!resVar)
            bhVar.CancelResolve("Failed to create gradient");
    }
    else
    {
        resVar = (GFxImageResource *)bhVar.WaitForResolve();
    }
    return resVar;
}
