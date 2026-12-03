// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFile.h"

#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"

#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GFxFontManager.h"

#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"

#define GFX_FONTLIB_IMPORT_KEY "gfxfontlib.swf"

GFxDataAllocator::GFxDataAllocator()
{
    pAllocations = 0;
    pCurrent = 0;
    BytesLeft = 0;
}

GFxDataAllocator::~GFxDataAllocator()
{
    while (pAllocations)
    {
        Block *nextVar = pAllocations->pNext;
        GFREE_ALIGN(pAllocations);
        pAllocations = nextVar;
    }
}

void *GFxDataAllocator::OverflowAlloc(size_t bytesArg)
{

    if (bytesArg > BlockSize / 2)
        return AllocIndividual(bytesArg);

    const size_t alignedBlockHeaderVar = (sizeof(Block *) + (SYSTEMALIGNMENT - 1)) & ~(SYSTEMALIGNMENT - 1);
    if (bytesArg > BytesLeft)
    {
        Block *blockVar = (Block *)GALLOC_ALIGN(BlockSize + alignedBlockHeaderVar, SYSTEMALIGNMENT);
        if (!blockVar)
            return 0;

        blockVar->pNext = pAllocations;
        pAllocations = blockVar;

        pCurrent = (UByte *)(blockVar);
        pCurrent += alignedBlockHeaderVar;
        BytesLeft = BlockSize;
    }

    void *memVar = pCurrent;
    pCurrent += bytesArg;
    BytesLeft -= bytesArg;

    return memVar;
}

void *GFxDataAllocator::AllocIndividual(size_t bytesArg)
{
    Block *blockVar = (Block *)GALLOC_ALIGN(bytesArg + sizeof(Block), SYSTEMALIGNMENT);
    if (!blockVar)
        return 0;

    blockVar->pNext = pAllocations;
    pAllocations = blockVar;
    return (blockVar + 1);
}

// FUNCTION: 0x0091C570 GFxMovieDataDef::LoadTaskData::LoadTaskData

// FUNCTION: 0x0091D2D0
GFxMovieDataDef::GFxMovieDataDef(const GFxResourceKey &creationKeyArg, MovieDataType mtypeArg, const char *urlArg)
    : ResourceKey(creationKeyArg), MovieType(mtypeArg)
{

    pData = *new LoadTaskData(this, urlArg);
}

GFxMovieDataDef::~GFxMovieDataDef()
{
    pData->OnMovieDataDefRelease();
}

GFxMovieDataDef::DefBindingData::~DefBindingData()
{

    GFxFrameBindData *frameDataVar = pFrameData;
    pFrameData = 0;
    while (frameDataVar)
    {
        GFxFrameBindData *frameNextVar = frameDataVar->pNextFrame;
        frameDataVar->~GFxFrameBindData();
        frameDataVar = frameNextVar;
    }

    while (pImports)
    {
        GFxImportData *importVar = pImports;
        pImports = pImports->pNext;
        importVar->~GFxImportData();
    }

    while (pResourceNodes)
    {
        GFxResourceDataNode *nodeVar = pResourceNodes;
        pResourceNodes = pResourceNodes->pNext;
        nodeVar->~GFxResourceDataNode();
    }

    while (pFonts)
    {
        GFxFontDataUseNode *nodeVar = pFonts;
        pFonts = pFonts->pNext;
        nodeVar->~GFxFontDataUseNode();
    }
}

bool GFxMovieDataDef::TranslateFrameString(const GFxStringHash<UInt> &namedFramesArg, const char *labelArg,
                                           UInt *frameNumberArg, bool translateNumbersArg)
{
    if (!labelArg || !labelArg[0])
        return 0;

    if (translateNumbersArg)
    {

        bool digitFoundVar = 0;
        int iVar;

        for (iVar = 0; labelArg[iVar] != 0; iVar++)
        {
            UByte chVar = labelArg[iVar];
            if ((chVar >= '0') && (chVar <= '9'))
            {
                digitFoundVar = 1;
                continue;
            }
            if (chVar == '+' || chVar == '-')
            {
                if (!digitFoundVar)
                    continue;
            }
            if (chVar == ' ' || chVar == '\t')
                continue;

            goto translate_frame_label;
        }

        char *tailVar = 0;
        UInt numberVar = (UInt)strtod(labelArg, &tailVar);

        if (tailVar == labelArg || *tailVar != 0)
            return 0;

        *frameNumberArg = numberVar - 1;
        return 1;
    }

translate_frame_label:

    return namedFramesArg.get_CaseInsensitive(GFxString(labelArg), frameNumberArg);
}

GFxMovieDataDef::LoadTaskData::LoadTaskData(GFxMovieDataDef *dataDefArg, const char *urlArg)
    : FileURL(urlArg), GradientIdGenerator(GFxResourceId::IdType_GradientImage)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);

    FileAttributes = 0;
    pMetadata = 0;
    MetadataSize = 0;

    pPathAllocator = new GFxPathAllocator();

    LoadingCanceled = false;
    LoadState = LS_Uninitialized;
    LoadingFrame = 0;
    TagCount = 0;

    ResIndexCounter = 0;
    InitActionsCnt = 0;

    GPtr<GFxSpriteDef> defVar = *new GFxSpriteDef(dataDefArg);
    defVar->InitEmptyClipDef();
    AddResource(GFxResourceId(GFxCharacterDef::CharId_EmptyMovieClip), defVar);

    GPtr<GFxEditTextCharacterDef> textDefVar = *new GFxEditTextCharacterDef();
    textDefVar->InitEmptyTextDef();
    AddResource(GFxResourceId(GFxCharacterDef::CharId_EmptyTextField), textDefVar);
}

// FUNCTION: 0x0091D370 GFxMovieDataDef::LoadTaskData::Read
void GFxMovieDataDef::LoadTaskData::Read(GFxLoadProcess *lpArg, GFxMovieBindProcess *bpArg)
{
    GASSERT(LoadState == LS_LoadingFrames);

    GFxStream &streamVar = *lpArg->GetStream();

    {
        GLock::Locker lockVar(&PlaylistLock);
        Playlist.resize(Header.FrameCount);
        InitActionList.resize(Header.FrameCount);
    }

    streamVar.LogParseClass(Header.FrameRect);
    streamVar.LogParse("Note: SWF Frame Rate = %f, Frames = %d\n", Header.FPS, Header.FrameCount);

    TagCount = 0;

    int tagLoadedBytesVar = 0;
    bool notifyNeededVar = false;
    int loadUpdateIncrementVar = (Header.FileLength / 30);
    if (loadUpdateIncrementVar < 1024 * 8)
        loadUpdateIncrementVar = 1024 * 8;

    const GFxSWFProcessInfo &piVar = lpArg->GetProcessInfo();

    while ((UInt32)streamVar.Tell() < piVar.FileEndPos)
    {

        if (LoadingCanceled)
        {

            lpArg->CleanupFrameTags();
            if (bpArg)
                bpArg->SetBindState(GFxMovieDefImpl::BS_Canceled);
            else
                UpdateLoadState(LoadingFrame, LS_LoadCanceled);
            return;
        }

        GFxTagInfo tagInfoVar;
        GFxTagType tagTypeVar = streamVar.OpenTag(&tagInfoVar);

        tagLoadedBytesVar += tagInfoVar.TagLength;

#ifndef GFC_NO_THREADSUPPORT
        if (notifyNeededVar &&
            ((LoadingFrame == 1) || (tagLoadedBytesVar > loadUpdateIncrementVar) || (tagInfoVar.TagLength > 1024 * 8)))
        {
            FrameUpdated.NotifyAll();
            notifyNeededVar = false;
            tagLoadedBytesVar = 0;
        }
#endif

        lpArg->ReportProgress(FileURL, tagInfoVar);

        GFxLoaderImpl::LoaderFunction lfVar = NULL;

        if (tagTypeVar == GFxTag_EndFrame)
        {
        }
        else if (GFxLoaderImpl::GetTagLoader(tagTypeVar, &lfVar))
        {

            (*lfVar)(lpArg, tagInfoVar);
        }
        else
        {

            streamVar.LogParse("*** no tag loader for type %d\n", tagTypeVar);
            streamVar.LogTagBytes();
        }

        streamVar.CloseTag();
        TagCount++;

        if (tagTypeVar == GFxTag_EndFrame)
        {

            if (!FinishLoadingFrame(lpArg, false))
            {

                return;
            }

            notifyNeededVar = true;

            streamVar.LogParse("  ShowFrame\n");

            if (bpArg)
            {
                bpArg->BindNextFrame();
            }
        }

        else if (tagTypeVar == 0)
        {
            if ((unsigned)streamVar.Tell() != piVar.FileEndPos)
            {

                streamVar.LogWarning("Warning: GFxLoader - GFxStream-end tag hit, but not at the "
                                     "end of the file yet; stopping for safety\n");
                break;
            }
        }
    }

    if (lpArg->FrameTagsAvailable())
    {
        FinishLoadingFrame(lpArg, true);

        if (bpArg)
            bpArg->BindNextFrame();
    }
    else
    {

        UpdateLoadState(LoadingFrame, LS_LoadFinished);
    }
}

class GFxMovieDataDefFileKeyData : public GRefCountBase<GFxMovieDataDefFileKeyData>
{
    friend class GFxMovieDataDefFileKeyInterface;

    GFxString FileName;
    GPtr<GFxFileOpener> pFileOpener;

    SInt64 ModifyTime;

    GPtr<GFxImageCreator> pImageCreator;

    GPtr<GFxPreprocessParams> pPreprocessParams;

  public:
    GFxMovieDataDefFileKeyData(const char *filenameArg, SInt64 modifyTimeArg, GFxFileOpener *fileOpenerArg,
                               GFxImageCreator *imageCreatorArg, GFxPreprocessParams *preprocessParamsArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
        FileName = filenameArg;
        ModifyTime = modifyTimeArg;
        pFileOpener = fileOpenerArg;
        pImageCreator = imageCreatorArg;
        pPreprocessParams = preprocessParamsArg;
    }

    // FUNCTION: 0x00917A20
    bool operator==(GFxMovieDataDefFileKeyData &otherArg) const
    {
        return pFileOpener == otherArg.pFileOpener && pImageCreator == otherArg.pImageCreator &&
               ModifyTime == otherArg.ModifyTime && FileName == otherArg.FileName &&
               pPreprocessParams == otherArg.pPreprocessParams;
    }
    bool operator!=(GFxMovieDataDefFileKeyData &otherArg) const
    {
        return !operator==(otherArg);
    }

    size_t GetHashCode() const
    {
        size_t fileHashCodeVar = GFxString::BernsteinHashFunction(FileName.ToCStr(), FileName.GetSize());
        return fileHashCodeVar ^ ((size_t)ModifyTime) ^ ((size_t)pFileOpener.GetPtr()) ^
               (((size_t)pFileOpener.GetPtr()) >> 7) ^ ((size_t)pImageCreator.GetPtr()) ^
               (((size_t)pImageCreator.GetPtr()) >> 7) ^ ((size_t)pPreprocessParams.GetPtr()) ^
               (((size_t)pPreprocessParams.GetPtr()) >> 7);
    }
};

class GFxMovieDataDefFileKeyInterface : public GFxResourceKey::KeyInterface
{
  public:
    typedef GFxResourceKey::KeyHandle KeyHandle;

    virtual void AddRef(KeyHandle hdataArg)
    {
        GASSERT(hdataArg);
        ((GFxMovieDataDefFileKeyData *)hdataArg)->AddRef();
    }
    virtual void Release(KeyHandle hdataArg)
    {
        GASSERT(hdataArg);
        ((GFxMovieDataDefFileKeyData *)hdataArg)->Release();
    }

    virtual GFxResourceKey::KeyType GetKeyType(KeyHandle hdataArg) const
    {
        GUNUSED(hdataArg);
        return GFxResourceKey::Key_File;
    }

    virtual size_t GetHashCode(KeyHandle hdataArg) const
    {
        GASSERT(hdataArg);
        return ((GFxMovieDataDefFileKeyData *)hdataArg)->GetHashCode();
    }

    virtual bool KeyEquals(KeyHandle hdataArg, const GFxResourceKey &otherArg)
    {
        if (this != otherArg.GetKeyInterface())
            return 0;
        return *((GFxMovieDataDefFileKeyData *)hdataArg) == *((GFxMovieDataDefFileKeyData *)otherArg.GetKeyData());
    }

    const char *GetFileURL(KeyHandle hdataArg) const
    {
        GFxMovieDataDefFileKeyData *dataVar = (GFxMovieDataDefFileKeyData *)hdataArg;
        GASSERT(dataVar);
        return dataVar->FileName.ToCStr();
    }
};

static GFxMovieDataDefFileKeyInterface GFxMovieDataDefFileKeyInterface_Instance;

GFxResourceKey GFxMovieDataDef::CreateMovieFileKey(const char *filenameArg, SInt64 modifyTimeArg,
                                                   GFxFileOpener *fileOpenerArg, GFxImageCreator *imageCreatorArg,
                                                   GFxPreprocessParams *preprocessParamsArg)
{
    GPtr<GFxMovieDataDefFileKeyData> dataVar = *new GFxMovieDataDefFileKeyData(
        filenameArg, modifyTimeArg, fileOpenerArg, imageCreatorArg, preprocessParamsArg);

    return GFxResourceKey(&GFxMovieDataDefFileKeyInterface_Instance, (GFxResourceKey::KeyHandle)dataVar.GetPtr());
}

GFxMovieBindProcess::GFxMovieBindProcess(GFxLoadStates *lsArg, GFxMovieDefImpl *defImplArg,
                                         GFxLoaderImpl::LoadStackItem *loadStackArg)
    : GFxLoaderTask(lsArg, Id_MovieBind), pFrameBindData(0), GlyphTextureIdGen(GFxResourceId::IdType_DynFontImage),
      pBindData(defImplArg->pBindData), pLoadStack(loadStackArg)
{

    pDataDef = pBindData->GetDataDef();
    Stripped = ((pDataDef->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0);
}
GFxMovieBindProcess::~GFxMovieBindProcess()
{
    if (pBindData)
    {
        if (pBindData->GetBindState() == GFxMovieDefImpl::BS_InProgress)
            pBindData->SetBindState(GFxMovieDefImpl::BS_Canceled);
        pBindData = 0;
    }
}

GFxMovieBindProcess::BindStateType GFxMovieBindProcess::BindNextFrame()
{

    if (!pBindData)
        return GFxMovieDefImpl::BS_Canceled;

    BindStateType startBindStateTypeVar = GetBindStateType();

    if (startBindStateTypeVar != GFxMovieDefImpl::BS_InProgress)
    {
        if (startBindStateTypeVar == GFxMovieDefImpl::BS_NotStarted)
        {
            SetBindState(GFxMovieDefImpl::BS_InProgress | GetBindStateFlags());

            GASSERT(pBindData->BindingFrame == 0);
        }
        else
        {
            return startBindStateTypeVar;
        }
    }

    GFxFrameBindData *frameDataVar = GetNextFrameBindData();

#ifndef GFC_NO_THREADSUPPORT
    if (!frameDataVar)
    {
        GFxMovieDataDef::LoadTaskData *loadDataVar = pDataDef->pData;

        GMutex::Locker lockVar(&loadDataVar->FrameUpdateMutex);
        frameDataVar = GetNextFrameBindData();

        while ((frameDataVar == 0) && (loadDataVar->LoadState == GFxMovieDataDef::LS_LoadingFrames) &&
               !pBindData->BindingCanceled)
        {
            loadDataVar->FrameUpdated.Wait(&loadDataVar->FrameUpdateMutex);
            frameDataVar = GetNextFrameBindData();
        };

        if (loadDataVar->LoadState == GFxMovieDataDef::LS_LoadCanceled)
            pBindData->BindingCanceled = true;
    }
#endif

    if (!frameDataVar || pBindData->BindingCanceled)
    {

        FinishBinding();
        BindStateType bindStateVar =
            pBindData->BindingCanceled ? GFxMovieDefImpl::BS_Canceled : GFxMovieDefImpl::BS_Error;
        SetBindState(bindStateVar | GetBindStateFlags());

        pBindData = 0;
        return bindStateVar;
    }

    GASSERT(pBindData->BindingFrame == frameDataVar->Frame);
    pFrameBindData = frameDataVar;

    GFxLoadStates *lsVar = pLoadStates;
    UInt loadFlagsVar = pBindData->LoadFlags;
    bool fontImportsSucceededVar = true;

    if (!(loadFlagsVar & GFxLoader::LoadDisableImports))
    {
        UInt iimportVar;
        GFxImportData *importDataVar = frameDataVar->pImportData;

        for (iimportVar = 0; iimportVar < frameDataVar->ImportCount; iimportVar++, importDataVar = importDataVar->pNext)
        {

            GASSERT(importDataVar != 0);
            GASSERT(importDataVar->Frame <= pBindData->BindingFrame);

            const GFxString &sourceURLVar = importDataVar->SourceUrl;

            static const char fontlibKey[] = GFX_FONTLIB_IMPORT_KEY;
            const UPInt fontlibKeySizeVar = sizeof(fontlibKey) - 1;

            if ((sourceURLVar.GetSize() >= fontlibKeySizeVar) &&
                (GFxString::CompareNoCase(sourceURLVar.ToCStr() + (sourceURLVar.GetSize() - fontlibKeySizeVar),
                                          fontlibKey) == 0))
            {

                GPtr<GFxMovieDefImpl> defImplVar = *pBindData->GetMovieDefImplAddRef();
                if (!defImplVar)
                    continue;
                if (defImplVar->GetFontLib())
                {
                    if (!pBindData->ResolveImportThroughFontLib(importDataVar, lsVar, defImplVar))
                        fontImportsSucceededVar = false;
                    continue;
                }
            }

            GFxMovieDefImpl *defVar = 0;

            GPtr<GFxLoadStates> importLoadStatesVar = *lsVar->CloneForImport();

            UInt importLoadFlagsVar = loadFlagsVar | GFxLoader::LoadWaitCompletion;

            GFxLoaderImpl::LoadStackItem loadStackVar(pBindData->pDefImpl_Unsafe);
            if (!pLoadStack)
                pLoadStack = &loadStackVar;
            else
            {
                GFxLoaderImpl::LoadStackItem *tailVar = pLoadStack;
                while (tailVar->pNext)
                    tailVar = tailVar->pNext;
                tailVar->pNext = &loadStackVar;
            }

            if (Stripped && (sourceURLVar.GetSize() > 4) &&
                (GFxString::CompareNoCase(sourceURLVar.ToCStr() + (sourceURLVar.GetSize() - 4), ".swf") == 0))
            {
                GFxURLBuilder::LocationInfo locVar(GFxURLBuilder::File_Import, sourceURLVar, lsVar->GetRelativePath());
                locVar.FileName.Resize(sourceURLVar.GetSize() - 4);
                locVar.FileName += ".gfx";

                defVar =
                    GFxLoaderImpl::CreateMovie_LoadState(importLoadStatesVar, locVar, importLoadFlagsVar, pLoadStack);
            }

            if (!defVar)
            {
                GFxURLBuilder::LocationInfo locVar(GFxURLBuilder::File_Import, sourceURLVar, lsVar->GetRelativePath());
                defVar =
                    GFxLoaderImpl::CreateMovie_LoadState(importLoadStatesVar, locVar, importLoadFlagsVar, pLoadStack);
            }

            if (pLoadStack == &loadStackVar)
                pLoadStack = NULL;
            else
            {
                GFxLoaderImpl::LoadStackItem *tailVar = pLoadStack;
                while (tailVar->pNext)
                {
                    if (tailVar->pNext == &loadStackVar)
                    {
                        tailVar->pNext = tailVar->pNext->pNext;
                        break;
                    }
                    tailVar = tailVar->pNext;
                }
                GASSERT(!tailVar->pNext);
            }

            if (!defVar)
            {

                FinishBinding();
                SetBindState(GFxMovieDefImpl::BS_Error | GetBindStateFlags());
                return GFxMovieDefImpl::BS_Error;
            }
            else
            {

                bool recursiveVar = (defVar->pBindData == pBindData);
                if (recursiveVar && lsVar->GetLog())
                    lsVar->GetLog()->LogWarning("Warning: Self recursive import detected in '%s'\n",
                                                sourceURLVar.ToCStr());

                pBindData->ResolveImport(importDataVar, defVar, lsVar, recursiveVar);

                GFxImportVisitor *importVistorVar = lsVar->GetBindStates()->pImportVisitor;
                if (importVistorVar)
                {

                    GPtr<GFxMovieDefImpl> defImplVar = *pBindData->GetMovieDefImplAddRef();
                    if (defImplVar)
                        importVistorVar->Visit(defImplVar, defVar, sourceURLVar.ToCStr());
                }

                defVar->Release();
            }
        }
    }

    GFxResourceDataNode *resDataVar = frameDataVar->pResourceData;
    UInt iresVar;
    GFxResourceBinding &resourceBindingVar = pBindData->ResourceBinding;

    for (iresVar = 0; iresVar < frameDataVar->ResourceCount; iresVar++, resDataVar = resDataVar->pNext)
    {
        GASSERT(resDataVar != 0);

        if (!resDataVar->Data.IsValid())
        {

#ifdef GFC_BUILD_DEBUG
            if (!(loadFlagsVar & GFxLoader::LoadDisableImports) && fontImportsSucceededVar)
            {
                GFxResourceBindData rbdVar;
                resourceBindingVar.GetResourceData(&rbdVar, resDataVar->BindIndex);
                GASSERT(rbdVar.pResource.GetPtr() != 0);
            }
#else
            GUNUSED(fontImportsSucceededVar);
#endif
        }
        else
        {

            GFxResourceBindData bdVar;
            bdVar.pBinding = &resourceBindingVar;
            bdVar.pResource = 0;

            if (resDataVar->Data.CreateResource(&bdVar, lsVar))
            {

                resourceBindingVar.SetBindData(resDataVar->BindIndex, bdVar);
            }
            else
            {
                if (pBindData->BindingCanceled)
                {

                    FinishBinding();
                    SetBindState(GFxMovieDefImpl::BS_Canceled | GetBindStateFlags());
                    pBindData = 0;
                    return GFxMovieDefImpl::BS_Canceled;
                }

                resourceBindingVar.SetBindData(resDataVar->BindIndex, bdVar);
            }
        }
    }

    if (frameDataVar->FontCount)
    {
        GTL::garray<GFxFontResource *> fontsVar;

        GFxFontDataUseNode *fontDataVar = frameDataVar->pFontData;
        UInt ifontVar;

        for (ifontVar = 0; ifontVar < frameDataVar->FontCount; ifontVar++, fontDataVar = fontDataVar->pNext)
        {
            GASSERT(fontDataVar != 0);

            GFxResourceBindData rbdVar;
            resourceBindingVar.GetResourceData(&rbdVar, fontDataVar->BindIndex);

            if (rbdVar.pResource)
            {
                GASSERT(rbdVar.pResource->GetResourceType() == GFxResource::RT_Font);
                GFxFontResource *fontVar = (GFxFontResource *)rbdVar.pResource.GetPtr();
                fontsVar.push_back(fontVar);
            }
        }

        if (fontsVar.size())
        {

            if (lsVar->GetFontPackParams() != 0)
            {
                GFx_GenerateFontBitmaps(lsVar->GetFontPackParams(), fontsVar, lsVar->GetBindStates()->pImageCreator,
                                        lsVar->GetRenderConfig(), lsVar->pLog, &GlyphTextureIdGen,
                                        lsVar->IsThreadedLoading());
            }
            else
            {

                GFC_DEBUG_WARNING(!lsVar->GetFontCacheManager() ||
                                      !lsVar->GetFontCacheManager()->IsDynamicCacheEnabled(),
                                  "Both font packing and dynamic cache disabled - text will be "
                                  "vectorized");
            }
        }
    }

    pBindData->BytesLoaded = frameDataVar->BytesLoaded;
    GAtomicOps<UInt>::Store_Release(&pBindData->BindingFrame, pBindData->BindingFrame + 1);

    if (pBindData->BindingFrame == 1)
    {

        SetBindState(GetBindState() | GFxMovieDefImpl::BSF_Frame1Loaded);
    }

    if (pBindData->BindingFrame == pDataDef->GetFrameCount())
    {

        pBindData->BytesLoaded = pDataDef->GetFileBytes();
        FinishBinding();

        SetBindState(GFxMovieDefImpl::BS_Finished | GetBindStateFlags() | GFxMovieDefImpl::BSF_LastFrameLoaded);
    }

    GFxProgressHandler *phVar = lsVar->GetProgressHandler();
    if (phVar)
    {
        phVar->ProgressUpdate(GFxProgressHandler::Info(pBindData->GetDataDef()->pData->FileURL, pBindData->BytesLoaded,
                                                       pBindData->GetDataDef()->GetFileBytes(), pBindData->BindingFrame,
                                                       pBindData->GetDataDef()->GetFrameCount()));
    }

    return GetBindStateType();
}

void GFxMovieBindProcess::FinishBinding()
{
    pBindData->ResourceBinding.Freeze();
}

GFxMovieView *GFxMovieDefImpl::CreateInstance(bool initFirstFrameArg)
{
    GFxMovieRoot *rootVar = new GFxMovieRoot();
    if (!rootVar)
        return 0;

    GPtr<GFxSprite> rootMovieVar = *new GFxSprite(GetDataDef(), this, rootVar, NULL, GFxResourceId());

    if (!rootMovieVar)
    {
        rootVar->Release();
        return 0;
    }

    rootMovieVar->SetLevel(0);
    rootVar->SetLevelMovie(0, rootMovieVar);

    if (initFirstFrameArg)
        rootVar->Advance(0.0f, 0);

    return rootVar;
}

bool GFxMovieDefImpl::BindTaskData::ResolveImportThroughFontLib(GFxImportData *importArg, GFxLoadStates *lsArg,
                                                                GFxMovieDefImpl *ourDefImplArg)
{
    GPtr<GFxFontLib> fontLibVar = ourDefImplArg->GetFontLib();
    GPtr<GFxFontMap> fontMapVar = ourDefImplArg->GetFontMap();
    if (!fontLibVar)
        return false;
    bool allSucceededVar = 1;

    for (UInt iVar = 0; iVar < importArg->Imports.size(); iVar++)
    {
        GFxImportData::Symbol &symbolVar = importArg->Imports[iVar];

        const char *fontNameVar = symbolVar.SymbolName.ToCStr();
        const char *lookupFontNameVar = fontNameVar;
        UInt lookupFontFlagsVar = 0;
        GFxFontMap::MapEntry fontEntryVar;

        if (fontMapVar && fontMapVar->GetFontMapping(&fontEntryVar, fontNameVar))
        {
            lookupFontNameVar = fontEntryVar.Name.ToCStr();
            lookupFontFlagsVar = fontEntryVar.UpdateFontFlags(lookupFontFlagsVar);
        }

        GFxFontLib::FontResult frVar;
        if (fontLibVar->FindFont(&frVar, lookupFontNameVar, lookupFontFlagsVar, ourDefImplArg,
                                 ourDefImplArg->pSharedState))
        {

            GFxMovieDefImpl *fontDefImplVar = (GFxMovieDefImpl *)frVar.GetMovieDef();
            if (fontDefImplVar->pBindData != this)
                AddResourceImportMovie(fontDefImplVar);

            GFxResourceBindData bindDataVar;
            bindDataVar.pBinding = &fontDefImplVar->pBindData->ResourceBinding;
            bindDataVar.pResource = frVar.GetFontResource();

            SetResourceBindData(GFxResourceId(symbolVar.CharacterId), bindDataVar, symbolVar.SymbolName.ToCStr());
        }
        else
        {

            allSucceededVar = 0;

            GFxLog *logVar = lsArg->GetLog();
            if (logVar)
            {
                if (lookupFontNameVar == fontNameVar)
                    logVar->LogError("Import error: Font '%s' not found in GFxFontMap or GFxFontLib\n", fontNameVar);
                else
                {
                    const char *styleVar = "";
                    switch (fontEntryVar.Flags)
                    {
                    case GFxFontMap::MFF_Normal:
                        styleVar = " Normal";
                        break;
                    case GFxFontMap::MFF_Bold:
                        styleVar = " Bold";
                        break;
                    case GFxFontMap::MFF_Italic:
                        styleVar = " Italic";
                        break;
                    case GFxFontMap::MFF_BoldItalic:
                        styleVar = " Bold Italic";
                        break;
                    default:
                        styleVar = "";
                        break;
                    }

                    logVar->LogError("Import error: Font '%s' mapped to '%s'%s not found "
                                     "in GFxFontLib\n",
                                     fontNameVar, lookupFontNameVar, styleVar);
                }
            }
        }
    }

    GLock::Locker locVar(&ImportSourceLock);
    ImportSourceMovies.push_back(0);
    return allSucceededVar;
}

size_t GFxMovieDefBindStates::GetHashCode() const
{
    return ((size_t)pFileOpener.GetPtr()) ^ (((size_t)pFileOpener.GetPtr()) >> 7) ^ ((size_t)pURLBulider.GetPtr()) ^
           (((size_t)pURLBulider.GetPtr()) >> 7) ^ ((size_t)pImageCreator.GetPtr()) ^
           (((size_t)pImageCreator.GetPtr()) >> 7) ^ ((size_t)pImportVisitor.GetPtr()) ^
           (((size_t)pImportVisitor.GetPtr()) >> 7) ^

           ((size_t)pGradientParams.GetPtr()) ^ (((size_t)pGradientParams.GetPtr()) >> 7) ^
           ((size_t)pFontPackParams.GetPtr()) ^ (((size_t)pFontPackParams.GetPtr()) >> 7) ^
           ((size_t)pFontCompactorParams.GetPtr()) ^ (((size_t)pFontCompactorParams.GetPtr()) >> 7) ^
           ((size_t)pPreprocessParams.GetPtr()) ^ (((size_t)pPreprocessParams.GetPtr()) >> 7);
}

bool GFxMovieDefBindStates::operator==(GFxMovieDefBindStates &otherArg) const
{

    return pFileOpener == otherArg.pFileOpener && pURLBulider == otherArg.pURLBulider &&
           pImageCreator == otherArg.pImageCreator && pImportVisitor == otherArg.pImportVisitor &&

           pGradientParams == otherArg.pGradientParams && pFontPackParams == otherArg.pFontPackParams &&
           pPreprocessParams == otherArg.pPreprocessParams && pFontCompactorParams == otherArg.pFontCompactorParams;
}

class GFxMovieDefImplKey : public GRefCountBase<GFxMovieDefImplKey>
{

    GPtr<GFxMovieDataDef> pDataDef;
    GPtr<GFxMovieDefBindStates> pBindStates;

  public:
    GFxMovieDefImplKey(GFxMovieDataDef *dataDefArg, GFxMovieDefBindStates *bindStatesArg)
        : pDataDef(dataDefArg), pBindStates(bindStatesArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }

    size_t GetHashCode() const
    {
        return ((size_t)pDataDef.GetPtr()) ^ (((size_t)pDataDef.GetPtr()) >> 7) ^ pBindStates->GetHashCode();
    }
    bool operator==(GFxMovieDefImplKey &otherArg) const
    {
        return pDataDef == otherArg.pDataDef && *pBindStates == *otherArg.pBindStates;
    }
    bool operator!=(GFxMovieDefImplKey &otherArg) const
    {
        return !operator==(otherArg);
    }
};

class GFxMovieDefImplKeyInterface : public GFxResourceKey::KeyInterface
{
  public:
    typedef GFxResourceKey::KeyHandle KeyHandle;

    virtual void AddRef(KeyHandle hdataArg)
    {
        GASSERT(hdataArg);
        ((GFxMovieDefImplKey *)hdataArg)->AddRef();
    }
    virtual void Release(KeyHandle hdataArg)
    {
        GASSERT(hdataArg);
        ((GFxMovieDefImplKey *)hdataArg)->Release();
    }
    virtual GFxResourceKey::KeyType GetKeyType(KeyHandle hdataArg) const
    {
        GUNUSED(hdataArg);
        return GFxResourceKey::Key_Unique;
    }

    virtual size_t GetHashCode(KeyHandle hdataArg) const
    {
        GASSERT(hdataArg);
        return ((GFxMovieDefImplKey *)hdataArg)->GetHashCode();
    }
    virtual bool KeyEquals(KeyHandle hdataArg, const GFxResourceKey &otherArg)
    {
        if (this != otherArg.GetKeyInterface())
            return 0;
        return *((GFxMovieDefImplKey *)hdataArg) == *((GFxMovieDefImplKey *)otherArg.GetKeyData());
    }
};

static GFxMovieDefImplKeyInterface GFxMovieDefImplKeyInterface_Instance;

GFxResourceKey GFxMovieDefImpl::CreateMovieKey(GFxMovieDataDef *dataDefArg, GFxMovieDefBindStates *bindStatesArg)
{
    GPtr<GFxMovieDefImplKey> keyVar = *new GFxMovieDefImplKey(dataDefArg, bindStatesArg);

    return GFxResourceKey(&GFxMovieDefImplKeyInterface_Instance, (GFxResourceKey::KeyHandle)keyVar.GetPtr());
}

#ifdef GFC_BUILD_DEBUG

class ASClassCounter
{
  public:
    GAtomicInt<UInt> Count;

    ASClassCounter()
    {
        Count = 0;
    }

    ~ASClassCounter()
    {
        GASSERT(Count == 0);
    }
};

ASClassCounter AS_Counter_Instance;

GASExecuteTag::GASExecuteTag()
{
    AS_Counter_Instance.Count++;
}
GASExecuteTag::~GASExecuteTag()
{
    AS_Counter_Instance.Count--;
}

#endif

// FUNCTION: 0x00918700
void GFxInitImportActions::Execute(GFxSprite *mArg)
{

    ExecuteInContext(mArg, mArg->GetResourceMovieDef(), 0);
}

// FUNCTION: 0x00917F50
void GFxInitImportActions::ExecuteInContext(GFxSprite *mArg, GFxMovieDefImpl *bindDefArg, bool recursiveCheckArg)
{
    GFxMovieDefImpl *sourceImportMovieVar = bindDefArg->pBindData->GetImportSourceMovie(ImportIndex);

    if (sourceImportMovieVar && sourceImportMovieVar->GetDataDef()->HasInitActions())
    {

        if (recursiveCheckArg && (sourceImportMovieVar == mArg->GetResourceMovieDef()))
            return;

        mArg->ExecuteImportedInitActions(sourceImportMovieVar);
    }
}

// FUNCTION: 0x009176E0 GFxMovieDataDef::GetResourceTypeCode
// FUNCTION: 0x009176F0 GFxMovieDataDef::GetVersion
// FUNCTION: 0x00917700 GFxMovieDataDef::GetLoadingFrame
// FUNCTION: 0x00917710 GFxMovieDataDef::GetSWFFlags
// FUNCTION: 0x00917720 GFxMovieDataDef::GetFrameCount
// FUNCTION: 0x00918B90 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>>::clear
// FUNCTION: 0x009178E0 GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData
// FUNCTION: 0x00917A10 GFxMovieDataDefFileKeyInterface::GetFileURL
// FUNCTION: 0x00917A80 GFxMovieDataDefFileKeyInterface::GetHashCode
// FUNCTION: 0x00917AC0 GFxMovieDataDefFileKeyInterface::KeyEquals
// FUNCTION: 0x0097AD60 GFxMovieDataDefFileKeyInterface::GetKeyType
// FUNCTION: 0x00917AE0 GFxMovieDataDef::CreateMovieFileKey
// FUNCTION: 0x00917E60 GFxMovieDefImplKeyInterface::GetHashCode
// FUNCTION: 0x00917E80 GFxMovieDefImplKeyInterface::KeyEquals
// FUNCTION: 0x00917EC0 GFxMovieDefImpl::CreateMovieKey
// FUNCTION: 0x009179B0 GFxMovieDataDefFileKeyData::~GFxMovieDataDefFileKeyData
// FUNCTION: 0x00918730 std::garray<GPtr<GFxMovieDefImpl> >::resize_impl
// FUNCTION: 0x0091A770 GFxMovieDataDef::TranslateFrameString
// FUNCTION: 0x0091B6B0 GFxMovieDataDef::DefBindingData::~DefBindingData

// FUNCTION: 0x00917DE0 GFxMovieDefBindStates::GetHashCode
// FUNCTION: 0x00918270 GFxLoadProcess::ReportProgress

// FUNCTION: 0x00917E00 GFxMovieDefBindStates::operator==
