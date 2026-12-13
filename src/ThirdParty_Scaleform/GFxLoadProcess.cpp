// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxResourceHandle.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GJPEGUtil.h"
#include "gfx/GFxTaskManager.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxRenderConfig.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxFontLib.h"
#include "gfx/GImageInfo.h"
#include "GFxZlibSupport.h"
#include "GFxJpegSupport.h"
#include "GFxPNGSupport.h"
#include "GFxLoader.h"

// FUNCTION: 0x00AD4530 `dynamic initializer for 'g_gfxFontResourceCreator''
GFxFontResourceCreator g_gfxFontResourceCreator; // the font resources' creator

// FUNCTION: 0x00AD9060 `dynamic atexit destructor for 'g_gfxFontResourceCreator''

// FUNCTION: 0x0091DA40
void GFxLoadProcess::ReadRgbaTag(GColor *color, GFxTagType tagType)
{
    if (tagType <= GFxTag_DefineShape2)
        GetStream()->ReadRgb(color);
    else
        GetStream()->ReadRgba(color);
}

// FUNCTION: 0x0091DA80 GFxImageFileInfo::GFxImageFileInfo

// FUNCTION: 0x0091DAE0
GFxMovieDefBindStates::GFxMovieDefBindStates(GFxSharedState *sharedStateArg)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);

    GFxState *statesVar[8];
    for (int i = 0; i < 8; i++)
        statesVar[i] = 0;
    const static GFxState::StateType stateQuery[8] = {
        GFxState::State_FileOpener,       GFxState::State_URLBuilder,
        GFxState::State_ImageCreator,     GFxState::State_ImportVisitor,
        GFxState::State_GradientParams,   GFxState::State_FontPackParams,
        GFxState::State_PreprocessParams, static_cast<GFxState::StateType>(0x1e)};

    sharedStateArg->GetStatesAddRef(statesVar, stateQuery, 8);
    pFileOpener.AdoptPtr(static_cast<GFxFileOpener *>(statesVar[0]));
    pURLBulider.AdoptPtr(static_cast<GFxURLBuilder *>(statesVar[1]));
    pImageCreator.AdoptPtr(static_cast<GFxImageCreator *>(statesVar[2]));
    pImportVisitor.AdoptPtr(static_cast<GFxImportVisitor *>(statesVar[3]));
    pGradientParams.AdoptPtr(static_cast<GFxGradientParams *>(statesVar[4]));
    pFontPackParams.AdoptPtr(static_cast<GFxFontPackParams *>(statesVar[5]));
    pPreprocessParams.AdoptPtr(static_cast<GFxPreprocessParams *>(statesVar[6]));
    pFontCompactorParams.AdoptPtr(statesVar[7]);
}

// FUNCTION: 0x0091DC20 GFxMovieDefBindStates::~GFxMovieDefBindStates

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

// FUNCTION: 0x0091DCE0
void GFxLoadStates::SetRelativePathForDataDef(GFxMovieDataDef *pdef)
{
    RelativePath = pdef->GetFileURL();
    if (!GFxURLBuilder::ExtractFilePath(&RelativePath))
        RelativePath.Clear();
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

// FUNCTION: 0x0091DE10 GFxLogBase<GFxLoadProcess>::`scalar deleting destructor'

// FUNCTION: 0x0091DE70 GFxResourceData::DataInterface::`scalar deleting destructor'

// FUNCTION: 0x0091DE90 GFxImageResource::GFxImageResource

// FUNCTION: 0x0091DF20
GFxMovieDefBindStates::GFxMovieDefBindStates(GFxMovieDefBindStates *otherArg)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pFileOpener = otherArg->pFileOpener;
    pURLBulider = otherArg->pURLBulider;
    pImageCreator = otherArg->pImageCreator;
    pImportVisitor = otherArg->pImportVisitor;

    pFontPackParams = otherArg->pFontPackParams;
    pGradientParams = otherArg->pGradientParams;
    pPreprocessParams = otherArg->pPreprocessParams;
    pFontCompactorParams = otherArg->pFontCompactorParams;
}

// FUNCTION: 0x0091E090 GFxMovieDefBindStates::`scalar deleting destructor'

// FUNCTION: 0x0091E0B0
bool GFxImageFileResourceCreator::CreateResource(DataHandle hdata, GFxResourceBindData *pbindData,
                                                 GFxLoadStates *pls) const
{
    GFxImageFileInfo *prfi = static_cast<GFxImageFileInfo *>(hdata);
    GASSERT(prfi);

    GPtr<GFxImageFileInfo> pimageFileInfo(new GFxImageFileInfo(*prfi), GPtr<GFxImageFileInfo>::Adopt);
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
        icreateInfo.pJpegSupport = pls->pJpegSupport;
        icreateInfo.pPngSupport = pls->pPngSupport;
        icreateInfo.ThreadedLoading = pls->IsThreadedLoading();
        icreateInfo.pExportName = prfi->ExportName.ToCStr();

        GFxImageCreator *pcreator = pls->GetBindStates()->pImageCreator;
        GPtr<GImageInfoBase> pimage;
        if (pcreator)
            pimage.AdoptPtr(pcreator->CreateImage(icreateInfo));

        if (pimage)
            pimageRes.AdoptPtr(new GFxImageResource(pimage.GetPtr(), imageKey, icreateInfo.Use));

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
        if (!pimageRes.AdoptPtr(static_cast<GFxImageResource *>(bh.WaitForResolve())))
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

// FUNCTION: 0x0091E4B0
bool GFxImageResourceCreator::CreateResource(DataHandle hdata, GFxResourceBindData *pbindData, GFxLoadStates *pls) const
{
    GImage *pimage = static_cast<GImage *>(hdata);
    GFxImageCreateInfo icreateInfo(pimage, GFxResource::Use_None, pls->GetRenderConfig(), pls->GetLog());
    icreateInfo.pJpegSupport = pls->pJpegSupport;
    icreateInfo.pPngSupport = pls->pPngSupport;
    icreateInfo.ThreadedLoading = pls->IsThreadedLoading() || pls->pTaskManager.GetPtr() != 0;

    GFxImageCreator *pcreator = pls->GetBindStates()->pImageCreator;
    if (!pcreator)
        return false;
    GImageInfoBase *pimageInfo = pcreator->CreateImage(icreateInfo);
    if (!pimageInfo)
        return false;
    GFxImageResource *pimageRes = new GFxImageResource(pimageInfo, GFxResource::Use_Bitmap);
    if (!pimageRes)
    {
        pimageInfo->Release();
        return false;
    }
    pbindData->pResource = pimageRes;
    pimageRes->Release();
    pimageInfo->Release();
    return true;
}

// FUNCTION: 0x00AD9080 `GFxImageResourceCreator::CreateImageResourceData'::`2'::`dynamic atexit destructor for 'creator''

// FUNCTION: 0x0091E5B0
GFxResourceData GFxImageResourceCreator::CreateImageResourceData(GImage *pimage)
{
    static GFxImageResourceCreator creator;
    if (pimage)
        return GFxResourceData(&creator, pimage);
    return GFxResourceData();
}

// FUNCTION: 0x0091E620
bool GFxFontResourceCreator::CreateResource(DataHandle hdata, GFxResourceBindData *pbindData, GFxLoadStates *plp) const
{
    GFxFont *pfd = static_cast<GFxFont *>(hdata);
    GASSERT(pfd);
    for (UPInt i = 0; i < plp->SubstituteFontMovieDefs.size(); i++)
    {
        GFxMovieDefImpl *pdefImpl = plp->SubstituteFontMovieDefs[i];
        GFxMovieDataDef::LoadTaskData *pdata = pdefImpl->GetDataDef()->pData;
        GFxFontDataUseNode *pnode = pdata->GetFirstFont();
        for (; pnode != 0; pnode = pnode->pNext)
        {
            GFxFont *pother = pnode->pFontData;
            if (pother->GetGlyphShapeCount() > 0 && pfd->MatchFont(pother->GetName(), pother->GetCreateFontFlags()))
            {
                pdefImpl->GetResourceBinding().GetResourceData(pbindData, pnode->BindIndex);
                return true;
            }
        }
    }
    if (!pfd->HasVectorOrRasterGlyphs() && pfd->GetName())
        pfd->SetNotResolvedFlag();
    if (!pbindData->pResource)
        pbindData->pResource.AdoptPtr(new GFxFontResource(pfd, pbindData->pBinding));
    return pbindData->pResource ? 1 : 0;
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
        icreateInfo.SetStates(0, pLoadStates->GetRenderConfig(), pLoadStates->GetLog(), pLoadStates->pJpegSupport,
                              pLoadStates->pPngSupport);
        icreateInfo.ThreadedLoading = pLoadStates->IsThreadedLoading();
        if (pimage)
            icreateInfo.SetImage(pimage);

        if (pLoadStates->GetBindStates()->pImageCreator)
            pimageInfo.AdoptPtr(pLoadStates->GetBindStates()->pImageCreator->CreateImage(icreateInfo));

        GPtr<GFxImageResource> pimageRes(new GFxImageResource(pimageInfo.GetPtr()), GPtr<GFxImageResource>::Adopt);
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

// === FROM GFxMovieDefBindStates.cpp ===

// FUNCTION: 0x0091F000 GFxLoadProcess::Execute

// FUNCTION: 0x0091F010 GFxLoadProcess::OnAbandon

// FUNCTION: 0x0091F050
GFxLoadProcess::~GFxLoadProcess()
{
    delete pJpegIn;
}

// FUNCTION: 0x0091F160
GFxLoadStates::GFxLoadStates() : ThreadedLoading(false)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
}

// FUNCTION: 0x0091F1C0
GFxLoadStates::GFxLoadStates(GFxLoaderImpl *ploader, GFxSharedState *pstates, GFxMovieDefBindStates *pbindStates)
    : ThreadedLoading(false)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pLoaderImpl = ploader;
    pWeakResourceLib = ploader->GetWeakLib();
    if (!pstates)
        pstates = ploader;
    if (pbindStates)
        pBindStates.AdoptPtr(new GFxMovieDefBindStates(pbindStates));
    else
        pBindStates.AdoptPtr(new GFxMovieDefBindStates(pstates));
    pLog = pstates->GetLog();
    pParseControl = pstates->GetParseControl();
    pProgressHandler = pstates->GetProgressHandler();
    pFontCacheManager = pstates->GetFontCacheManager();
    pTaskManager = pstates->GetTaskManager();
    pRenderConfig = pstates->GetRenderConfig();
    pJpegSupport =
        GPtr<GFxJpegSupport>(static_cast<GFxJpegSupport *>(pstates->GetStateAddRef(GFxState::State_JpegSupport)),
                             GPtr<GFxJpegSupport>::Adopt);
    pZlibSupport =
        GPtr<GFxZlibSupport>(static_cast<GFxZlibSupport *>(pstates->GetStateAddRef(GFxState::State_ZlibSupport)),
                             GPtr<GFxZlibSupport>::Adopt);
    pPngSupport = GPtr<GFxPNGSupport>(static_cast<GFxPNGSupport *>(pstates->GetStateAddRef(GFxState::State_PNGSupport)),
                                      GPtr<GFxPNGSupport>::Adopt);
}

// FUNCTION: 0x0091F500
GFxLoadStates::~GFxLoadStates()
{
}

// FUNCTION: 0x0091F620
GFxLoadStates *GFxLoadStates::CloneForImport() const
{
    GPtr<GFxMovieDefBindStates> pbindStates(new GFxMovieDefBindStates(pBindStates), GPtr<GFxMovieDefBindStates>::Adopt);
    GFxLoadStates *pnewStates = new GFxLoadStates;
    if (pnewStates)
    {
        pnewStates->pBindStates = pbindStates;
        pnewStates->pLoaderImpl = pLoaderImpl;
        pnewStates->pLog = pLog;
        pnewStates->pProgressHandler = pProgressHandler;
        pnewStates->pTaskManager = pTaskManager;
        pnewStates->pFontCacheManager = pFontCacheManager;
        pnewStates->pParseControl = pParseControl;
        pnewStates->pWeakResourceLib = pWeakResourceLib;
        pnewStates->pJpegSupport = pJpegSupport;
        pnewStates->pZlibSupport = pZlibSupport;
        pnewStates->pPngSupport = pPngSupport;
        pnewStates->pRenderConfig = pRenderConfig;
    }
    return pnewStates;
}
// FUNCTION: 0x0091DE30
bool GFxLoadProcess::BeginSWFLoading(GFile *pfile)
{
    if (!ProcessInfo.Initialize(pfile, GetLog(), pLoadStates->GetZlibSupport(), pLoadStates->pParseControl, true))
        return false;
    pLoadData->BeginSWFLoading(ProcessInfo.Header);
    return true;
}
