#ifndef INC_GFXLOADPROCESS_H
#define INC_GFXLOADPROCESS_H

#include "GTLTypes.h"

#include "GFxStream.h"
#include "GFxLoaderImpl.h"

#include "GFxMovieDef.h"

class GFxLoadProcess;

class GFxLoader;
class GFxFontPackParams;
class GFxMovieRoot;
class GFxLoadQueueEntry;

class GJPEGInput;

class GFxLoadProcess : public GFxLoaderTask, public GFxLogBase<GFxLoadProcess>
{
  public:
    typedef GFxMovieDataDef::LoadTaskData LoadTaskData;

  private:
    UInt ParseFlags;

    GPtr<GFxMovieBindProcess> pBindProcess;

    GPtr<LoadTaskData> pLoadData;

    GFxMovieDataDef *pDataDef_Unsafe;

    GFxSWFProcessInfo ProcessInfo;

    GJPEGInput *pJpegIn;

    UInt LoadFlags;

    UInt ImportIndex;

    UInt ImportDataCount;
    UInt ResourceDataCount;
    UInt FontDataCount;

    GFxImportData *pImportDataLast;
    GFxImportData *pImportData;

    GFxResourceDataNode *pResourceData;
    GFxResourceDataNode *pResourceDataLast;

    GFxFontDataUseNode *pFontData;
    GFxFontDataUseNode *pFontDataLast;

    enum LoadStateType
    {
        LS_LoadingRoot = 0,
        LS_LoadingSprite = 1,
        LS_LoadState_Count
    };

    LoadStateType LoadState;

    GFxTimelineIODef *pTimelineDef;

    GTL::garray<GASExecuteTag *> FrameTags[LS_LoadState_Count];
    GTL::garray<GASExecuteTag *> InitActionTags;

    GFxStream *pAltStream;

  public:
    GFxLoadProcess(GFxMovieDataDef *pdataDef, GFxLoadStates *pstates, UInt loadFlags);
    ~GFxLoadProcess();

    bool BeginSWFLoading(GFile *pfile);

    void SetBindProcess(GFxMovieBindProcess *bindProcessArg)
    {
        pBindProcess = bindProcessArg;
    }

    void SetJpegLoader(GJPEGInput *jinArg)
    {
        GASSERT(pJpegIn == NULL);
        pJpegIn = jinArg;
    }
    GJPEGInput *GetJpegLoader() const
    {
        return pJpegIn;
    }

    GFxMovieDataDef *GetDataDef_Unsafe() const
    {
        return pDataDef_Unsafe;
    }
    const GFxSWFProcessInfo &GetProcessInfo() const
    {
        return ProcessInfo;
    }
    LoadTaskData *GetLoadTaskData() const
    {
        return pLoadData;
    }

    const char *GetFileURL() const
    {
        return pLoadData->GetFileURL();
    }
    UInt GetVersion() const
    {
        return pLoadData->GetVersion();
    }
    UInt GetLoadingFrame() const
    {
        return pLoadData->LoadingFrame;
    }
    const GFxExporterInfo *GetExporterInfo() const
    {
        return pLoadData->GetExporterInfo();
    }

    GFxResourceWeakLib *GetWeakLib() const
    {
        return pLoadStates->pWeakResourceLib;
    }
    GFxLoadStates *GetLoadStates() const
    {
        return pLoadStates;
    }
    GFxMovieDefBindStates *GetBindStates() const
    {
        return pLoadStates->GetBindStates();
    }

    inline GFxStream *GetStream()
    {
        return !pAltStream ? &ProcessInfo.Stream : pAltStream;
    }

    inline void SetAltStream(GFxStream *nsArg)
    {
        pAltStream = nsArg;
    }
    inline bool HasAltStream() const
    {
        return pAltStream != NULL;
    }

    inline UInt8 ReadU8()
    {
        return GetStream()->ReadU8();
    }
    inline UInt16 ReadU16()
    {
        return GetStream()->ReadU16();
    }
    inline UInt32 ReadU32()
    {
        return GetStream()->ReadU32();
    }
    inline SInt8 ReadS8()
    {
        return GetStream()->ReadS8();
    }
    inline SInt16 ReadS16()
    {
        return GetStream()->ReadS16();
    }
    inline SInt32 ReadS32()
    {
        return GetStream()->ReadS32();
    }

    inline void AlignStream()
    {
        return GetStream()->Align();
    }

    inline GFile *GetUnderlyingFile()
    {
        return GetStream()->GetUnderlyingFile();
    }
    inline int GetTagEndPosition()
    {
        return GetStream()->GetTagEndPosition();
    }
    inline int Tell()
    {
        return GetStream()->Tell();
    }
    inline void SetPosition(int osArg)
    {
        GetStream()->SetPosition(osArg);
    }

    void ReadRgbaTag(GColor *pc, GFxTagType tagType);

    GFxLog *GetLog() const
    {
        return pLoadStates->pLog;
    }

    inline bool IsVerboseParse() const
    {
        return (ParseFlags & GFxParseControl::VerboseParse) != 0;
    }
    inline bool IsVerboseParseShape() const
    {
        return (ParseFlags & GFxParseControl::VerboseParseShape) != 0;
    }
    inline bool IsVerboseParseMorphShape() const
    {
        return (ParseFlags & GFxParseControl::VerboseParseMorphShape) != 0;
    }
    inline bool IsVerboseParseAction() const
    {
        return (ParseFlags & GFxParseControl::VerboseParseAction) != 0;
    }

    inline bool IsLoadingImageData() const
    {
        return 1;
    }
    inline bool IsLoadingFontShapes() const
    {
        return 1;
    }

    void SetMetadata(UByte *dataArg, UInt sizeArg)
    {
        pLoadData->SetMetadata(dataArg, sizeArg);
    }
    void SetFileAttributes(UInt attrsArg)
    {
        pLoadData->SetFileAttributes(attrsArg);
    }

    inline void *AllocTagMemory(size_t bytesArg)
    {
        return pLoadData->AllocTagMemory(bytesArg);
    }

    template <class T> inline T *AllocTag()
    {
        return GTL::gconstruct<T>(AllocTagMemory(sizeof(T)));
    }
    template <class T> inline T *AllocMovieDefClass()
    {
        return GTL::gconstruct<T>(AllocTagMemory(sizeof(T)));
    }

    GFxResourceId GetNextGradientId()
    {
        return pLoadData->GetNextGradientId();
    }

    GFxResourceHandle AddNewResourceHandle(GFxResourceId ridArg)
    {
        return pLoadData->AddNewResourceHandle(ridArg);
    }

    inline void AddResource(GFxResourceId ridArg, GFxResource *resArg)
    {
        GASSERT(LoadState == LS_LoadingRoot);
        if (LoadState == LS_LoadingRoot)
            pLoadData->AddResource(ridArg, resArg);
    }
    inline void AddCharacter(GFxResourceId ridArg, GFxCharacterDef *defArg)
    {
        return pLoadData->AddCharacter(ridArg, defArg);
    }

    GFxResourceHandle AddDataResource(GFxResourceId rid, const GFxResourceData &resData);
    GFxResourceHandle AddFontDataResource(GFxResourceId rid, GFxFont *pfontData); // 0x0091EBA0

    void AddImageResource(GFxResourceId rid, GImage *pimage);

    void AddImportData(GFxImportData *pimportData); // 0x0091ECC0

    void ExportResource(const GFxString &symbolArg, GFxResourceId ridArg, const GFxResourceHandle &hresArg)
    {
        pLoadData->ExportResource(symbolArg, ridArg, hresArg);
    }

    inline bool GetResourceHandle(GFxResourceHandle *handleArg, GFxResourceId ridArg) const
    {
        return pLoadData->GetResourceHandle(handleArg, ridArg);
    }

    inline GFxFontData *GetFontData(GFxResourceId ridArg)
    {
        return pLoadData->GetFontData(ridArg);
    }

    GFxFrameBindData *CreateFrameBindData(); // 0x0091E7B0

    void EnterSpriteDef(GFxTimelineIODef *spriteArg)
    {
        GASSERT(LoadState == LS_LoadingRoot);
        GASSERT(spriteArg != 0);
        LoadState = LS_LoadingSprite;
        pTimelineDef = spriteArg;
    }

    void LeaveSpriteDef()
    {
        GASSERT(LoadState == LS_LoadingSprite);
        LoadState = LS_LoadingRoot;
        pTimelineDef = 0;
    }

    GFxPathAllocator *GetPathAllocator() const
    {
        return pLoadData->GetPathAllocator();
    }

    inline void AddFrameName(const char *nameArg, GFxLog *logArg)
    {
        if (LoadState == LS_LoadingSprite)
            pTimelineDef->AddFrameName(nameArg, logArg);
        else
            pLoadData->AddFrameName(nameArg, logArg);
    }

    inline void AddExecuteTag(GASExecuteTag *tagArg)
    {
        FrameTags[LoadState].push_back(tagArg);
    }

    inline void AddInitAction(GFxResourceId spriteIdArg, GASExecuteTag *tagArg)
    {
        GUNUSED(spriteIdArg);
        GASSERT(LoadState == LS_LoadingRoot);
        InitActionTags.push_back(tagArg);
    }

    GFxTimelineDef::Frame TagArrayToFrame(GTL::garray<GASExecuteTag *> &tagArray); // 0x0091E860

    void CommitFrameTags(); // 0x0091E8E0

    void CleanupFrameTags(); // 0x0091E970

    inline bool FrameTagsAvailable() const
    {
        return (FrameTags[LoadState].size() > 0) || ((LoadState == LS_LoadingRoot) && (InitActionTags.size() > 0));
    }

    void ReportProgress(const GFxString &fileURLArg, const GFxTagInfo &tagInfoArg)
    {
        if (pLoadStates->pProgressHandler)
            pLoadStates->pProgressHandler->LoadTagUpdate(GFxProgressHandler::TagInfo(
                fileURLArg, tagInfoArg.TagType, tagInfoArg.TagOffset, tagInfoArg.TagLength, tagInfoArg.TagDataOffset));
    }

    virtual void Execute()
    {
        pLoadData->Read(this, pBindProcess);
    }

    virtual void OnAbandon(bool startedArg)
    {

        if (startedArg)
            pLoadData->OnMovieDataDefRelease();
        if (pBindProcess && !startedArg)
            pBindProcess->SetBindState(GFxMovieDefImpl::BS_Canceled);
    }
};

class GFxImageFileResourceCreator : public GFxResourceData::DataInterface
{
    typedef GFxResourceData::DataHandle DataHandle;

    virtual bool CreateResource(DataHandle hdata, GFxResourceBindData *pbindData, GFxLoadStates *plp) const;

  public:
    static GFxResourceData CreateImageFileResourceData(GFxImageFileInfo *prfi);
};

class GFxImageResourceCreator : public GFxResourceData::DataInterface
{
    typedef GFxResourceData::DataHandle DataHandle;

    virtual bool CreateResource(DataHandle hdata, GFxResourceBindData *pbindData, GFxLoadStates *plp) const;

  public:
    static GFxResourceData CreateImageResourceData(GImage *pimage);
};

class GFxFontResourceCreator : public GFxResourceData::DataInterface
{
    typedef GFxResourceData::DataHandle DataHandle;

  public: // as GFxFontResourceCreator.h (the definition's unit): one decorated name
    virtual bool CreateResource(DataHandle hdata, GFxResourceBindData *pbindData, GFxLoadStates *plp) const;
};

#endif
