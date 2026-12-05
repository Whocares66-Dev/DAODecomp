// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"
#include "gfx/GFxFontManager.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxFontResource.h"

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

// The movie definition and its loading and binding tasks share an original
// translation unit.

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

void GFxMovieDefImpl::BindTaskData::AddResourceImportMovie(GFxMovieDefImpl *defImplArg)
{
    ResourceImports.push_back(defImplArg);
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

// FUNCTION: 0x009175B0 GFxCharPosInfo::GFxCharPosInfo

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

// FUNCTION: 0x009178B0
UInt GFxMovieDataDef::LoadTaskData::GetInitActionListSize() const
{
    GLock::Locker lockVar(&PlaylistLock);
    return (UInt)InitActionList.size();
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

// FUNCTION: 0x00918800 std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf>

// FUNCTION: 0x00918840 std::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf>::ghashset_entry<std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>,std::ghash_node<GFxString,GFxResourceHandle,GFxString::NoCaseHashFunctor>::node_hashf>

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

// From src/ThirdParty_Scaleform/0x00918E10_FUN_00918E10.cpp
// FUNCTION: 0x00918E10 std::garray_base::operator=
template void GFxMovieDefImplPtrArrayBase::operator=(const GFxMovieDefImplPtrArrayBase &);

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

bool GFxMovieDataDef::LoadTaskData::GetLabeledFrame(const char *labelArg, UInt *frameNumberArg,
                                                    bool translateNumbersArg)
{
    if (LoadState >= LS_LoadFinished)
        return TranslateFrameString(NamedFrames, labelArg, frameNumberArg, translateNumbersArg);

    GLock::Locker lockVar(&PlaylistLock);
    return TranslateFrameString(NamedFrames, labelArg, frameNumberArg, translateNumbersArg);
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

// FUNCTION: 0x0095DDA0 std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>::operator=

// FUNCTION: 0x00961670 std::ghashset_entry<std::ghash_node<GFxResourceId,GFxString,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxString,std::gfixed_size_hash<GFxResourceId> >::node_hashf>::get_cached_hash
