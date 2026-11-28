#ifndef INC_GFXMOVIEDEF_H
#define INC_GFXMOVIEDEF_H

#include "GTLTypes.h"

#include "GFxCharacterDef.h"
#include "GFxResourceHandle.h"
#include "GFxLoaderImpl.h"
#include "GFxFontResource.h"
#include "GFxFontLib.h"
#include "GFxStringHash.h"
#include "GFxActionTypes.h"
#include "GFxFilterDesc.h"

#include "GFxTaskManager.h"

class GFxMovieDataDef;
class GFxMovieDefImpl;
class GFxSpriteDef;
class GFxSprite;

class GFxImportInfo;
class GFxSwfEvent;

class GFxPlaceObject2;
class GFxRemoveObject2;
class GFxSetBackgroundColor;

class GFxMovieBindProcess;

class GFxLoadStates;
class GFxZlibSupport;

class GFxFontPackParams;

class GFxMovieRoot;
class GFxLoadQueueEntry;

class GJPEGInput;

class GFxImportData
{
  public:
    struct Symbol
    {
        GFxString SymbolName;
        int CharacterId;
        UInt BindIndex;
    };

    GTL::garray<Symbol> Imports;
    GFxString SourceUrl;
    UInt Frame;

    UInt ImportIndex;

    GAtomicPtr<GFxImportData> pNext;

    GFxImportData() : Frame(0), ImportIndex(0)
    {
    }

    GFxImportData(const char *sourceArg, UInt frameArg) : SourceUrl(sourceArg), Frame(frameArg), ImportIndex(0)
    {
    }

    void AddSymbol(const char *symbolNameArg, int characterIdArg, UInt bindIndexArg)
    {
        Symbol sVar;
        sVar.SymbolName = symbolNameArg;
        sVar.CharacterId = characterIdArg;
        sVar.BindIndex = bindIndexArg;
        Imports.push_back(sVar);
    }
};

struct GFxResourceDataNode
{

    GFxResourceData Data;
    UInt BindIndex;
    GAtomicPtr<GFxResourceDataNode> pNext;

    GFxResourceDataNode()
    {
    }
};

struct GFxFontDataUseNode
{
    GFxResourceId Id;

    GPtr<GFxFontData> pFontData;

    UInt BindIndex;

    GAtomicPtr<GFxFontDataUseNode> pNext;

    GFxFontDataUseNode() : BindIndex(0)
    {
    }
};

struct GFxFrameBindData
{

    UInt Frame;

    UInt BytesLoaded;

    UInt FontCount;
    UInt ImportCount;
    UInt ResourceCount;

    GFxImportData *pImportData;

    GFxFontDataUseNode *pFontData;

    GFxResourceDataNode *pResourceData;

    GAtomicPtr<GFxFrameBindData> pNextFrame;

    GFxFrameBindData()
        : Frame(0), BytesLoaded(0), FontCount(0), ImportCount(0), ResourceCount(0), pImportData(0), pFontData(0),
          pResourceData(0)
    {
    }
};

class GFxDataAllocator
{
    struct Block
    {
        Block *pNext;
    };

    enum AllocConstants
    {

        BlockSize = 8192 - sizeof(Block *) - 8
    };

    UByte *pCurrent;
    size_t BytesLeft;

    Block *pAllocations;

    void *OverflowAlloc(size_t bytes); // 0x00917640

  public:
    GFxDataAllocator(); // 0x009171E0
    ~GFxDataAllocator();

    inline void *Alloc(size_t bytesArg)
    {

        bytesArg = (bytesArg + (SYSTEMALIGNMENT - 1)) & ~(SYSTEMALIGNMENT - 1);

        if (bytesArg <= BytesLeft)
        {
            void *memVar = pCurrent;
            pCurrent += bytesArg;
            BytesLeft -= bytesArg;
            return memVar;
        }
        return OverflowAlloc(bytesArg);
    }

    void *AllocIndividual(size_t bytes); // 0x00917220
};

class GFxMovieDataDef : public GFxTimelineDef
{
  public:
    GFxResourceKey ResourceKey;

    enum MovieDataType
    {
        MT_Empty,
        MT_Flash,
        MT_Image
    };

    MovieDataType MovieType;

    struct DefBindingData
    {

        GAtomicPtr<GFxFrameBindData> pFrameData;
        GFxFrameBindData *pFrameDataLast;

        GAtomicPtr<GFxImportData> pImports;
        GFxImportData *pImportsLast;

        GAtomicPtr<GFxFontDataUseNode> pFonts;
        GFxFontDataUseNode *pFontsLast;

        GAtomicPtr<GFxResourceDataNode> pResourceNodes;
        GFxResourceDataNode *pResourceNodesLast;

        DefBindingData() : pFrameDataLast(0), pImportsLast(0), pFontsLast(0), pResourceNodesLast(0)
        {
        }

        ~DefBindingData();
    };

    enum MovieLoadState
    {
        LS_Uninitialized,
        LS_LoadingFrames,
        LS_LoadFinished,
        LS_LoadCanceled,
        LS_LoadError
    };

    class LoadTaskDataBase : public GRefCountBase<LoadTaskDataBase>
    {
      protected:
        GFxDataAllocator TagMemAllocator;

        class GFxPathAllocator *pPathAllocator;
    };

    typedef GTL::ghash_uncached<GFxResourceId, GFxResourceHandle, GFxResourceId::HashOp> ResourceHash;

    class LoadTaskData : public LoadTaskDataBase
    {
        friend class GFxMovieDataDef;
        friend class GFxLoadProcess;
        friend class GFxMovieDefImpl;
        friend class GFxMovieBindProcess;

        GFxString FileURL;

        GFxMovieHeaderData Header;

        UInt FileAttributes;

        UByte *pMetadata;
        UInt MetadataSize;

        MovieLoadState LoadState;

        UInt LoadingFrame;

        volatile bool LoadingCanceled;

        UInt TagCount;

#ifndef GFC_NO_THREADSUPPORT

        GMutex FrameUpdateMutex;
        GWaitCondition FrameUpdated;
#endif

        DefBindingData BindData;

        UInt ResIndexCounter;

        mutable GLock ResourceLock;

        ResourceHash Resources;

        GFxStringHash<GFxResourceHandle> Exports;

        GTL::ghash<GFxResourceId, GFxString> InvExports;

        mutable GLock PlaylistLock;

        GTL::garray<Frame> Playlist;
        GTL::garray<Frame> InitActionList;
        int InitActionsCnt;

        GFxStringHash<UInt> NamedFrames;

        GFxResourceId GradientIdGenerator;

      public:
        LoadTaskData(GFxMovieDataDef *pdataDef, const char *purl);
        ~LoadTaskData();

        void OnMovieDataDefRelease();

        void InitEmptyMovieDef();

        void InitImageFileMovieDef(UInt fileLength, GFxImageResource *pimageResource, bool bilinear = 1);

        GFxPathAllocator *GetPathAllocator()
        {
            return pPathAllocator;
        }

        const char *GetFileURL() const
        {
            return FileURL.ToCStr();
        }
        UInt GetVersion() const
        {
            return Header.Version;
        }
        const GFxExporterInfo *GetExporterInfo() const
        {
            return Header.ExporterInfo.GetExporterInfo();
        }

        void BeginSWFLoading(const GFxMovieHeaderData &header);

        void Read(GFxLoadProcess *plp, GFxMovieBindProcess *pbp = 0);

        bool FinishLoadingFrame(GFxLoadProcess *plp, bool finished = 0);

        void UpdateLoadState(UInt loadingFrame,
                             MovieLoadState loadState); // 0x00917260

        void NotifyFrameUpdated(); // 0x009172A0

        void WaitForLoadFinish();

        void WaitForFrame(UInt frame);

        UInt GetMetadata(char *pbuff, UInt buffSize) const;
        void SetMetadata(UByte *pdata, UInt size); // 0x00917380
        void SetFileAttributes(UInt attrsArg)
        {
            FileAttributes = attrsArg;
        }

        inline void *AllocTagMemory(size_t bytesArg)
        {
            return TagMemAllocator.Alloc(bytesArg);
        }

        template <class T> inline T *AllocMovieDefClass()
        {
            return GTL::gconstruct<T>(AllocTagMemory(sizeof(T)));
        }

        GFxResourceId GetNextGradientId()
        {
            return GradientIdGenerator.GenerateNextId();
        }

        GFxResourceHandle AddNewResourceHandle(GFxResourceId rid);

        void AddResource(GFxResourceId rid, GFxResource *pres);

        void AddCharacter(GFxResourceId ridArg, GFxCharacterDef *cArg)
        {
            cArg->SetId(ridArg);
            AddResource(ridArg, cArg);
        }

        void ExportResource(const GFxString &symbol, GFxResourceId rid,
                            const GFxResourceHandle &hres); // 0x0091D640

        bool GetResourceHandle(GFxResourceHandle *phandle, GFxResourceId rid) const;

        GFxFontData *GetFontData(GFxResourceId rid);

        GFxFrameBindData *GetFirstFrameBindData() const
        {
            return BindData.pFrameData;
        }
        GFxFontDataUseNode *GetFirstFont() const
        {
            return BindData.pFonts;
        }
        GFxImportData *GetFirstImport() const
        {
            return BindData.pImports;
        }

        virtual void AddFrameName(const char *name, GFxLog *plog);
        virtual void SetLoadingPlaylistFrame(const Frame &frame);
        virtual void SetLoadingInitActionFrame(const Frame &frame);

        bool GetLabeledFrame(const char *label, UInt *frameNumber, bool translateNumbers = 1);

        const Frame GetPlaylist(int frameNumber) const;
        bool GetInitActions(Frame *pframe, int frameNumber) const; // 0x00917850
        UInt GetInitActionListSize() const;
        inline bool HasInitActions() const
        {
            return InitActionsCnt > 0;
        }

        struct ResourceLocker
        {
            const LoadTaskData *pLoadData;

            ResourceLocker(const LoadTaskData *loadDataArg)
            {
                pLoadData = 0;
                if (loadDataArg->LoadState < LS_LoadFinished)
                {
                    pLoadData = loadDataArg;
                    pLoadData->ResourceLock.Lock();
                }
            }
            ~ResourceLocker()
            {
                if (pLoadData)
                    pLoadData->ResourceLock.Unlock();
            }
        };
    };

    GPtr<LoadTaskData> pData;

    GFxMovieDataDef(const GFxResourceKey &creationKey, MovieDataType mtype, const char *purl);
    ~GFxMovieDataDef();

    void InitEmptyMovieDef()
    {
        pData->InitEmptyMovieDef();
    }

    void InitImageFileMovieDef(UInt fileLengthArg, GFxImageResource *imageResourceArg, bool bilinearArg = 1)
    {
        pData->InitImageFileMovieDef(fileLengthArg, imageResourceArg, bilinearArg);
    }

    void WaitForLoadFinish() const
    {
        pData->WaitForLoadFinish();
    }

    void WaitForFrame(UInt frameArg) const
    {
        pData->WaitForFrame(frameArg);
    }

    Float GetFrameRate() const
    {
        return pData->Header.FPS;
    }
    const GRectF &GetFrameRectInTwips() const
    {
        return pData->Header.FrameRect;
    }
    GRectF GetFrameRect() const
    {
        return TwipsToPixels(pData->Header.FrameRect);
    }
    Float GetWidth() const
    {
        return ceilf(TwipsToPixels(pData->Header.FrameRect.Width()));
    }
    Float GetHeight() const
    {
        return ceilf(TwipsToPixels(pData->Header.FrameRect.Height()));
    }
    virtual UInt GetVersion() const
    {
        return pData->GetVersion();
    }
    virtual UInt GetLoadingFrame() const
    {
        return pData->LoadingFrame;
    }
    virtual UInt GetSWFFlags() const
    {
        return pData->Header.SWFFlags;
    }

    MovieLoadState GetLoadState() const
    {
        return pData->LoadState;
    }

    UInt32 GetFileBytes() const
    {
        return pData->Header.FileLength;
    }
    UInt GetTagCount() const
    {
        return pData->TagCount;
    }
    const char *GetFileURL() const
    {
        return pData->GetFileURL();
    }
    UInt GetFrameCount() const
    {
        return pData->Header.FrameCount;
    }

    const GFxExporterInfo *GetExporterInfo() const
    {
        return pData->GetExporterInfo();
    }
    void GetMovieInfo(GFxMovieInfo *infoArg) const
    {
        pData->Header.GetMovieInfo(infoArg);
    }

    UInt GetFileAttributes() const
    {
        return pData->FileAttributes;
    }
    UInt GetMetadata(char *buffArg, UInt buffSizeArg) const
    {
        return pData->GetMetadata(buffArg, buffSizeArg);
    }

    bool GetLabeledFrame(const char *labelArg, UInt *frameNumberArg, bool translateNumbersArg = 1)
    {
        return pData->GetLabeledFrame(labelArg, frameNumberArg, translateNumbersArg);
    }

    bool GetResourceHandle(GFxResourceHandle *handleArg, GFxResourceId ridArg) const
    {
        return pData->GetResourceHandle(handleArg, ridArg);
    }

    GFxFontDataUseNode *GetFirstFont() const
    {
        return pData->GetFirstFont();
    }
    GFxImportData *GetFirstImport() const
    {
        return pData->GetFirstImport();
    }

    static bool TranslateFrameString(const GFxStringHash<UInt> &namedFrames, const char *label, UInt *frameNumber,
                                     bool translateNumbers);

    virtual const Frame GetPlaylist(int frameArg) const
    {
        return pData->GetPlaylist(frameArg);
    }
    UInt GetInitActionListSize() const
    {
        return pData->GetInitActionListSize();
    }
    inline bool HasInitActions() const
    {
        return pData->HasInitActions();
    }
    virtual bool GetInitActions(Frame *frameArg, int framePtrArg) const
    {
        return pData->GetInitActions(frameArg, framePtrArg);
    }

    static GFxResourceKey CreateMovieFileKey(const char *pfilename, SInt64 modifyTime, GFxFileOpener *pfileOpener,
                                             GFxImageCreator *pimageCreator, GFxPreprocessParams *ppreprocessParams);

    virtual GFxResourceKey GetKey()
    {
        return ResourceKey;
    }
    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_MovieDataDef);
    }
};

class GFxMovieDefBindStates : public GRefCountBase<GFxMovieDefBindStates>
{
  public:
    GPtr<GFxFileOpener> pFileOpener;
    GPtr<GFxURLBuilder> pURLBulider;
    GPtr<GFxImageCreator> pImageCreator;
    GPtr<GFxImportVisitor> pImportVisitor;

    GPtr<GFxGradientParams> pGradientParams;
    GPtr<GFxFontPackParams> pFontPackParams;
    GPtr<GFxFontProvider> pFontProvider;
    GPtr<GFxFontLib> pFontLib;
    GPtr<GFxFontMap> pFontMap;
    GPtr<GFxPreprocessParams> pPreprocessParams;

    GFxMovieDefBindStates(GFxSharedState *sharedStateArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);

        GFxState *statesVar[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
        const static GFxState::StateType stateQuery[10] = {
            GFxState::State_FileOpener,      GFxState::State_URLBuilder,     GFxState::State_ImageCreator,
            GFxState::State_ImportVisitor,   GFxState::State_GradientParams, GFxState::State_FontPackParams,
            GFxState::State_FontProvider,    GFxState::State_FontLib,        GFxState::State_FontMap,
            GFxState::State_PreprocessParams};

        sharedStateArg->GetStatesAddRef(statesVar, stateQuery, 10);
        pFileOpener = *(GFxFileOpener *)statesVar[0];
        pURLBulider = *(GFxURLBuilder *)statesVar[1];
        pImageCreator = *(GFxImageCreator *)statesVar[2];
        pImportVisitor = *(GFxImportVisitor *)statesVar[3];
        pGradientParams = *(GFxGradientParams *)statesVar[4];
        pFontPackParams = *(GFxFontPackParams *)statesVar[5];
        pFontProvider = *(GFxFontProvider *)statesVar[6];
        pFontLib = *(GFxFontLib *)statesVar[7];
        pFontMap = *(GFxFontMap *)statesVar[8];
        pPreprocessParams = *(GFxPreprocessParams *)statesVar[9];
    }

    GFxMovieDefBindStates(GFxMovieDefBindStates *otherArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
        pFileOpener = otherArg->pFileOpener;
        pURLBulider = otherArg->pURLBulider;
        pImageCreator = otherArg->pImageCreator;
        pImportVisitor = otherArg->pImportVisitor;

        pFontPackParams = otherArg->pFontPackParams;
        pGradientParams = otherArg->pGradientParams;
        pFontProvider = otherArg->pFontProvider;
        pFontLib = otherArg->pFontLib;
        pFontMap = otherArg->pFontMap;
        pPreprocessParams = otherArg->pPreprocessParams;
    }

    size_t GetHashCode() const;
    bool operator==(GFxMovieDefBindStates &other) const;
    bool operator!=(GFxMovieDefBindStates &otherArg) const
    {
        return !operator==(otherArg);
    }
};

class GFxLoadStates : public GRefCountBase<GFxLoadStates>
{
  public:
    GPtr<GFxMovieDefBindStates> pBindStates;

    GPtr<GFxLog> pLog;
    GPtr<GFxParseControl> pParseControl;
    GPtr<GFxProgressHandler> pProgressHandler;
    GPtr<GFxTaskManager> pTaskManager;

    GPtr<GFxFontCacheManager> pFontCacheManager;

    GPtr<GFxRenderConfig> pRenderConfig;
    GPtr<GRefCountBaseImpl> unk2C;
    GPtr<GFxZlibSupport> pZlibSupport;
    GPtr<GRefCountBaseImpl> unk34;

    GPtr<GFxResourceWeakLib> pWeakResourceLib;

    GPtr<GFxLoaderImpl> pLoaderImpl;

    GFxString RelativePath;

    bool ThreadedLoading;

    GTL::garray<GPtr<GFxMovieDefImpl> > SubstituteFontMovieDefs;

    GFxLoadStates();
    ~GFxLoadStates();

    GFxLoadStates(GFxLoaderImpl *ploader, GFxSharedState *pstates = 0, GFxMovieDefBindStates *pbindStates = 0);

    GFxLoadStates *CloneForImport() const;

    GFxResourceWeakLib *GetLib() const
    {
        return pWeakResourceLib.GetPtr();
    }
    GFxMovieDefBindStates *GetBindStates() const
    {
        return pBindStates.GetPtr();
    }
    GFxLog *GetLog() const
    {
        return pLog;
    }
    GFxTaskManager *GetTaskManager() const
    {
        return pTaskManager;
    }
    GFxRenderConfig *GetRenderConfig() const
    {
        return pRenderConfig;
    }
    GFxZlibSupport *GetZlibSupport() const
    {
        return pZlibSupport;
    }
    GFxFontCacheManager *GetFontCacheManager() const
    {
        return pFontCacheManager;
    }
    GFxProgressHandler *GetProgressHandler() const
    {
        return pProgressHandler;
    }

    GFxFileOpener *GetFileOpener() const
    {
        return pBindStates->pFileOpener;
    }
    GFxFontPackParams *GetFontPackParams() const
    {
        return pBindStates->pFontPackParams;
    }
    GFxPreprocessParams *GetPreprocessParams() const
    {
        return pBindStates->pPreprocessParams;
    }

    void SetRelativePathForDataDef(GFxMovieDataDef *pdef);
    const GFxString &GetRelativePath() const
    {
        return RelativePath;
    }

    GFxImageCreator *GetLoadTimeImageCreator(UInt loadConstants) const;

    GFile *OpenFile(const char *pfilename, UInt loadConstants = GFxLoader::LoadAll);

    void BuildURL(GFxString *pdest, const GFxURLBuilder::LocationInfo &loc) const;

    bool SubmitBackgroundTask(GFxLoaderTask *ptask);

    bool IsThreadedLoading() const
    {
        return ThreadedLoading || pTaskManager;
    }
};

struct GFxCharacterCreateInfo
{
    GFxCharacterDef *pCharDef;
    GFxMovieDefImpl *pBindDefImpl;
};

class GFxMovieDefImpl : public GFxMovieDef
{
  public:
    GPtr<GFxSharedStateImpl> pSharedState;

    GPtr<GFxLoaderImpl> pLoaderImpl;

    GPtr<GFxMovieDefBindStates> pBindStates;

    enum BindStateType
    {
        BS_NotStarted = 0,
        BS_InProgress = 1,
        BS_Finished = 2,
        BS_Canceled = 3,
        BS_Error = 4,

        BS_StateMask = 0xF,

        BSF_Frame1Loaded = 0x100,
        BSF_LastFrameLoaded = 0x200,
    };

    class BindTaskData : public GRefCountBase<BindTaskData>
    {
        friend class GFxMovieDefImpl;
        friend class GFxMovieBindProcess;

        GPtr<GFxMovieDataDef> pDataDef;

        GFxMovieDefImpl *pDefImpl_Unsafe;

        UInt LoadFlags;

        GFxResourceBinding ResourceBinding;

        GTL::garray<GPtr<GFxMovieDefImpl> > ImportSourceMovies;

        GLock ImportSourceLock;

        GTL::garray<GPtr<GFxMovieDefImpl> > ResourceImports;

        volatile UInt BindState;

#ifndef GFC_NO_THREADSUPPORT

        GMutex BindStateMutex;
        GWaitCondition BindStateUpdated;
#endif

        volatile UInt BindingFrame;

        volatile UInt32 BytesLoaded;

        volatile bool BindingCanceled;

      public:
        BindTaskData(GFxMovieDataDef *pdataDef, GFxMovieDefImpl *pdefImpl, UInt loadFlags, bool fullyLoaded);
        ~BindTaskData();

        void OnMovieDefRelease();

        GFxMovieDataDef *GetDataDef() const
        {
            return pDataDef;
        }

        GFxMovieDefImpl *GetMovieDefImplAddRef();

        void SetBindState(UInt newState);
        UInt GetBindState() const
        {
            return BindState;
        }
        BindStateType GetBindStateType() const
        {
            return (BindStateType)(BindState & BS_StateMask);
        }
        UInt GetBindStateFlags() const
        {
            return BindState & ~BS_StateMask;
        }

        bool WaitForBindStateFlags(UInt flags);

        UInt GetLoadingFrame() const
        {
            return GAtomicOps<UInt>::Load_Acquire(&BindingFrame);
        }
        UInt32 GetBytesLoaded() const
        {
            return BytesLoaded;
        }

        void UpdateBindingFrame(UInt frame, UInt32 bytesLoaded);

        GFxMovieDefImpl *GetImportSourceMovie(UInt importIndex); // 0x00917DA0

        void AddResourceImportMovie(GFxMovieDefImpl *pdefImpl);

        void ResolveImport(GFxImportData *pimport, GFxMovieDefImpl *pdefImpl, GFxLoadStates *pls, bool recursive);

        bool ResolveImportThroughFontLib(GFxImportData *pimport);
        bool ResolveImportThroughFontLib(GFxImportData *pimport, GFxLoadStates *pls, GFxMovieDefImpl *pourDefImpl);

        bool SetResourceBindData(GFxResourceId rid, GFxResourceBindData &bindData, const char *pimportSymbolName);
    };

    GPtr<BindTaskData> pBindData;

    GFxMovieDefImpl(GFxMovieDataDef *pdataDef, GFxMovieDefBindStates *pstates, GFxLoaderImpl *ploaderImpl,
                    UInt loadConstantFlags, GFxSharedStateImpl *pdelegateState = 0, bool fullyLoaded = 0);
    ~GFxMovieDefImpl();

    GFxMovieView *CreateInstance(bool initFirstFrame = 0);

    static GFxResourceKey CreateMovieKey(GFxMovieDataDef *pdataDef, GFxMovieDefBindStates *pbindStates);

    GFxMovieDataDef *GetDataDef() const
    {
        return pBindData->GetDataDef();
    }

    UInt GetFrameCount() const
    {
        return GetDataDef()->GetFrameCount();
    }
    Float GetFrameRate() const
    {
        return GetDataDef()->GetFrameRate();
    }
    GRectF GetFrameRect() const
    {
        return GetDataDef()->GetFrameRect();
    }
    Float GetWidth() const
    {
        return GetDataDef()->GetWidth();
    }
    Float GetHeight() const
    {
        return GetDataDef()->GetHeight();
    }
    virtual UInt GetVersion() const
    {
        return GetDataDef()->GetVersion();
    }
    virtual UInt GetSWFFlags() const
    {
        return GetDataDef()->GetSWFFlags();
    }
    virtual const char *GetFileURL() const
    {
        return GetDataDef()->GetFileURL();
    }

    UInt32 GetFileBytes() const
    {
        return GetDataDef()->GetFileBytes();
    }
    virtual UInt GetLoadingFrame() const
    {
        return pBindData->GetLoadingFrame();
    }
    UInt32 GetBytesLoaded() const
    {
        return pBindData->GetBytesLoaded();
    }
    GFxMovieDataDef::MovieLoadState GetLoadState() const
    {
        return GetDataDef()->GetLoadState();
    }
    UInt GetTagCount() const
    {
        return GetDataDef()->GetTagCount();
    }

    inline UInt GetLoadFlags() const
    {
        return pBindData->LoadFlags;
    }

    void WaitForLoadFinish() const
    {
        GetDataDef()->WaitForLoadFinish();
    }
    void WaitForFrame(UInt frameArg) const
    {
        GetDataDef()->WaitForFrame(frameArg);
    }

    virtual const GFxExporterInfo *GetExporterInfo() const
    {
        return GetDataDef()->GetExporterInfo();
    }

    GRectF GetFrameRectInTwips() const
    {
        return GetDataDef()->GetFrameRectInTwips();
    }
    GFxResourceWeakLib *GetWeakLib() const
    {
        return pLoaderImpl->GetWeakLib();
    }

    virtual GFxSharedState *GetSharedImpl() const
    {
        return pSharedState.GetPtr();
    }

    virtual UInt GetMetadata(char *buffArg, UInt buffSizeArg) const
    {
        return GetDataDef()->GetMetadata(buffArg, buffSizeArg);
    }
    virtual UInt GetFileAttributes() const
    {
        return GetDataDef()->GetFileAttributes();
    }

    void LogError(const char *fmtArg, ...)
    {
        va_list argListVar;
        va_start(argListVar, fmtArg);
        GFxLog *logVar = GetLog();
        if (logVar)
            logVar->LogMessageVarg(GFxLog::Log_Error, fmtArg, argListVar);
        va_end(argListVar);
    }

    bool WaitForBindStateFlags(UInt flagsArg)
    {
        return pBindData->WaitForBindStateFlags(flagsArg);
    }

    GFxCharacterCreateInfo GetCharacterCreateInfo(GFxResourceId rid);

    const GFxResourceBinding &GetResourceBinding() const
    {
        return pBindData->ResourceBinding;
    }
    GFxResourceBinding &GetResourceBinding()
    {
        return pBindData->ResourceBinding;
    }

    virtual void VisitImportedMovies(ImportVisitor *visitor);
    virtual void VisitResources(ResourceVisitor *pvisitor, UInt visitMask = ResVisit_AllImages);
    virtual GFxResource *GetResource(const char *pexportName) const;

    struct SearchInfo
    {
        enum StatusType
        {
            FoundInResources = 1,
            FoundInResourcesNeedFaux = 2,
            FoundInResourcesNoGlyphs = 3,
            FoundInImports = 4,
            FoundInImportsFontLib = 5,
            FoundInExports = 6,
            NotFound = 0
        };
        int Status;
        GTL::ghash_set<GFxString, GFxString::NoCaseHashFunctor> ImportSearchUrls;
        GFxString ImportSearchName;
    };

    GFxFontResource *GetFontResource(const char *pfontName, UInt styleFlags);
    virtual GFxFontResource *GetFontResource(const char *pfontName, UInt styleFlags,
                                             SearchInfo *psearchInfo); // 0x0091C110

    bool GetExportedResource(GFxResourceBindData *pdata, const GFxString &symbol);
    const GFxString *GetNameOfExportedResource(GFxResourceId rid) const;

    virtual GFxResourceKey GetKey()
    {
        return CreateMovieKey(GetDataDef(), pBindStates);
    }
    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_MovieDef);
    }
};

class GFxMovieBindProcess : public GFxLoaderTask
{
    typedef GFxMovieDefImpl::BindTaskData BindTaskData;

    GFxFrameBindData *pFrameBindData;

    GFxResourceId GlyphTextureIdGen;

    GPtr<BindTaskData> pBindData;

    GFxMovieDataDef *pDataDef;

    bool Stripped;

    GFxLoaderImpl::LoadStackItem *pLoadStack;

  public:
    GFxMovieBindProcess(GFxLoadStates *pls, GFxMovieDefImpl *pdefImpl, GFxLoaderImpl::LoadStackItem *ploadStack = NULL);

    ~GFxMovieBindProcess();

    typedef GFxMovieDefImpl::BindStateType BindStateType;

    BindStateType BindNextFrame();

    void SetBindState(UInt newStateArg)
    {
        if (pBindData)
            pBindData->SetBindState(newStateArg);
    }
    UInt GetBindState() const
    {
        return pBindData->GetBindState();
    }
    BindStateType GetBindStateType() const
    {
        return pBindData->GetBindStateType();
    }
    UInt GetBindStateFlags() const
    {
        return pBindData->GetBindStateFlags();
    }

    GFxFrameBindData *GetNextFrameBindData()
    {
        if (pFrameBindData)
            return pFrameBindData->pNextFrame;
        return pDataDef->pData->GetFirstFrameBindData();
    }

    void FinishBinding(); // 0x00917C60

    virtual void Execute()
    {

        while (BindNextFrame() == GFxMovieDefImpl::BS_InProgress)
        {
        }
    }

    virtual void OnAbandon(bool startedArg)
    {
        if (pBindData)
        {
            if (startedArg)
                pBindData->BindingCanceled = true;
            else
                SetBindState(GFxMovieDefImpl::BS_Canceled);
        }
    }
};

class GFxSwfEvent : public GNewOverrideBase
{
  public:
    GFxEventId Event;
    GPtr<GASActionBufferData> pActionOpData;

    GFxSwfEvent()
    {
    }

    void Read(GFxStream *in, UInt32 flags);

    void AttachTo(GFxASCharacter *ch) const;

  private:
    GFxSwfEvent(const GFxSwfEvent &)
    {
        GASSERT(0);
    }
    void operator=(const GFxSwfEvent &)
    {
        GASSERT(0);
    }
};

class GFxActionPriority
{
  public:
    enum Priority
    {
        AP_Highest = 0,
        AP_Initialize,
        AP_InitClip,
        AP_Construct,

        AP_Frame,
        AP_Normal = AP_Frame,
        AP_ClipEventLoad,
        AP_Load,

        AP_Count
    };
};

class GASExecuteTag
{
  public:
#ifdef GFC_BUILD_DEBUG
    GASExecuteTag();
    virtual ~GASExecuteTag();
#else
    virtual ~GASExecuteTag()
    {
    }
#endif

    virtual void Execute(GFxSprite *mArg)
    {
        GUNUSED(mArg);
    }
    virtual void ExecuteWithPriority(GFxSprite *mArg, GFxActionPriority::Priority rioArg)
    {
        GUNUSED(rioArg);
        Execute(mArg);
    }
    virtual void ExecuteState(GFxSprite *mArg)
    {
        GUNUSED(mArg);
    }
    virtual void ExecuteStateReverse(GFxSprite *mArg, int frameArg)
    {
        GUNUSED(frameArg);
        ExecuteState(mArg);
    }

    virtual bool IsRemoveTag() const
    {
        return false;
    }
    virtual bool IsActionTag() const
    {
        return false;
    }
    virtual bool IsInitImportActionsTag() const
    {
        return false;
    }

    struct DepthResId
    {
        SInt Depth;
        GFxResourceId Id;

        DepthResId()
        {
            Depth = 0;
        }
        DepthResId(GFxResourceId ridArg, SInt depthArg) : Depth(depthArg), Id(ridArg)
        {
        }
        DepthResId(const DepthResId &srcArg) : Depth(srcArg.Depth), Id(srcArg.Id)
        {
        }
        inline DepthResId &operator=(const DepthResId &srcArg)
        {
            Id = srcArg.Id;
            Depth = srcArg.Depth;
            return *this;
        }

        inline bool operator==(const DepthResId &otherArg) const
        {
            return (Id == otherArg.Id) && (Depth == otherArg.Depth);
        }
        inline bool operator!=(const DepthResId &otherArg) const
        {
            return !operator==(otherArg);
        }
    };

    virtual DepthResId GetPlaceObject2_DepthId() const
    {
        return DepthResId(GFxResourceId(), -1);
    }
};

class GFxCharPosInfo
{
  public:
    GRenderer::Cxform ColorTransform;
    GRenderer::Matrix Matrix_1;
    GRenderer::BlendType BlendMode;
    Float Ratio;
    SInt Depth;
    GFxResourceId CharacterId;
    UInt16 ClipDepth;
    bool HasMatrix;
    bool HasCxform;
    GPtr<GFxTextFilter> TextFilter;

    GFxCharPosInfo()
    {
        Ratio = 0.0f;
        HasMatrix = 0;
        HasCxform = 0;
        Depth = 0;
        ClipDepth = 0;
        BlendMode = GRenderer::Blend_None;
    }

    GFxCharPosInfo(GFxResourceId chIdArg, SInt depthArg, bool hasCxformArg, const GRenderer::Cxform &cxformArg,
                   bool hasMatrixArg, const GRenderer::Matrix &matrixArg, Float ratioArg = 0.0f,
                   UInt16 clipDepthArg = 0, GRenderer::BlendType blendArg = GRenderer::Blend_None)
        : ColorTransform(cxformArg), Matrix_1(matrixArg), CharacterId(chIdArg)
    {
        Ratio = ratioArg;
        HasMatrix = hasMatrixArg;
        HasCxform = hasCxformArg;
        Depth = depthArg;
        CharacterId = chIdArg;
        ClipDepth = clipDepthArg;
        BlendMode = blendArg;
        TextFilter = 0;
    }
};

class GFxPlaceObject2 : public GASExecuteTag
{
  public:
    enum PlaceActionType
    {
        Place_Add,
        Place_Move,
        Place_Replace,
    };

    GFxTagType TagType;
    char *Name;

    GFxCharPosInfo Pos;
    PlaceActionType PlaceType;

    GTL::garray<GFxSwfEvent *> EventHandlers;

    GFxPlaceObject2();
    ~GFxPlaceObject2();

    void Read(GFxLoadProcess *p, GFxTagType tagType);
    void Read(GFxStream *pin, GFxTagType tagType, UInt movieVersion);

    void InitializeToAdd(const GFxCharPosInfo &posInfo);

    void ExecuteWithPos(const GFxCharPosInfo &pos, GFxSprite *m, UInt createFrame = GFC_MAX_UINT);

    void Execute(GFxSprite *mArg)
    {
        ExecuteWithPos(Pos, mArg);
    }
    void ExecuteState(GFxSprite *mArg)
    {
        Execute(mArg);
    }
    void ExecuteStateReverse(GFxSprite *m, int frame);

    virtual DepthResId GetPlaceObject2_DepthId() const;
};

class GFxRemoveObject2 : public GASExecuteTag
{
  public:
    int Depth;
    GFxResourceId Id;

    GFxRemoveObject2()
    {
        Depth = -1;
    }

    void Read(GFxLoadProcess *p, GFxTagType tagType);

    virtual void Execute(GFxSprite *m);
    virtual void ExecuteState(GFxSprite *mArg)
    {
        Execute(mArg);
    }
    virtual void ExecuteStateReverse(GFxSprite *m, int frame);

    virtual bool IsRemoveTag() const
    {
        return true;
    }
};

class GFxSetBackgroundColor : public GASExecuteTag
{
  public:
    GColor Color;

    void Execute(GFxSprite *m);

    void ExecuteState(GFxSprite *mArg)
    {
        Execute(mArg);
    }

    void Read(GFxLoadProcess *p);
};

class GFxInitImportActions : public GASExecuteTag
{
    UInt ImportIndex;

  public:
    GFxInitImportActions()
    {
        ImportIndex = 0;
    }
    void SetImportIndex(UInt importIndexArg)
    {
        ImportIndex = importIndexArg;
    }

    virtual void Execute(GFxSprite *m);

    void ExecuteInContext(GFxSprite *m, GFxMovieDefImpl *pbindDef, bool recursiveCheck = 1);

    virtual bool IsInitImportActionsTag() const
    {
        return true;
    }
};

#endif
