// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxMovieDefKey.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFile.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxText.h"
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GFxFontManager.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxConstShapeCharacterDef.h"

typedef GTL::ghash_uncached<GFxResourceId, GFxResourceHandle, GFxResourceId::HashOp>::container MovieResourceSet;

typedef GTL::ghash_node<GFxResourceId, GFxResourceHandle, GFxResourceId::HashOp> MovieResourceNode;

typedef GTL::ghash<GFxResourceId, GFxString> MovieExportTable;

typedef GTL::ghash_node<GFxResourceId, GFxString, GTL::gfixed_size_hash<GFxResourceId> > MovieExportNode;

// FUNCTION: 0x009176A0
GFxMovieDataDef::~GFxMovieDataDef()
{
    pData->OnMovieDataDefRelease();
}

#pragma inline_depth(0)
const GFxTimelineDef::Frame EmitMoviePlaylist(const GFxMovieDataDef &movie, int frame)
{
    return movie.GFxMovieDataDef::GetPlaylist(frame);
}

#pragma inline_depth()
// FUNCTION: 0x009176E0 GFxMovieDataDef::GetResourceTypeCode

// FUNCTION: 0x009176F0 GFxMovieDataDef::GetVersion

// FUNCTION: 0x00917700 GFxMovieDataDef::GetLoadingFrame

// FUNCTION: 0x00917710 GFxMovieDataDef::GetSWFFlags

// FUNCTION: 0x00917720 GFxMovieDataDef::GetFrameCount

// FUNCTION: 0x009178E0 GFxMovieDataDefFileKeyData::GFxMovieDataDefFileKeyData

// FUNCTION: 0x009179B0 GFxMovieDataDefFileKeyData::~GFxMovieDataDefFileKeyData

// FUNCTION: 0x00917A10 GFxMovieDataDefFileKeyInterface::GetFileURL

// FUNCTION: 0x00917A20 GFxMovieDataDefFileKeyData::operator==

// FUNCTION: 0x00917A80 GFxMovieDataDefFileKeyInterface::GetHashCode

// FUNCTION: 0x00917AC0 GFxMovieDataDefFileKeyInterface::KeyEquals

// FUNCTION: 0x00917AE0 GFxMovieDataDef::CreateMovieFileKey

// FUNCTION: 0x00917DE0 GFxMovieDefBindStates::GetHashCode

// FUNCTION: 0x00917E00 GFxMovieDefBindStates::operator==

// FUNCTION: 0x00917E60 GFxMovieDefImplKeyInterface::GetHashCode

// FUNCTION: 0x00917E80 GFxMovieDefImplKeyInterface::KeyEquals

#define GFX_FONTLIB_IMPORT_KEY "gfxfontlib.swf"

inline __declspec(noinline) GFxDataAllocator::GFxDataAllocator()
{
    pAllocations = 0;
    pCurrent = 0;
    BytesLeft = 0;
}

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

// FUNCTION: 0x00917FB0 std::ghash_set<GFxResourceId,GFxResourceHandle>::const_iterator::operator++
template void MovieResourceSet::const_iterator::operator++();

static GFxMovieDataDefFileKeyInterface GFxMovieDataDefFileKeyInterface_Instance;

GFxResourceKey GFxMovieDataDef::CreateMovieFileKey(const char *filenameArg, SInt64 modifyTimeArg,
                                                   GFxFileOpener *fileOpenerArg, GFxImageCreator *imageCreatorArg,
                                                   GFxPreprocessParams *preprocessParamsArg)
{
    GPtr<GFxMovieDataDefFileKeyData> dataVar = *new GFxMovieDataDefFileKeyData(
        filenameArg, modifyTimeArg, fileOpenerArg, imageCreatorArg, preprocessParamsArg);

    return GFxResourceKey(&GFxMovieDataDefFileKeyInterface_Instance, (GFxResourceKey::KeyHandle)dataVar.GetPtr());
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

// FUNCTION: 0x00918150 std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>,std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>::node_hashf>::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>,std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>::node_hashf>

// FUNCTION: 0x00918240 GFxMovieDataDef::GetPlaylist

// FUNCTION: 0x00918260 GFxMovieDataDef::GetInitActions

// FUNCTION: 0x00918270 GFxLoadProcess::ReportProgress

// FUNCTION: 0x00918300 GFxMovieDataDef::`scalar deleting destructor'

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

// FUNCTION: 0x00918700
void GFxInitImportActions::Execute(GFxSprite *mArg)
{

    ExecuteInContext(mArg, mArg->GetResourceMovieDef(), 0);
}

// FUNCTION: 0x00918730 std::garray<GPtr<GFxMovieDefImpl> >::resize_impl

// FUNCTION: 0x009188F0 std::ghash_set<GFxResourceId,GFxResourceHandle>::find_index_core
template ptrdiff_t MovieResourceSet::find_index_core<GFxResourceId>(const GFxResourceId &, size_t) const;

// FUNCTION: 0x00918B90 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourceHandle,GFxResourceId::HashOp>>::clear

// FUNCTION: 0x00918C50 std::ghash_set<GFxResourceId,GFxString>::find_index_core
template ptrdiff_t MovieExportTable::container::find_index_core<GFxResourceId>(const GFxResourceId &, size_t) const;

// FUNCTION: 0x00918FC0 std::ghash_set<GFxResourceId,GFxString>::find_index_alt
template ptrdiff_t MovieExportTable::container::find_index_alt<GFxResourceId>(const GFxResourceId &) const;

// FUNCTION: 0x00919070 std::ghash_set::set_raw_capacity
template void MovieResourceSet::set_raw_capacity(size_t);

// FUNCTION: 0x00919370 std::ghash_set::set_raw_capacity
template void MovieExportTable::container::set_raw_capacity(size_t);

// FUNCTION: 0x00919970 std::ghash_set::add
template void MovieResourceSet::add<MovieResourceNode>(const MovieResourceNode &, size_t);

// FUNCTION: 0x0091A010 std::ghash_set::add
template void MovieResourceSet::add<MovieResourceNode::node_ref>(const MovieResourceNode::node_ref &, size_t);

// FUNCTION: 0x0091A2D0 std::ghash_set::add
template void MovieExportTable::container::add<MovieExportNode>(const MovieExportNode &, size_t);

// FUNCTION: 0x0091A770 GFxMovieDataDef::TranslateFrameString

// FUNCTION: 0x0091AF70 std::ghash_set::add
template void MovieExportTable::container::add<MovieExportNode::node_ref>(const MovieExportNode::node_ref &, size_t);

// FUNCTION: 0x0091B6A0 GFxMovieDataDef::GetLabeledFrame

// FUNCTION: 0x0091B6B0 GFxMovieDataDef::DefBindingData::~DefBindingData

// FUNCTION: 0x0091BAD0 std::ghash_set::set
template void MovieExportTable::container::set<MovieExportNode::node_ref>(const MovieExportNode::node_ref &);

// FUNCTION: 0x0091C570 GFxMovieDataDef::LoadTaskData::LoadTaskData

// FUNCTION: 0x0091D2D0
GFxMovieDataDef::GFxMovieDataDef(const GFxResourceKey &creationKeyArg, MovieDataType mtypeArg, const char *urlArg)
    : ResourceKey(creationKeyArg), MovieType(mtypeArg)
{

    pData = *new LoadTaskData(this, urlArg);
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

// FUNCTION: 0x0097AD60 GFxMovieDataDefFileKeyInterface::GetKeyType

// FUNCTION: 0x00918BE0 std::ghash_set::clear
