// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxResourceHandle.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GJPEGUtil.h"
#include "gfx/GFxTaskManager.h"

GFxFontResourceCreator g_gfxFontResourceCreator; // the font resources' creator

// FUNCTION: 0x0091DCC0
GFxImageCreator *GFxLoadStates::GetLoadTimeImageCreator(UInt loadConstants) const
{
    GFxImageCreator *pimageCreator = 0;
    if ((loadConstants & GFxLoader::LoadKeepBindData) == 0)
    {
        GFxImageCreator *pc = pBindStates->pImageCreator;
        if (pc && !pc->IsKeepingImageData())
            pimageCreator = pc;
    }
    return pimageCreator;
}

// Without a file opener nothing can be opened; a quiet open neither logs nor
// passes the log on.
// FUNCTION: 0x0091DD20
GFile *GFxLoadStates::OpenFile(const char *pfilename, UInt loadConstants)
{
    GFxFileOpener *popener = pBindStates->pFileOpener;
    if (!popener)
    {
        if (pLog && !(loadConstants & GFxLoader::LoadQuietOpen))
            pLog->LogError("Error: GFxLoader failed to open '%s', GFxFileOpener not installed\n", pfilename);
        return 0;
    }
    return popener->OpenFileEx(pfilename, (loadConstants & GFxLoader::LoadQuietOpen) ? GPtr<GFxLog>() : pLog);
}

// FUNCTION: 0x0091DDC0
void GFxLoadStates::BuildURL(GFxString *pdest, const GFxURLBuilder::LocationInfo &loc) const
{
    GFxURLBuilder *pbuilder = pBindStates->pURLBulider;
    if (!pbuilder)
        GFxURLBuilder::DefaultBuildURL(pdest, loc);
    else
        pbuilder->BuildURL(pdest, loc);
}

// FUNCTION: 0x0091DDF0
bool GFxLoadStates::SubmitBackgroundTask(GFxLoaderTask *ptask)
{
    if (!pTaskManager)
        return false;
    return pTaskManager->AddTask(ptask) ? true : false;
}

GFxResourceData GFxImageResourceCreator::CreateImageResourceData(GImage *pimage)
{
    static GFxImageResourceCreator creator;
    if (pimage)
        return GFxResourceData(&creator, pimage);
    return GFxResourceData();
}

// FUNCTION: 0x009101C0 GFxLoadProcess::ReadU32
extern UInt32 (GFxLoadProcess::*const ReadSwfUInt32)() = &GFxLoadProcess::ReadU32;

// FUNCTION: 0x0091DE30
bool GFxLoadProcess::BeginSWFLoading(GFile *pfile)
{
    if (!ProcessInfo.Initialize(pfile, GetLog(), pLoadStates->GetZlibSupport(), pLoadStates->pParseControl, true))
        return false;
    pLoadData->BeginSWFLoading(ProcessInfo.Header);
    return true;
}

// FUNCTION: 0x0091DA40
void GFxLoadProcess::ReadRgbaTag(GColor *color, GFxTagType tagType)
{
    if (tagType <= GFxTag_DefineShape2)
        GetStream()->ReadRgb(color);
    else
        GetStream()->ReadRgba(color);
}

// FUNCTION: 0x0091E7B0
GFxFrameBindData *GFxLoadProcess::CreateFrameBindData()
{
    GFxFrameBindData *frame = AllocMovieDefClass<GFxFrameBindData>();
    if (frame)
    {
        frame->ImportCount = ImportDataCount;
        frame->pImportData = pImportData;
        frame->FontCount = FontDataCount;
        frame->pFontData = pFontData;
        frame->ResourceCount = ResourceDataCount;
        frame->pResourceData = pResourceData;
        ImportDataCount = 0;
        ResourceDataCount = 0;
        FontDataCount = 0;
        pImportData = 0;
        pResourceData = 0;
        pFontData = 0;
    }
    return frame;
}

// FUNCTION: 0x0091E860
GFxTimelineDef::Frame GFxLoadProcess::TagArrayToFrame(GTL::garray<GASExecuteTag *> &tags)
{
    GFxTimelineDef::Frame frame;
    const UInt count = tags.size();
    if (count)
    {
        size_t bytes = count * sizeof(GASExecuteTag *);
        frame.pTagPtrList = static_cast<GASExecuteTag **>(AllocTagMemory(bytes));
        if (frame.pTagPtrList)
        {
            memcpy(frame.pTagPtrList, &tags[0], bytes);
            frame.TagCount = tags.size();
        }
        tags.clear();
    }
    return frame;
}

// FUNCTION: 0x0091E8E0
void GFxLoadProcess::CommitFrameTags()
{
    if (LoadState == LS_LoadingSprite)
    {
        pTimelineDef->SetLoadingPlaylistFrame(TagArrayToFrame(FrameTags[LS_LoadingSprite]));
    }
    else
    {
        pLoadData->SetLoadingPlaylistFrame(TagArrayToFrame(FrameTags[LoadState]));
        pLoadData->SetLoadingInitActionFrame(TagArrayToFrame(InitActionTags));
    }
}

// FUNCTION: 0x0091E970
void GFxLoadProcess::CleanupFrameTags()
{
    UInt i;
    for (i = 0; i < FrameTags[LS_LoadingSprite].size(); ++i)
        FrameTags[LS_LoadingSprite][i]->~GASExecuteTag();
    for (i = 0; i < FrameTags[LS_LoadingRoot].size(); ++i)
        FrameTags[LS_LoadingRoot][i]->~GASExecuteTag();
    for (i = 0; i < InitActionTags.size(); ++i)
        InitActionTags[i]->~GASExecuteTag();

    FrameTags[LS_LoadingSprite].resize(0);
    FrameTags[LS_LoadingRoot].resize(0);
    InitActionTags.resize(0);
}

// From src/ThirdParty_Scaleform/0x0091EAD0_GFxLoadProcess_AddDataResource.cpp
// FUNCTION: 0x0091EAD0
GFxResourceHandle GFxLoadProcess::AddDataResource(GFxResourceId rid, const GFxResourceData &resData)
{
    GFxResourceHandle rh = pLoadData->AddNewResourceHandle(rid);
    LoadTaskData *ploadData = pLoadData;
    GFxResourceDataNode *pnode = ploadData->AllocMovieDefClass<GFxResourceDataNode>();
    if (pnode)
    {
        pnode->Data = resData;
        pnode->BindIndex = rh.GetBindIndex();
        if (!pResourceData)
            pResourceData = pnode;
        if (ploadData->BindData.pResourceNodes)
            ploadData->BindData.pResourceNodesLast->pNext = pnode;
        else
            ploadData->BindData.pResourceNodes = pnode;
        ploadData->BindData.pResourceNodesLast = pnode;
        ResourceDataCount++;
    }
    return rh;
}

// FUNCTION: 0x0091EBA0
GFxResourceHandle GFxLoadProcess::AddFontDataResource(GFxResourceId id, GFxFont *font)
{
    GFxResourceData resource(&g_gfxFontResourceCreator, font);
    GFxResourceHandle handle = AddDataResource(id, resource);

    GFxFontDataUseNode *node = pLoadData->AllocMovieDefClass<GFxFontDataUseNode>();
    if (node)
    {
        GFxMovieDataDef::DefBindingData &binding = pLoadData->BindData;
        node->Id = id;
        node->pFontData = font;
        node->BindIndex = handle.GetBindIndex();
        if (!pFontData)
            pFontData = node;
        if (binding.pFonts)
            binding.pFontsLast->pNext = node;
        else
            binding.pFonts = node;
        binding.pFontsLast = node;
        ++FontDataCount;
    }
    return handle;
}

// FUNCTION: 0x0091ECC0
void GFxLoadProcess::AddImportData(GFxImportData *data)
{
    data->ImportIndex = ImportIndex++;
    if (!pImportData)
        pImportData = data;
    GFxMovieDataDef::DefBindingData &binding = pLoadData->BindData;
    if (!binding.pImports)
        binding.pImports = data;
    else
        binding.pImportsLast->pNext = data;
    binding.pImportsLast = data;
    ++ImportDataCount;
}

// FUNCTION: 0x0091ED20
void GFxLoadProcess::AddImageResource(GFxResourceId rid, GImage *pimage)
{
    GFxImageCreator *pimageCreator = pLoadStates->GetLoadTimeImageCreator(LoadFlags);
    if (pimageCreator)
    {
        GPtr<GImageInfoBase> pimageInfo;
        GFxImageCreateInfo icreateInfo;
        icreateInfo.SetStates(0, pLoadStates->GetRenderConfig(), pLoadStates->GetLog(),
                              (GFxJpegSupport *)pLoadStates->pJpegSupport.GetPtr(),
                              (GFxPngSupport *)pLoadStates->pPngSupport.GetPtr());
        icreateInfo.ThreadedLoading = pLoadStates->IsThreadedLoading();
        if (pimage)
            icreateInfo.SetImage(pimage);

        if (pLoadStates->GetBindStates()->pImageCreator)
            pimageInfo = *(GImageInfoBase *)pLoadStates->GetBindStates()->pImageCreator->CreateImage(
                *(GUI::ImageCreateInfo *)&icreateInfo);

        GPtr<GFxImageResource> pimageRes = *new GFxImageResource(pimageInfo.GetPtr());
        AddResource(rid, pimageRes);
    }
    else
    {
        GFxResourceData resData = GFxImageResourceCreator::CreateImageResourceData(pimage);
        AddDataResource(rid, resData);
    }
}

// FUNCTION: 0x0091EE90
GFxLoadProcess::GFxLoadProcess(GFxMovieDataDef *movie, GFxLoadStates *states, UInt loadFlags)
    : GFxLoaderTask(states, Id_MovieDataLoad)
{
    ParseFlags = states->pParseControl ? states->pParseControl->GetParseFlags() : 0;
    pLoadData = movie->pData;
    LoadFlags = loadFlags;
    pDataDef_Unsafe = movie;
    pTimelineDef = 0;
    pJpegIn = 0;
    LoadState = LS_LoadingRoot;
    FrameTags[LS_LoadingRoot].set_size_policy(GTL::garray<GASExecuteTag *>::Buffer_NoClear);
    FrameTags[LS_LoadingSprite].set_size_policy(GTL::garray<GASExecuteTag *>::Buffer_NoClear);
    InitActionTags.set_size_policy(GTL::garray<GASExecuteTag *>::Buffer_NoClear);
    ImportIndex = 0;
    ImportDataCount = 0;
    ResourceDataCount = 0;
    FontDataCount = 0;
    pImportDataLast = 0;
    pImportData = 0;
    pResourceDataLast = 0;
    pResourceData = 0;
    pFontDataLast = 0;
    pFontData = 0;
    pAltStream = 0;
}

// FUNCTION: 0x0091EFF0 [thunk]:GFxLoadProcess::`vector deleting destructor'
// FUNCTION: 0x0091F000 GFxLoadProcess::Execute
// FUNCTION: 0x0091F010 GFxLoadProcess::OnAbandon

// FUNCTION: 0x0091F050
GFxLoadProcess::~GFxLoadProcess()
{
    delete pJpegIn;
}

// FUNCTION: 0x009CE190 GFxLoadProcess::ReadU16
extern UInt16 (GFxLoadProcess::*const ReadSwfUInt16)() = &GFxLoadProcess::ReadU16;

// FUNCTION: 0x009362F0 std::garray_base<GASExecuteTag *,std::garray<GASExecuteTag *> >::clear
