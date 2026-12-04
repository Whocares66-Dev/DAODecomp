// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxLoaderImpl.h"

// FUNCTION: 0x0091E0B0
bool GFxImageFileResourceCreator::CreateResource(DataHandle hdata, GFxResourceBindData *pbindData,
                                                 GFxLoadStates *pls) const
{
    GFxImageFileInfo *prfi = (GFxImageFileInfo *)hdata;
    GASSERT(prfi);

    GPtr<GFxImageFileInfo> pimageFileInfo = *new GFxImageFileInfo(*prfi);
    if ((pimageFileInfo->Format == GFxLoader::File_Unknown) && pimageFileInfo->pExporterInfo)
        pimageFileInfo->Format = pimageFileInfo->pExporterInfo->Format;

    GFxURLBuilder::LocationInfo loc(GFxURLBuilder::File_ImageImport, prfi->FileName, pls->GetRelativePath());
    pls->BuildURL(&pimageFileInfo->FileName, loc);

    GFxResourceKey imageKey =
        GFxImageResource::CreateImageFileKey(pimageFileInfo, pls->GetFileOpener(), pls->GetBindStates()->pImageCreator);

    GFxString errorMessage;
    GFxResourceLib::BindHandle bh;
    GPtr<GFxImageResource> pimageRes = 0;

    if (pls->GetLib()->BindResourceKey(&bh, imageKey) == GFxResourceLib::RS_NeedsResolve)
    {
        GFxImageCreateInfo icreateInfo;
        icreateInfo.SetType(GFxImageCreateInfo::Input_File);
        icreateInfo.Use = prfi->Use;
        icreateInfo.pFileInfo = pimageFileInfo;
        icreateInfo.SetStates(pls->GetFileOpener(), pls->GetRenderConfig());
        icreateInfo.pLog = pls->GetLog();
        icreateInfo.pJpegSupport = (GFxJpegSupport *)pls->pJpegSupport.GetPtr();
        icreateInfo.pPngSupport = (GFxPngSupport *)pls->pPngSupport.GetPtr();
        icreateInfo.ThreadedLoading = pls->IsThreadedLoading();
        icreateInfo.pExportName = prfi->ExportName.ToCStr();

        GFxImageCreator *pcreator = pls->GetBindStates()->pImageCreator;
        GPtr<GImageInfoBase> pimage;
        if (pcreator)
            pimage = *(GImageInfoBase *)pcreator->CreateImage(*(GUI::ImageCreateInfo *)&icreateInfo);

        if (pimage)
            pimageRes = *new GFxImageResource(pimage.GetPtr(), imageKey, icreateInfo.Use);

        if (pimageRes)
        {
            bh.ResolveResource(pimageRes.GetPtr());
        }
        else
        {
            errorMessage = "Failed to load image '";
            errorMessage += pimageFileInfo->FileName;
            errorMessage += "'";
            bh.CancelResolve(errorMessage.ToCStr());
        }
    }
    else
    {
        if (!(pimageRes = *(GFxImageResource *)bh.WaitForResolve()))
        {
            errorMessage = bh.GetResolveError();
        }
    }

    if (!pimageRes)
    {
        pls->GetLog()->LogError("Error: %s\n", errorMessage.ToCStr());
        return 0;
    }

    pbindData->pResource = pimageRes;
    return 1;
}

// FUNCTION: 0x0091E460
GFxResourceData GFxImageFileResourceCreator::CreateImageFileResourceData(GFxImageFileInfo *info)
{
    static GFxImageFileResourceCreator creator;
    return GFxResourceData(&creator, info);
}

// FUNCTION: 0x00AD9070 `GFxImageFileResourceCreator::CreateImageFileResourceData'::`2'::`dynamic atexit destructor for 'creator''
