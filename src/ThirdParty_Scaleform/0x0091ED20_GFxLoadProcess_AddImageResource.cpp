// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxImageResource.h"
#include "gfx/GFxLoadProcess.h"

GFxImageCreator* GFxLoadStates::GetLoadTimeImageCreator(UInt loadConstants) const
{
    GFxImageCreator* pimageCreator = 0;
    if ((loadConstants & GFxLoader::LoadKeepBindData) == 0)
    {
        GFxImageCreator* pc = pBindStates->pImageCreator;
        if (pc && !pc->IsKeepingImageData())
            pimageCreator = pc;
    }
    return pimageCreator;
}

GFxResourceData GFxImageResourceCreator::CreateImageResourceData(GImage* pimage)
{
    static GFxImageResourceCreator creator;
    if (pimage)
        return GFxResourceData(&creator, pimage);
    return GFxResourceData();
}

// FUNCTION: 0x0091ED20
void GFxLoadProcess::AddImageResource(GFxResourceId rid, GImage *pimage)
{
    GFxImageCreator* pimageCreator = pLoadStates->GetLoadTimeImageCreator(LoadFlags);
    if (pimageCreator)
    {
        GPtr<GImageInfoBase> pimageInfo;
        GFxImageCreateInfo icreateInfo;
        icreateInfo.SetStates(0, pLoadStates->GetRenderConfig(),
            pLoadStates->GetLog(),
            (GFxJpegSupport*)pLoadStates->unk2C.GetPtr(),
            (GFxPngSupport*)pLoadStates->unk34.GetPtr());
        icreateInfo.ThreadedLoading = pLoadStates->IsThreadedLoading();
        if (pimage)
            icreateInfo.SetImage(pimage);

        if (pLoadStates->GetBindStates()->pImageCreator)
            pimageInfo = *(GImageInfoBase*)pLoadStates->GetBindStates()->pImageCreator->CreateImage(*(GUI::ImageCreateInfo*)&icreateInfo);

        GPtr<GFxImageResource> pimageRes = *new GFxImageResource(pimageInfo.GetPtr());
        AddResource(rid, pimageRes);
    }
    else
    {
        GFxResourceData resData = GFxImageResourceCreator::CreateImageResourceData(pimage);
        AddDataResource(rid, resData);
    }
}
