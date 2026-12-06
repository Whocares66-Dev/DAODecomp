// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxMovieDefKey.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFile.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GFxFontManager.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxConstShapeCharacterDef.h"
#include "gfx/GFxFontResource.h"
#define GFX_FONTLIB_IMPORT_KEY "gfxfontlib.swf"

typedef GTL::garray_base<GPtr<GFxMovieDefImpl>, GTL::garray<GPtr<GFxMovieDefImpl> > > GFxMovieDefImplPtrArrayBase;

template <>
inline __declspec(noinline) void GTL::ghash_set<GFxSharedStateImpl::StatePtr,
                                                GFxSharedStateImpl::StatePtrHashOp>::check_expand()
{
    if (pTable == NULL)
    {
        set_raw_capacity(GFC_HASH_MIN_SIZE);
    }
    else if (pTable->EntryCount * 5 > (pTable->SizeMask + 1) * 4)
    {
        set_raw_capacity((pTable->SizeMask + 1) * 2);
    }
}

typedef GTL::ghash_uncached<GFxResourceId, GFxResourceHandle, GFxResourceId::HashOp>::container MovieResourceSet;

typedef GTL::ghash_node<GFxResourceId, GFxResourceHandle, GFxResourceId::HashOp> MovieResourceNode;

typedef GTL::ghash<GFxResourceId, GFxString> MovieExportTable;

typedef GTL::ghash_node<GFxResourceId, GFxString, GTL::gfixed_size_hash<GFxResourceId> > MovieExportNode;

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

// FUNCTION: 0x009171E0
GFxDataAllocator::GFxDataAllocator() : pAllocations(NULL)
{
    pCurrent = NULL;
    BytesLeft = 0;
}

// FUNCTION: 0x009171F0
GFxDataAllocator::~GFxDataAllocator()
{
    while (pAllocations)
    {
        Block *next = pAllocations->pNext;
        GFREE(pAllocations);
        pAllocations = next;
    }
}

// FUNCTION: 0x00917220
void *GFxDataAllocator::AllocIndividual(size_t size)
{
    Block *block = static_cast<Block *>(GMemory::Alloc(size + sizeof(Block)));
    if (!block)
        return 0;
    block->pNext = pAllocations;
    pAllocations = block;
    return block + 1;
}

// FUNCTION: 0x00917250
void GFxMovieDataDef::LoadTaskData::OnMovieDataDefRelease()
{
    if (LoadState <= LS_LoadingFrames)
        LoadingCanceled = true;
}

// FUNCTION: 0x00917260
void GFxMovieDataDef::LoadTaskData::UpdateLoadState(UInt loadingFrameArg, MovieLoadState loadStateArg)
{
#ifndef GFC_NO_THREADSUPPORT
    GMutex::Locker lockVar(&FrameUpdateMutex);
    LoadingFrame = loadingFrameArg;
    LoadState = loadStateArg;
    FrameUpdated.NotifyAll();
#else
    LoadingFrame = loadingFrameArg;
    LoadState = loadStateArg;
#endif
}

// FUNCTION: 0x009172A0
void GFxMovieDataDef::LoadTaskData::NotifyFrameUpdated()
{
#ifndef GFC_NO_THREADSUPPORT
    GMutex::Locker lockVar(&FrameUpdateMutex);
    FrameUpdated.NotifyAll();
#endif
}

// FUNCTION: 0x009172D0
void GFxMovieDataDef::LoadTaskData::WaitForLoadFinish()
{
#ifndef GFC_NO_THREADSUPPORT
    if (LoadState <= LS_LoadingFrames)
    {
        GMutex::Locker lockVar(&FrameUpdateMutex);
        while (LoadState <= LS_LoadingFrames)
            FrameUpdated.Wait(&FrameUpdateMutex);
    }
#endif
}

// FUNCTION: 0x00917320
void GFxMovieDataDef::LoadTaskData::WaitForFrame(UInt frameArg)
{
#ifndef GFC_NO_THREADSUPPORT
    if (LoadState <= LS_LoadingFrames && LoadingFrame <= frameArg)
    {
        GMutex::Locker lockVar(&FrameUpdateMutex);
        while (LoadState <= LS_LoadingFrames && LoadingFrame <= frameArg)
            FrameUpdated.Wait(&FrameUpdateMutex);
    }
#else
    GUNUSED(frameArg);
#endif
}

// FUNCTION: 0x00917380
void GFxMovieDataDef::LoadTaskData::SetMetadata(UByte *dataArg, UInt sizeArg)
{

    GASSERT(pMetadata == 0);
    if ((pMetadata = (UByte *)GALLOC(sizeArg)) != 0)
    {
        MetadataSize = sizeArg;
        memcpy(pMetadata, dataArg, sizeArg);
    }
}

// FUNCTION: 0x009173B0
GFxMovieDefImpl *GFxMovieDefImpl::BindTaskData::GetMovieDefImplAddRef()
{
    GLock::Locker lockVar(&ImportSourceLock);
    if (pDefImpl_Unsafe && pDefImpl_Unsafe->AddRef_NotZero())
        return pDefImpl_Unsafe;
    return 0;
}

// FUNCTION: 0x009173F0
void GFxMovieDefImpl::BindTaskData::SetBindState(UInt newStateArg)
{
#ifndef GFC_NO_THREADSUPPORT
    GMutex::Locker lockVar(&BindStateMutex);
    BindState = newStateArg;
    BindStateUpdated.NotifyAll();
#else
    BindState = newStateArg;
#endif
}

// FUNCTION: 0x00917420
bool GFxMovieDefImpl::BindTaskData::WaitForBindStateFlags(UInt flagsArg)
{

#ifndef GFC_NO_THREADSUPPORT

    GMutex::Locker lockVar(&BindStateMutex);

    while ((GetBindStateType() < BS_Canceled) && !(GetBindState() & flagsArg))
    {
        BindStateUpdated.Wait(&BindStateMutex);
    }
#endif

    return (GetBindState() & flagsArg) != 0;
}

// FUNCTION: 0x00917490 GFxLogBase<GFxLog>::LogWarning

// FUNCTION: 0x009174D0 std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::operator=

// FUNCTION: 0x00917520 std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::operator=

// FUNCTION: 0x00917570 GFxURLBuilder::LocationInfo::LocationInfo

// FUNCTION: 0x009175B0 GFxCharPosInfo::GFxCharPosInfo

// FUNCTION: 0x00917640
void *GFxDataAllocator::OverflowAlloc(size_t size)
{
    if (size > BlockSize / 2)
        return AllocIndividual(size);
    if (size > BytesLeft)
    {
        Block *block = static_cast<Block *>(GMemory::Alloc(BlockSize + sizeof(Block)));
        if (!block)
            return 0;
        block->pNext = pAllocations;
        pAllocations = block;
        pCurrent = reinterpret_cast<UByte *>(block + 1);
        BytesLeft = BlockSize;
    }
    UByte *result = pCurrent;
    BytesLeft -= size;
    pCurrent += size;
    return result;
}

// FUNCTION: 0x009176A0
GFxMovieDataDef::~GFxMovieDataDef()
{
    pData->OnMovieDataDefRelease();
}

// FUNCTION: 0x009176E0 GFxMovieDataDef::GetResourceTypeCode

// FUNCTION: 0x009176F0 GFxMovieDataDef::GetVersion

// FUNCTION: 0x00917700 GFxMovieDataDef::GetLoadingFrame

// FUNCTION: 0x00917710 GFxMovieDataDef::GetSWFFlags

static GFxMovieDataDefFileKeyInterface GFxMovieDataDefFileKeyInterface_Instance;

GFxResourceKey GFxMovieDataDef::CreateMovieFileKey(const char *filenameArg, SInt64 modifyTimeArg,
                                                   GFxFileOpener *fileOpenerArg, GFxImageCreator *imageCreatorArg,
                                                   GFxPreprocessParams *preprocessParamsArg)
{
    GPtr<GFxMovieDataDefFileKeyData> dataVar = *new GFxMovieDataDefFileKeyData(
        filenameArg, modifyTimeArg, fileOpenerArg, imageCreatorArg, preprocessParamsArg);

    return GFxResourceKey(&GFxMovieDataDefFileKeyInterface_Instance, (GFxResourceKey::KeyHandle)dataVar.GetPtr());
}

// FUNCTION: 0x00917720 GFxMovieDataDef::GetFrameCount

// FUNCTION: 0x00917730
UInt GFxMovieDataDef::LoadTaskData::GetMetadata(char *buffArg, UInt buffSizeArg) const
{
    if (!buffArg)
        return MetadataSize;
    buffSizeArg = GTL::gmin<UInt>(buffSizeArg, MetadataSize);
    if (pMetadata)
        memcpy(buffArg, pMetadata, buffSizeArg);
    return buffSizeArg;
}

// FUNCTION: 0x00917760
void GFxMovieDataDef::LoadTaskData::SetLoadingPlaylistFrame(const Frame &frameArg)
{

    GLock::Locker lockVar(&PlaylistLock);
    GASSERT(Playlist[LoadingFrame].TagCount == 0);
    Playlist[LoadingFrame] = frameArg;
}

// FUNCTION: 0x009177A0
void GFxMovieDataDef::LoadTaskData::SetLoadingInitActionFrame(const Frame &frameArg)
{
    GLock::Locker lockVar(&PlaylistLock);
    GASSERT(InitActionList[LoadingFrame].TagCount == 0);
    InitActionList[LoadingFrame] = frameArg;
    ++InitActionsCnt;
}

// FUNCTION: 0x009177E0
const GFxTimelineDef::Frame GFxMovieDataDef::LoadTaskData::GetPlaylist(int frameNumberArg) const
{
    if (LoadState >= LS_LoadFinished)
        return Playlist[frameNumberArg];

    GLock::Locker lockVar(&PlaylistLock);
    return Playlist[frameNumberArg];
}

// FUNCTION: 0x00917850
bool GFxMovieDataDef::LoadTaskData::GetInitActions(Frame *frameArg, int frameNumberArg) const
{
    GLock::Locker lockVar(&PlaylistLock);

    if (((UInt)frameNumberArg) >= InitActionList.size())
        return false;
    *frameArg = InitActionList[frameNumberArg];
    return true;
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

static GFxMovieDefImplKeyInterface GFxMovieDefImplKeyInterface_Instance;

GFxResourceKey GFxMovieDefImpl::CreateMovieKey(GFxMovieDataDef *dataDefArg, GFxMovieDefBindStates *bindStatesArg)
{
    GPtr<GFxMovieDefImplKey> keyVar = *new GFxMovieDefImplKey(dataDefArg, bindStatesArg);

    return GFxResourceKey(&GFxMovieDefImplKeyInterface_Instance, (GFxResourceKey::KeyHandle)keyVar.GetPtr());
}

// FUNCTION: 0x009178B0
UInt GFxMovieDataDef::LoadTaskData::GetInitActionListSize() const
{
    GLock::Locker lockVar(&PlaylistLock);
    return (UInt)InitActionList.size();
}

// FUNCTION: 0x009178E0 GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData

// FUNCTION: 0x009179B0 GFxMovieDataDefFileKeyData::~GFxMovieDataDefFileKeyData

// FUNCTION: 0x00917A10 GFxMovieDataDefFileKeyInterface::GetFileURL

// FUNCTION: 0x00917A20 GFxMovieDataDefFileKeyData::operator==

// FUNCTION: 0x00917A80 GFxMovieDataDefFileKeyInterface::GetHashCode

// FUNCTION: 0x00917AC0 GFxMovieDataDefFileKeyInterface::KeyEquals

// FUNCTION: 0x00917AE0 GFxMovieDataDef::CreateMovieFileKey

void GFxMovieDataDef::LoadTaskData::InitEmptyMovieDef()
{
    GASSERT(LoadState == LS_Uninitialized);

    GASSERT(Header.FrameCount == 1);

    {

        GLock::Locker lockVar(&PlaylistLock);
        Playlist.resize(Header.FrameCount);
        InitActionList.resize(Header.FrameCount);
        InitActionsCnt = 0;
    }

    UpdateLoadState(Header.FrameCount, LS_LoadFinished);
}

// FUNCTION: 0x00917B60
GFxMovieBindProcess::GFxMovieBindProcess(GFxLoadStates *lsArg, GFxMovieDefImpl *defImplArg,
                                         GFxLoaderImpl::LoadStackItem *loadStackArg)
    : GFxLoaderTask(lsArg, Id_MovieBind), pFrameBindData(0), GlyphTextureIdGen(GFxResourceId::IdType_DynFontImage),
      pBindData(defImplArg->pBindData), pLoadStack(loadStackArg)
{

    pDataDef = pBindData->GetDataDef();
    Stripped = ((pDataDef->GetSWFFlags() & GFxMovieInfo::SWF_Stripped) != 0);
}

// FUNCTION: 0x00917BD0 GFxMovieBindProcess::OnAbandon

// FUNCTION: 0x00917C00
GFxMovieBindProcess::~GFxMovieBindProcess()
{
    if (pBindData)
    {
        if (pBindData->GetBindState() == GFxMovieDefImpl::BS_InProgress)
            pBindData->SetBindState(GFxMovieDefImpl::BS_Canceled);
        pBindData = 0;
    }
}

// FUNCTION: 0x00917C60
void GFxMovieBindProcess::FinishBinding()
{
    pBindData->ResourceBinding.Freeze();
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

// A movie instance: a new root with this definition's sprite as level 0.
// FUNCTION: 0x00917C70
GFxMovieView *GFxMovieDefImpl::CreateInstance(bool initFirstFrame)
{
    GFxMovieRoot *proot = new GFxMovieRoot;
    if (!proot)
        return 0;
    GPtr<GFxSprite> prootMovie = *new GFxSprite(GetDataDef(), this, proot, 0, GFxResourceId());
    if (!prootMovie)
    {
        proot->Release();
        return 0;
    }
    prootMovie->SetLevel(0);
    proot->SetLevelMovie(0, prootMovie);
    proot->InitExtensions();
    if (initFirstFrame)
        proot->Advance(0.0f, 0);
    return proot;
}

bool GFxMovieDataDef::LoadTaskData::GetLabeledFrame(const char *labelArg, UInt *frameNumberArg,
                                                    bool translateNumbersArg)
{
    if (LoadState >= LS_LoadFinished)
        return TranslateFrameString(NamedFrames, labelArg, frameNumberArg, translateNumbersArg);

    GLock::Locker lockVar(&PlaylistLock);
    return TranslateFrameString(NamedFrames, labelArg, frameNumberArg, translateNumbersArg);
}

// FUNCTION: 0x00917D40
void GFxMovieDefImpl::BindTaskData::OnMovieDefRelease()
{

    ResourceBinding.SetOwnerDefImpl(0);
    {
        GLock::Locker lockVar(&ImportSourceLock);
        pDefImpl_Unsafe = 0;
    }

    if (GetBindStateType() <= BS_InProgress)
        BindingCanceled = true;

    pDataDef->pData->NotifyFrameUpdated();
}

// FUNCTION: 0x00917DA0
GFxMovieDefImpl *GFxMovieDefImpl::BindTaskData::GetImportSourceMovie(UInt importIndexArg)
{

    GLock::Locker locVar(&ImportSourceLock);
    if (importIndexArg >= ImportSourceMovies.size())
        return 0;
    return ImportSourceMovies[importIndexArg];
}

// FUNCTION: 0x00917DE0 GFxMovieDefBindStates::GetHashCode

// FUNCTION: 0x00917E00 GFxMovieDefBindStates::operator==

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

// FUNCTION: 0x00917E60 GFxMovieDefImplKeyInterface::GetHashCode

// FUNCTION: 0x00917E80 GFxMovieDefImplKeyInterface::KeyEquals

// FUNCTION: 0x00917EC0 GFxMovieDefImpl::CreateMovieKey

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

// FUNCTION: 0x00917FB0 std::ghash_set<GFxResourceId,GFxResourceHandle>::const_iterator::operator++

// FUNCTION: 0x00918000 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::const_iterator::operator==

// FUNCTION: 0x00918060 GFxLogBase<GFxStream>::LogWarning

// FUNCTION: 0x00918090 std::ghash_set<GFxString,GFxString::NoCaseHashFunctor,GFxString::NoCaseHashFunctor,std::ghashset_cached_entry<GFxString,GFxString::NoCaseHashFunctor> >::find_index_core<GFxString>

// FUNCTION: 0x00918110 std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>

// FUNCTION: 0x00918190 GFxResourceHandle::GetResource

// FUNCTION: 0x009181E0 GFxResourceHandle::GetResourceAndBinding

// FUNCTION: 0x00918150 std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>,std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>::node_hashf>::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>,std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>::node_hashf>

// FUNCTION: 0x00918240 GFxMovieDataDef::GetPlaylist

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

// FUNCTION: 0x00918260 GFxMovieDataDef::GetInitActions

// FUNCTION: 0x00918270 GFxLoadProcess::ReportProgress

// FUNCTION: 0x00918300 GFxMovieDataDef::`scalar deleting destructor'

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

// FUNCTION: 0x00918320
GRectF GFxShapeCharacterDef::GetRectBoundsLocal() const
{
    GRectF bounds;
    shape.vf01_00948970(&bounds);
    return bounds;
}

// FUNCTION: 0x00918370
GRectF GFxConstShapeCharacterDef::GetBoundsLocal() const
{
    return shape.Bound;
}

// FUNCTION: 0x00918390 GFxMovieHeaderData::operator=

GFxFontResource *GFxMovieDefImpl::GetFontResource(const char *fontNameArg, UInt styleFlagsArg)
{
    GFxMovieDataDef *dataDefVar = GetDataDef();

    GFxFontDataUseNode *fontVar = dataDefVar->GetFirstFont();

    for (; fontVar != 0; fontVar = fontVar->pNext)
    {
        if (fontVar->pFontData->MatchFont(fontNameArg, styleFlagsArg))
        {

            GFxResourceBindData rbdVar;
            pBindData->ResourceBinding.GetResourceData(&rbdVar, fontVar->BindIndex);
            if (rbdVar.pResource)
            {
                GASSERT(rbdVar.pResource->GetResourceType() == GFxResource::RT_Font);
            }
            return (GFxFontResource *)rbdVar.pResource.GetPtr();
        }
    }

    GFxImportData *importVar = dataDefVar->GetFirstImport();

    for (; importVar != 0; importVar = importVar->pNext)
    {
        for (UInt jVar = 0; jVar < importVar->Imports.size(); jVar++)
        {

            GFxResourceHandle rhVar;
            if (dataDefVar->GetResourceHandle(&rhVar, GFxResourceId(importVar->Imports[jVar].CharacterId)))
            {
                GFxResource *resVar = rhVar.GetResource(&pBindData->ResourceBinding);

                if (resVar && (resVar->GetResourceType() == GFxResource::RT_Font))
                {
                    GFxFontResource *fontResVar = (GFxFontResource *)resVar;
                    if (fontResVar->GetFont()->MatchFontFlags(styleFlagsArg))
                    {

                        if (!importVar->Imports[jVar].SymbolName.CompareNoCase(fontNameArg) ||
                            !GFxString::CompareNoCase(fontResVar->GetName(), fontNameArg))
                        {

                            return fontResVar;
                        }
                    }
                }
            }
        }
    }

    GFxResource *resVar = GetResource(fontNameArg);
    if (resVar && (resVar->GetResourceType() == GFxResource::RT_Font))
    {
        GFxFontResource *fontResVar = (GFxFontResource *)resVar;
        if (fontResVar->GetFont()->MatchFontFlags(styleFlagsArg))
        {

            return fontResVar;
        }
    }
    return 0;
}

void GFxMovieDefImpl::BindTaskData::AddResourceImportMovie(GFxMovieDefImpl *defImplArg)
{
    ResourceImports.push_back(defImplArg);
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

template void GFxMovieDefImplPtrArrayBase::operator=(const GFxMovieDefImplPtrArrayBase &);

template void MovieResourceSet::const_iterator::operator++();

template ptrdiff_t MovieResourceSet::find_index_core<GFxResourceId>(const GFxResourceId &, size_t) const;

template ptrdiff_t MovieExportTable::container::find_index_core<GFxResourceId>(const GFxResourceId &, size_t) const;

template ptrdiff_t MovieExportTable::container::find_index_alt<GFxResourceId>(const GFxResourceId &) const;

template void MovieResourceSet::set_raw_capacity(size_t);

template void MovieExportTable::container::set_raw_capacity(size_t);

template void MovieResourceSet::add<MovieResourceNode>(const MovieResourceNode &, size_t);

template void MovieResourceSet::add<MovieResourceNode::node_ref>(const MovieResourceNode::node_ref &, size_t);

template void MovieExportTable::container::add<MovieExportNode>(const MovieExportNode &, size_t);

template void MovieExportTable::container::add<MovieExportNode::node_ref>(const MovieExportNode::node_ref &, size_t);

template void MovieExportTable::container::set<MovieExportNode::node_ref>(const MovieExportNode::node_ref &);

// FUNCTION: 0x00918430
GFxMovieDefImpl::~GFxMovieDefImpl()
{
    pBindData->OnMovieDefRelease();
}

// FUNCTION: 0x009184A0 GFxMovieDefImpl::GetResourceTypeCode

// FUNCTION: 0x009184C0 GFxMovieDefImpl::GetFrameCount

// FUNCTION: 0x009184D0 GFxMovieDefImpl::GetFrameRate

// FUNCTION: 0x009184E0 GFxMovieDefImpl::GetWidth

// FUNCTION: 0x00918520 GFxMovieDefImpl::GetHeight

// FUNCTION: 0x00918570 GFxMovieDefImpl::GetVersion

// FUNCTION: 0x00918580 GFxMovieDefImpl::GetSWFFlags

// FUNCTION: 0x00918590 GFxMovieDefImpl::GetFileURL

// FUNCTION: 0x009185A0 GFxMovieDefImpl::WaitForLoadFinish

// FUNCTION: 0x009185B0 GFxMovieDefImpl::WaitForFrame

// FUNCTION: 0x009185C0 GFxMovieDefImpl::GetExporterInfo

// FUNCTION: 0x009185F0 GFxMovieDefImpl::GetFileAttributesA

// FUNCTION: 0x00918600 GFxMovieDefImpl::GetFrameRect

// FUNCTION: 0x00918660 GFxMovieDefImpl::GetLoadingFrame

// FUNCTION: 0x00918670 GFxMovieDefImpl::GetMetadata

// FUNCTION: 0x00918680 GFxMovieDefImpl::GetKey

// FUNCTION: 0x00918700
void GFxInitImportActions::Execute(GFxSprite *mArg)
{

    ExecuteInContext(mArg, mArg->GetResourceMovieDef(), 0);
}

// FUNCTION: 0x00918730 std::garray<GPtr<GFxMovieDefImpl> >::resize_impl

// FUNCTION: 0x00918800 std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf>

// FUNCTION: 0x00918840 std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf>

// FUNCTION: 0x00918890 std::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf>

// FUNCTION: 0x009188C0 std::ghashset_entry<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf>

// FUNCTION: 0x009188F0 std::ghash_set<GFxResourceId,GFxResourceHandle>::find_index_core

// FUNCTION: 0x00918960 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::find_index_core<GFxString::NoCaseKey>

// FUNCTION: 0x00918A20 std::ghash_set<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf> >::find_index_core<GFxString::NoCaseKey>

// FUNCTION: 0x00918AE0
void GFxMovieDataDef::LoadTaskData::BeginSWFLoading(const GFxMovieHeaderData &headerArg)
{
    Header = headerArg;
    UpdateLoadState(LoadingFrame, LS_LoadingFrames);
}

// FUNCTION: 0x00918B10
GFxFontData *GFxMovieDataDef::LoadTaskData::GetFontData(GFxResourceId ridArg)
{
    GFxFontDataUseNode *fontsVar = GetFirstFont();

    while (fontsVar)
    {
        if (fontsVar->Id == ridArg)
            return static_cast<GFxFontData *>(fontsVar->pFontData.GetPtr());
        fontsVar = fontsVar->pNext;
    }
    return 0;
}

// FUNCTION: 0x00918B40 GFxMovieDefImpl::`scalar deleting destructor'

// FUNCTION: 0x00918B60
void GFxMovieDefImpl::BindTaskData::UpdateBindingFrame(UInt frameArg, UInt32 bytesLoadedArg)
{

    BytesLoaded = bytesLoadedArg;
    GAtomicOps<UInt>::Store_Release(&BindingFrame, frameArg);
}

// FUNCTION: 0x00918B90 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>>::clear

// FUNCTION: 0x00918BE0 std::ghash_set::clear

// FUNCTION: 0x00918C50 std::ghash_set<GFxResourceId,GFxString>::find_index_core

// FUNCTION: 0x00918CF0 GFxMovieDataDef::LoadTaskData::InitEmptyMovieDef

// FUNCTION: 0x00918D40
bool GFxMovieDataDef::LoadTaskData::FinishLoadingFrame(GFxLoadProcess *lpArg, bool finishedArg)
{
    lpArg->CommitFrameTags();

    bool successVar = true;

    GFxFrameBindData *fdataVar = lpArg->CreateFrameBindData();
    if (fdataVar)
    {

        fdataVar->Frame = LoadingFrame;
        fdataVar->BytesLoaded = lpArg->GetStream()->Tell() - lpArg->GetProcessInfo().FileStartPos;
    }

#ifndef GFC_NO_THREADSUPPORT
    GMutex::Locker lockVar(&FrameUpdateMutex);
#endif

    if (fdataVar)
    {

        if (!BindData.pFrameData)
            BindData.pFrameData = fdataVar;
        else
            BindData.pFrameDataLast->pNextFrame = fdataVar;
        BindData.pFrameDataLast = fdataVar;

        LoadingFrame++;
        if (finishedArg)
            LoadState = LS_LoadFinished;
    }
    else
    {
        LoadState = LS_LoadError;
        successVar = false;
    }

#ifndef GFC_NO_THREADSUPPORT

    if (finishedArg || !successVar)
        FrameUpdated.NotifyAll();
#endif

    return successVar;
}

// FUNCTION: 0x00918E10 std::garray_base::operator=

// FUNCTION: 0x00918E70 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::clear

// FUNCTION: 0x00918EF0 std::ghash_set<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf> >::clear

// FUNCTION: 0x00918F60 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::find_alt<GFxString::NoCaseKey>

// FUNCTION: 0x00918FC0 std::ghash_set<GFxResourceId,GFxString>::find_index_alt

// FUNCTION: 0x00919010 std::ghash_set<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf> >::find_alt<GFxString::NoCaseKey>

// FUNCTION: 0x00919070 std::ghash_set::set_raw_capacity

// FUNCTION: 0x009191D0 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::set_raw_capacity

// FUNCTION: 0x00919370 std::ghash_set::set_raw_capacity

// FUNCTION: 0x00919500 std::ghash_set<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf> >::set_raw_capacity

// FUNCTION: 0x00919680 std::ghash_set<GFxString,GFxString::NoCaseHashFunctor,GFxString::NoCaseHashFunctor,std::ghashset_cached_entry<GFxString,GFxString::NoCaseHashFunctor> >::set_raw_capacity

// FUNCTION: 0x009197F0 std::ghash_set<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf> >::set_raw_capacity

// FUNCTION: 0x00919970 std::ghash_set::add

// FUNCTION: 0x00919AA0
GFxMovieDefImpl::BindTaskData::BindTaskData(GFxMovieDataDef *dataDefArg, GFxMovieDefImpl *defImplArg, UInt loadFlagsArg,
                                            bool fullyLoadedArg)
    : pDataDef(dataDefArg), pDefImpl_Unsafe(defImplArg)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);

    ResourceBinding.SetOwnerDefImpl(defImplArg);

    LoadFlags = loadFlagsArg;

    BindingCanceled = 0;
    BindingFrame = 0;
    BytesLoaded = 0;
    BindState = BS_NotStarted;

    if (fullyLoadedArg)
    {
        BindingFrame = GetDataDef()->GetLoadingFrame();
        BytesLoaded = GetDataDef()->GetFileBytes();
    }
}

// FUNCTION: 0x00919B80
GFxMovieDefImpl::BindTaskData::~BindTaskData()
{
#ifndef GFC_NO_THREADSUPPORT

    GMutex::Locker lockVar(&BindStateMutex);
#endif

    ResourceBinding.Destroy();
}

// FUNCTION: 0x00919C10
void GFxMovieDefImpl::VisitResources(ResourceVisitor *visitorArg, UInt visitMaskArg)
{

    if (visitMaskArg &
        (GFxMovieDef::ResVisit_AllImages | GFxMovieDef::ResVisit_Fonts | GFxMovieDef::ResVisit_EditTextFields))
    {

        GFxMovieDataDef::LoadTaskData::ResourceLocker lockVar(GetDataDef()->pData);

        GFxMovieDataDef::ResourceHash &resourcesVar = GetDataDef()->pData->Resources;
        GFxMovieDataDef::ResourceHash::const_iterator ihashVar = resourcesVar.begin();

        for (; ihashVar != resourcesVar.end(); ++ihashVar)
        {
            GFxResource *resVar = ihashVar->second.GetResource(&pBindData->ResourceBinding);
            bool resourceMatchVar = 0;

            if (resVar)
            {
                GFxResource::ResourceUse useVar = resVar->GetResourceUse();

                switch (resVar->GetResourceType())
                {
                case GFxResource::RT_Image: {
                    if (useVar == GFxResource::Use_Bitmap)
                    {
                        if (visitMaskArg & GFxMovieDef::ResVisit_Bitmaps)
                            resourceMatchVar = 1;
                    }
                    else if (useVar == GFxResource::Use_Gradient)
                    {
                        if (visitMaskArg & GFxMovieDef::ResVisit_GradientImages)
                            resourceMatchVar = 1;
                    }
                }
                break;

                case GFxResource::RT_Font:
                    if (visitMaskArg & GFxMovieDef::ResVisit_Fonts)
                        resourceMatchVar = 1;
                    break;

                case GFxResource::RT_EditTextDef:
                    if (visitMaskArg & GFxMovieDef::ResVisit_EditTextFields)
                        resourceMatchVar = 1;
                    break;

                default:
                    break;
                }
            }

            if (resourceMatchVar)
            {

                const char *exportNameVar = 0;

                GFxStringHash<GFxResourceHandle> &exportsVar = GetDataDef()->pData->Exports;
                GFxStringHash<GFxResourceHandle>::iterator iexportVar = exportsVar.begin();

                while (iexportVar != exportsVar.end())
                {
                    if (iexportVar->second.Equals(ihashVar->second))
                    {
                        exportNameVar = iexportVar->first.ToCStr();
                        break;
                    }
                    ++iexportVar;
                }

                visitorArg->Visit(this, resVar, ihashVar->first, exportNameVar);
            }
        }
    }

    if (visitMaskArg & GFxMovieDef::ResVisit_NestedMovies)
    {

        GTL::garray<GPtr<GFxMovieDefImpl> > importsCopyVar;

        {
            GLock::Locker locVar(&pBindData->ImportSourceLock);
            importsCopyVar = pBindData->ImportSourceMovies;
        }

        for (UPInt iVar = 0, nVar = importsCopyVar.size(); iVar < nVar; ++iVar)
        {
            if (importsCopyVar[iVar])
                importsCopyVar[iVar]->VisitResources(visitorArg, visitMaskArg);
        }
    }
}

// FUNCTION: 0x00919F30 GFxStringHash<GFxResourceHandle>::get_CaseInsensitive

// FUNCTION: 0x00919FA0 GFxStringHash<unsigned int>::get_CaseInsensitive

// FUNCTION: 0x0091A010 std::ghash_set::add

// FUNCTION: 0x0091A170 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor> >

// FUNCTION: 0x0091A2D0 std::ghash_set::add

// FUNCTION: 0x0091A470 std::ghash_set<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor> >

// FUNCTION: 0x0091A5F0 std::ghash_set<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor> >

// FUNCTION: 0x0091A770 GFxMovieDataDef::TranslateFrameString

// FUNCTION: 0x0091A880
bool GFxMovieDataDef::LoadTaskData::GetResourceHandle(GFxResourceHandle *handleArg, GFxResourceId ridArg) const
{
    ResourceLocker lockVar(this);

    ResourceHash::const_iterator irVar = Resources.find(ridArg);
    if (irVar != Resources.end())
    {
        *handleArg = irVar->second;
        return 1;
    }
    return 0;
}

// FUNCTION: 0x0091A950 GFxMovieDataDef::LoadTaskData::GetLabeledFrame

// FUNCTION: 0x0091A9C0
GFxMovieDefImpl::GFxMovieDefImpl(GFxMovieDataDef *dataDefArg, GFxMovieDefBindStates *statesArg,
                                 GFxLoaderImpl *loaderImplArg, UInt loadConstantFlagsArg,
                                 GFxSharedStateImpl *delegateStateArg, bool fullyLoadedArg)
{

    pBindData = *new BindTaskData(dataDefArg, this, loadConstantFlagsArg, fullyLoadedArg);

    pLoaderImpl = loaderImplArg;

    GASSERT(statesArg);
    pBindStates = statesArg;

    pSharedState = *new GFxSharedStateImpl(delegateStateArg);
}

// FUNCTION: 0x0091AB00
bool GFxMovieDefImpl::GetExportedResource(GFxResourceBindData *dataArg, const GFxString &symbolArg)
{

    GFxResourceHandle hresVar;
    bool exportFoundVar = 0;

    {
        GFxMovieDataDef::LoadTaskData::ResourceLocker lockVar(GetDataDef()->pData);
        exportFoundVar = GetDataDef()->pData->Exports.get_CaseInsensitive(symbolArg, &hresVar);
    }

    if (exportFoundVar)
    {

        if (hresVar.IsIndex())
        {
            pBindData->ResourceBinding.GetResourceData(dataArg, hresVar.GetBindIndex());
        }
        else
        {
            dataArg->pBinding = &pBindData->ResourceBinding;
            dataArg->pResource = hresVar.GetResource(&pBindData->ResourceBinding);
        }
        return (dataArg->pResource.GetPtr() != 0);
    }

    else
    {

        GTL::garray<GPtr<GFxMovieDefImpl> > importsCopyVar;

        {
            GLock::Locker locVar(&pBindData->ImportSourceLock);
            importsCopyVar = pBindData->ImportSourceMovies;
        }

        for (UInt iVar = 0; iVar < importsCopyVar.size(); iVar++)
        {
            GFxMovieDefImpl *defVar = importsCopyVar[iVar].GetPtr();
            if (defVar && defVar->GetExportedResource(dataArg, symbolArg))
                return 1;
        }
    }

    return 0;
}

// FUNCTION: 0x0091ACB0
const GFxString *GFxMovieDefImpl::GetNameOfExportedResource(GFxResourceId ridArg) const
{
    GFxMovieDataDef::LoadTaskData::ResourceLocker lockVar(GetDataDef()->pData);
    return GetDataDef()->pData->InvExports.get(ridArg);
}

// FUNCTION: 0x0091AD20
GFxResource *GFxMovieDefImpl::GetResource(const char *exportNameArg) const
{
    if (!exportNameArg)
        return 0;

    GFxString strVar(exportNameArg);

    GFxMovieDataDef::LoadTaskData::ResourceLocker lockVar(GetDataDef()->pData);

    GFxStringHash<GFxResourceHandle> &exportsVar = GetDataDef()->pData->Exports;
    GFxStringHash<GFxResourceHandle>::const_iterator iexportVar = exportsVar.find_CaseInsensitive(strVar);
    if (iexportVar == exportsVar.end())
        return 0;

    GFxResource *resVar = iexportVar->second.GetResource(&pBindData->ResourceBinding);
    return resVar;
}

// FUNCTION: 0x0091AE40 std::ghash_set<GFxString,GFxString::NoCaseHashFunctor,GFxString::NoCaseHashFunctor,std::ghashset_cached_entry<GFxString,GFxString::NoCaseHashFunctor> >::add<GFxString>

// FUNCTION: 0x0091AF70 std::ghash_set::add

// FUNCTION: 0x0091B140 std::ghash_set<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_ref>

// FUNCTION: 0x0091B2F0 std::ghash_set<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,unsigned int,GFxString::NoCaseHashFunctor>::node_ref>

// FUNCTION: 0x0091B4B0 std::ghash_set<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_althashf,std::ghashset_entry<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_hashf> >::add<std::ghash_node<GFxString,bool,GFxString::NoCaseHashFunctor>::node_ref>

// FUNCTION: 0x0091B670 std::ghash_set<GFxString,GFxString::NoCaseHashFunctor,GFxString::NoCaseHashFunctor,std::ghashset_cached_entry<GFxString,GFxString::NoCaseHashFunctor> >::add<GFxString>

// FUNCTION: 0x0091B6A0 GFxMovieDataDef::GetLabeledFrame

// FUNCTION: 0x0091B6B0 GFxMovieDataDef::DefBindingData::~DefBindingData

// FUNCTION: 0x0091B780
GFxMovieDataDef::LoadTaskData::~LoadTaskData()
{

    ResourceLocker lockVar(this);

    UInt iVar;
    for (iVar = 0; iVar < Playlist.size(); iVar++)
        Playlist[iVar].DestroyTags();
    for (iVar = 0; iVar < InitActionList.size(); iVar++)
        InitActionList[iVar].DestroyTags();

    if (pPathAllocator)
        delete pPathAllocator;

    if (pMetadata)
    {
        GFREE(pMetadata);
        pMetadata = 0;
    }
}

// FUNCTION: 0x0091B9A0
bool GFxMovieDefImpl::BindTaskData::SetResourceBindData(GFxResourceId ridArg, GFxResourceBindData &bindDataArg,
                                                        const char *importSymbolNameArg)
{
    GFxResourceHandle rhVar;
    if (GetDataDef()->GetResourceHandle(&rhVar, ridArg))
    {
        GASSERT(rhVar.IsIndex());

        ResourceBinding.SetBindData(rhVar.GetBindIndex(), bindDataArg);

        return true;
    }

    GFC_DEBUG_WARNING1(1, "Internal import bind error: bind handle not found for resource '%s'", importSymbolNameArg);
    GUNUSED(importSymbolNameArg);

    return false;
}

// FUNCTION: 0x0091BA30
GFxCharacterCreateInfo GFxMovieDefImpl::GetCharacterCreateInfo(GFxResourceId ridArg)
{
    GFxResourceHandle rhVar;

    GFxCharacterCreateInfo ccinfoVar;
    ccinfoVar.pCharDef = 0;
    ccinfoVar.pBindDefImpl = 0;

    if (GetDataDef()->GetResourceHandle(&rhVar, ridArg))
    {
        GFxResourceBinding *bindingVar;
        GFxResource *resVar = rhVar.GetResourceAndBinding(&pBindData->ResourceBinding, &bindingVar);
        if (resVar)
        {
            if (resVar->GetResourceType() & GFxResource::RT_CharacterDef_Bit)
            {
                ccinfoVar.pBindDefImpl = bindingVar->GetOwnerDefImpl();
                ccinfoVar.pCharDef = (GFxCharacterDef *)resVar;
            }
        }
    }

    return ccinfoVar;
}

// FUNCTION: 0x0091BAD0 std::ghash_set::set

// FUNCTION: 0x0091BB70
void GFxMovieDataDef::LoadTaskData::AddResource(GFxResourceId ridArg, GFxResource *resArg)
{
    ResourceLocker lockVar(this);
    Resources.add(ridArg, GFxResourceHandle(resArg));
}

// FUNCTION: 0x0091BC00
GFxResourceHandle GFxMovieDataDef::LoadTaskData::AddNewResourceHandle(GFxResourceId ridArg)
{
    GFxResourceHandle rhVar(GFxResourceHandle::RH_Index, ResIndexCounter);
    ResIndexCounter++;

    ResourceLocker lockVar(this);
    Resources.add(ridArg, rhVar);
    return rhVar;
}

// FUNCTION: 0x0091BC80
void GFxMovieDefImpl::BindTaskData::ResolveImport(GFxImportData *importArg, GFxMovieDefImpl *defImplArg,
                                                  GFxLoadStates *lsArg, bool recursiveArg)
{
    bool importedVar = false;

    for (UInt iVar = 0; iVar < importArg->Imports.size(); iVar++)
    {
        GFxImportData::Symbol &symbolVar = importArg->Imports[iVar];

        GFxResourceBindData bindDataVar;

        if (!defImplArg->GetExportedResource(&bindDataVar, symbolVar.SymbolName))
        {
            if (lsArg->GetLog())
                lsArg->GetLog()->LogError("Import error: GFxResource '%s' is not exported from movie '%s'\n",
                                          symbolVar.SymbolName.ToCStr(), importArg->SourceUrl.ToCStr());
        }
        else
        {

            importedVar =
                SetResourceBindData(GFxResourceId(symbolVar.CharacterId), bindDataVar, symbolVar.SymbolName.ToCStr());
        }
    }

    if (importedVar)
    {
        if (!recursiveArg)
        {
            GLock::Locker locVar(&ImportSourceLock);
            ImportSourceMovies.push_back(defImplArg);
        }
    }

    if (recursiveArg)
        return;

    bool forceFontSubstitutionVar = 0;
    GFxString lowerURLVar = importArg->SourceUrl.ToLower();

    if (strstr(lowerURLVar.ToCStr(), "_glyphs") != 0)
    {
        forceFontSubstitutionVar = 1;

        lsArg->SubstituteFontMovieDefs.push_back(defImplArg);
    }

    GFxFontDataUseNode *fontVar = GetDataDef()->GetFirstFont();
    GFxFontDataUseNode *sourceFontVar = defImplArg->GetDataDef()->GetFirstFont();

    for (; fontVar != 0; fontVar = fontVar->pNext)
    {
        GFxFont *fontDataVar = fontVar->pFontData;

        if ((fontDataVar->GetGlyphShapeCount() == 0) || forceFontSubstitutionVar)
        {

            GFxFontDataUseNode *sfontVar = sourceFontVar;

            for (; sfontVar != 0; sfontVar = sfontVar->pNext)
            {
                GFxFont *sourceFontDataVar = sfontVar->pFontData;

                if (sourceFontDataVar->GetGlyphShapeCount() > 0)
                {
                    if (fontDataVar->MatchSubstituteFont(sourceFontDataVar))
                    {

                        GFxResourceBindData sourceBindDataVar;
                        defImplArg->pBindData->ResourceBinding.GetResourceData(&sourceBindDataVar, sfontVar->BindIndex);

                        if (sourceBindDataVar.pResource)
                        {
                            ResourceBinding.SetBindData(fontVar->BindIndex, sourceBindDataVar);
                        }

                        break;
                    }
                }
            }
        }
    }
}

// Creates font resources for the entries and appends an empty resource slot.
// From src/ThirdParty_Scaleform/0x0091BFE0_FUN_0091BFE0.cpp
// FUNCTION: 0x0091BFE0
bool GFxMovieDefImpl::BindTaskData::ResolveImportThroughFontLib(GFxImportData *pimport)
{
    for (UInt i = 0; i < pimport->Imports.size(); ++i)
    {
        GFxImportData::Symbol &symbol = pimport->Imports[i];
        GFxResourceBindData bindData;
        bindData.pBinding = &ResourceBinding;
        GPtr<GFxFontData> pfontData = *new GFxFontData(symbol.SymbolName.ToCStr(), 0);
        pfontData->SetNotResolvedFlag();
        bindData.pResource = *new GFxFontResource(pfontData, &ResourceBinding);
        SetResourceBindData(GFxResourceId(symbol.CharacterId), bindData, symbol.SymbolName.ToCStr());
    }
    GLock::Locker lock(&ImportSourceLock);
    ImportSourceMovies.push_back(GPtr<GFxMovieDefImpl>());
    return true;
}

// FUNCTION: 0x0091C110
GFxFontResource *GFxMovieDefImpl::GetFontResource(const char *fontName, UInt styleFlags, SearchInfo *psearchInfo)
{
    GFxMovieDataDef *dataDef = GetDataDef();

    GFxFontDataUseNode *pfont = dataDef->GetFirstFont();

    for (; pfont != 0; pfont = pfont->pNext)
    {
        if (pfont->pFontData->MatchFont(fontName, styleFlags))
        {
            GFxResourceBindData rbd;
            pBindData->ResourceBinding.GetResourceData(&rbd, pfont->BindIndex);
            GFxFontResource *pfontRes = (GFxFontResource *)rbd.pResource.GetPtr();
            if (psearchInfo)
            {
                GFxFont *pf = pfontRes->GetFont();
                if ((((UByte) ~(pf->GetFontFlags() >> 6)) & 1) == 0)
                {
                    psearchInfo->Status = SearchInfo::FoundInResourcesNeedFaux;
                }
                else if (!(styleFlags & GFxFont::FF_Style_Mask) || pf->HasVectorOrRasterGlyphs())
                {
                    psearchInfo->Status = SearchInfo::FoundInResources;
                }
                else
                {
                    psearchInfo->Status = SearchInfo::FoundInResourcesNoGlyphs;
                }
            }
            return pfontRes;
        }
    }

    GFxImportData *pimport = dataDef->GetFirstImport();

    for (; pimport != 0; pimport = pimport->pNext)
    {
        for (UInt j = 0; j < pimport->Imports.size(); j++)
        {
            if (psearchInfo)
            {
                psearchInfo->ImportSearchUrls.set(pimport->SourceUrl);
            }

            GFxResourceHandle rh;
            if (dataDef->GetResourceHandle(&rh, GFxResourceId(pimport->Imports[j].CharacterId)))
            {
                GFxResource *pres = rh.GetResource(&pBindData->ResourceBinding);

                if (pres && (pres->GetResourceType() == GFxResource::RT_Font))
                {
                    GFxFontResource *pfontRes = (GFxFontResource *)pres;
                    if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
                    {
                        if (!pimport->Imports[j].SymbolName.CompareNoCase(fontName) ||
                            !GFxString::CompareNoCase(pfontRes->GetName(), fontName))
                        {
                            if (psearchInfo)
                            {
                                if (pimport->SourceUrl.GetSize() >= 14 &&
                                    !GFxString::CompareNoCase(pimport->SourceUrl.ToCStr() +
                                                                  pimport->SourceUrl.GetSize() - 14,
                                                              "gfxfontlib.swf"))
                                {
                                    psearchInfo->Status = SearchInfo::FoundInImportsFontLib;
                                }
                                else
                                {
                                    psearchInfo->Status = SearchInfo::FoundInImports;
                                }
                                psearchInfo->ImportSearchName = pimport->SourceUrl;
                            }
                            return pfontRes;
                        }
                    }
                }
            }
        }
    }

    GFxResource *pres = GetResource(fontName);
    if (pres && (pres->GetResourceType() == GFxResource::RT_Font))
    {
        GFxFontResource *pfontRes = (GFxFontResource *)pres;
        if (pfontRes->GetFont()->MatchFontFlags(styleFlags))
        {
            if (psearchInfo)
            {
                psearchInfo->Status = SearchInfo::FoundInExports;
            }
            return pfontRes;
        }
    }
    if (psearchInfo)
    {
        psearchInfo->Status = SearchInfo::NotFound;
    }
    return 0;
}

// FUNCTION: 0x0091C570 GFxMovieDataDef::LoadTaskData::LoadTaskData

// FUNCTION: 0x0091C750
void GFxMovieDataDef::LoadTaskData::InitImageFileMovieDef(UInt fileLengthArg, GFxImageResource *imageResourceArg,
                                                          bool bilinearArg)
{
    GASSERT(LoadState == LS_Uninitialized);

    GASSERT(Header.FrameCount == 1);

    Header.FileLength = fileLengthArg;

    AddResource(GFxResourceId(CharId_ImageMovieDef_ImageResource), imageResourceArg);

    GPtr<GFxShapeCharacterDef> shapeDefVar = *new GFxShapeCharacterDef();
    shapeDefVar->SetToImage(imageResourceArg, bilinearArg);
    AddCharacter(GFxResourceId(CharId_ImageMovieDef_ShapeDef), shapeDefVar);

    {
        GLock::Locker lockVar(&PlaylistLock);
        Playlist.resize(Header.FrameCount);
        InitActionList.resize(Header.FrameCount);
        InitActionsCnt = 0;
        GASSERT(Playlist.size() == 1);

        void *tagMemVar = TagMemAllocator.AllocIndividual(sizeof(GFxPlaceObject2) + sizeof(GASExecuteTag *));
        if (tagMemVar)
        {
            GASExecuteTag **ptagArrayVar = (GASExecuteTag **)tagMemVar;
            GFxPlaceObject2 *tagVar = (GFxPlaceObject2 *)(ptagArrayVar + 1);
            GTL::gconstruct<GFxPlaceObject2>(tagVar);

            SInt depthVar = 1;
            GFxCharPosInfo osVar = GFxCharPosInfo(GFxResourceId(GFxCharacterDef::CharId_ImageMovieDef_ShapeDef),
                                                  depthVar, 0, GRenderer::Cxform(), 1, GRenderer::Matrix());
            tagVar->InitializeToAdd(osVar);

            GASSERT(Playlist.size() == 1);
            ptagArrayVar[0] = tagVar;
            Playlist[0].pTagPtrList = ptagArrayVar;
            Playlist[0].TagCount = 1;
        }
        else
        {

            GASSERT(0);
        }
    }

    UpdateLoadState(Header.FrameCount, LS_LoadFinished);
}

// FUNCTION: 0x0091C8D0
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
        }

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
                GPtr<GFxFontLib> fontLibVar = defImplVar->GetFontLib();
                if (fontLibVar)
                {
                    pBindData->ResolveImportThroughFontLib(importDataVar);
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

// FUNCTION: 0x0091D0D0 GFxStringHash<GFxResourceHandle>::set_CaseInsensitive

// FUNCTION: 0x0091D190 GFxStringHash<unsigned int>::set_CaseInsensitive

// FUNCTION: 0x0091D220 GFxStringHash<bool>::set_CaseInsensitive

// FUNCTION: 0x0091D2B0 GFxMovieBindProcess::Execute

// FUNCTION: 0x0091D2D0
GFxMovieDataDef::GFxMovieDataDef(const GFxResourceKey &creationKeyArg, MovieDataType mtypeArg, const char *urlArg)
    : ResourceKey(creationKeyArg), MovieType(mtypeArg)
{

    pData = *new LoadTaskData(this, urlArg);
}

// FUNCTION: 0x0091D370 GFxMovieDataDef::LoadTaskData::Read

// FUNCTION: 0x0091D5E0
void GFxMovieDataDef::LoadTaskData::AddFrameName(const char *nameArg, GFxLog *logArg)
{
    GUNUSED(logArg);
    GASSERT(LoadingFrame >= 0 && LoadingFrame < Header.FrameCount);

    GFxString nVar = nameArg;
    GLock::Locker lockVar(&PlaylistLock);
    NamedFrames.set_CaseInsensitive(nVar, LoadingFrame);
}

// FUNCTION: 0x0091D640
void GFxMovieDataDef::LoadTaskData::ExportResource(const GFxString &symbolArg, GFxResourceId ridArg,
                                                   const GFxResourceHandle &hresArg)
{
    ResourceLocker lockVar(this);

    Exports.set_CaseInsensitive(symbolArg, hresArg);
    InvExports.set(ridArg, symbolArg);
}

// FUNCTION: 0x0091D6B0
void GFxMovieDefImpl::VisitImportedMovies(GFxMovieDefImpl::ImportVisitor *visitorArg)
{

    GFxImportData *importDataVar = GetDataDef()->GetFirstImport();

    if (importDataVar)
    {

        GFxStringHash<bool> visitedVar;

        while (importDataVar)
        {
            GFxMovieDefImpl *indexedMovieVar = 0;

            {
                GLock::Locker locVar(&pBindData->ImportSourceLock);

                if (importDataVar->ImportIndex >= pBindData->ImportSourceMovies.size())
                {

                    GASSERT(0);
                    break;
                }

                indexedMovieVar = pBindData->ImportSourceMovies[importDataVar->ImportIndex];
            }

            if (visitedVar.find_CaseInsensitive(importDataVar->SourceUrl) == visitedVar.end())
            {

                if (indexedMovieVar)
                    visitorArg->Visit(this, indexedMovieVar, importDataVar->SourceUrl.ToCStr());
                visitedVar.set_CaseInsensitive(importDataVar->SourceUrl, true);
            }

            importDataVar = importDataVar->pNext;
        }
    }
}

// FUNCTION: 0x0097AD60 GFxMovieDataDefFileKeyInterface::GetKeyType
