#ifndef INC_GFXLOADERIMPL_H
#define INC_GFXLOADERIMPL_H

#include "GTLTypes.h"
#include "GRefCount.h"
#include "GContainers.h"
#include "GFxLoader.h"

#include "GFxResourceHandle.h"

#include "GFxLog.h"
#include "GFxStream.h"
#include "GFxString.h"

#include "GFxTagLoaders.h"

#include "GFxTaskManager.h"

class GFxLoaderImpl;
class GFxSharedStateImpl;

class GFxExporterInfoImpl;

class GFxImageResource;

class GFxMovieDefImpl;

class GFxMovieBindProcess;

class GFxExporterInfoImpl
{
    GFxExporterInfo SI;

    GFxString Prefix;
    GFxString SWFName;

  public:
    GFxExporterInfoImpl() throw()
    {
        SI.Format = GFxLoader::File_Unopened;
        SI.pSWFName = 0;
        SI.pPrefix = 0;
        SI.ExportFlags = 0;
        SI.Version = 0;
    }
    GFxExporterInfoImpl(const GFxExporterInfoImpl &srcArg)
    {
        SetData(srcArg.SI.Version, srcArg.SI.Format, srcArg.SI.pSWFName, srcArg.SI.pPrefix, srcArg.SI.ExportFlags);
    }
    const GFxExporterInfoImpl &operator=(const GFxExporterInfoImpl &srcArg)
    {
        SetData(srcArg.SI.Version, srcArg.SI.Format, srcArg.SI.pSWFName, srcArg.SI.pPrefix, srcArg.SI.ExportFlags);
        return *this;
    }

    void SetData(UInt16 version, GFxLoader::FileFormatType format, const char *pname, const char *pprefix,
                 UInt flags = 0); // 0x00913210

    const GFxExporterInfo *GetExporterInfo() const
    {
        return (SI.Format == GFxLoader::File_Unopened) ? 0 : &SI;
    }

    void ReadExporterInfoTag(GFxStream *pstream, GFxTagType tagType);
};

struct GFxMovieHeaderData
{
    UInt32 FileLength;
    SInt Version;
    GRectF FrameRect;
    Float FPS;
    UInt FrameCount;
    UInt SWFFlags;

    GFxExporterInfoImpl ExporterInfo;

    GFxMovieHeaderData() : FileLength(0), Version(-1), FPS(1.0f), SWFFlags(0)
    {

        FrameCount = 1;
    }

    void GetMovieInfo(GFxMovieInfo *infoArg) const
    {

        infoArg->Version = Version;
        infoArg->Flags = SWFFlags;
        infoArg->FPS = FPS;
        infoArg->FrameCount = FrameCount;
        infoArg->Width = int(FrameRect.Width() / 20.0f + 0.5f);
        infoArg->Height = int(FrameRect.Height() / 20.0f + 0.5f);

        const GFxExporterInfo *exiVar = ExporterInfo.GetExporterInfo();
        if (exiVar)
        {
            infoArg->ExporterVersion = exiVar->Version;
            infoArg->ExporterFlags = exiVar->ExportFlags;
        }
        else
        {
            infoArg->ExporterVersion = 0;
            infoArg->ExporterFlags = 0;
        }
    }
};

class GFxZlibSupportBase;

struct GFxSWFProcessInfo
{
    GFxStream Stream;
    UInt32 FileStartPos;
    UInt32 FileEndPos;
    GFxMovieHeaderData Header;

    GFxSWFProcessInfo() throw();

    bool Initialize(GFile *pfile, GFxLog *plog, GFxZlibSupportBase *pzlib, GFxParseControl *pparseControl,
                    bool parseMsg = 0); // 0x00913F80
};

class GFxSharedStateImpl : public GRefCountBase<GFxSharedStateImpl>,
                           public GFxSharedState,
                           public GFxLogBase<GFxSharedStateImpl>
{
  protected:
    GPtr<GFxSharedStateImpl> pDelegate;

    struct StatePtr
    {
        GPtr<GFxState> pState;

        StatePtr()
        {
        }
        StatePtr(GFxState *stateArg) : pState(stateArg)
        {
        }
        StatePtr(const GPtr<GFxState> &stateArg) : pState(stateArg)
        {
        }
        StatePtr(const StatePtr &otherArg) : pState(otherArg.pState)
        {
        }

        bool operator==(GFxState::StateType stypeArg) const
        {
            return pState->GetStateType() == stypeArg;
        }
        bool operator!=(GFxState::StateType stypeArg) const
        {
            return !operator==(stypeArg);
        }

        bool operator==(const StatePtr &otherArg) const
        {
            return pState->GetStateType() == otherArg.pState->GetStateType();
        }
        bool operator!=(const StatePtr &otherArg) const
        {
            return !operator==(otherArg);
        }
    };

    struct StatePtrHashOp
    {

        size_t operator()(const StatePtr &stateArg) const
        {
            GASSERT(stateArg.pState.GetPtr() != 0);
            return (size_t)stateArg.pState->GetStateType();
        }
        size_t operator()(const GPtr<GFxState> &stateArg) const
        {
            GASSERT(stateArg.GetPtr() != 0);
            return (size_t)stateArg->GetStateType();
        }
        size_t operator()(const GFxState *stateArg) const
        {
            GASSERT(stateArg != 0);
            return (size_t)stateArg->GetStateType();
        }
        size_t operator()(GFxState::StateType stypeArg) const
        {
            return (size_t)stypeArg;
        }
    };

    typedef GTL::ghash_set<StatePtr, StatePtrHashOp> StateHash;

    StateHash States;

    mutable GLock StateLock;

  public:
    GFxSharedStateImpl(GFxSharedStateImpl *delegateArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
        pDelegate = delegateArg;
    }
    ~GFxSharedStateImpl()
    {
    }

    void SetDelegate(GFxSharedStateImpl *delegateArg)
    {
        pDelegate = delegateArg;
    }
    GFxSharedStateImpl *GetDelegate() const
    {
        return pDelegate;
    }

    void CopyStatesFrom(GFxSharedStateImpl *otherArg)
    {
        GLock::Locker lockVar(&StateLock);
        GLock::Locker lockOtherVar(&otherArg->StateLock);
        States = otherArg->States;
    }

    virtual void SetState(GFxState::StateType stateArg, GFxState *statePtrArg)
    {
        GLock::Locker lockVar(&StateLock);
        if (statePtrArg)
            States.set(StatePtr(statePtrArg));
        else
            States.remove(stateArg);
    }

    virtual GFxState *GetStateAddRef(GFxState::StateType stateArg) const
    {
        const StatePtr *stateVar;
        {
            GLock::Locker lockVar(&StateLock);
            stateVar = States.get(stateArg);

            if (stateVar)
            {
                stateVar->pState->AddRef();
                return stateVar->pState;
            }
        }

        if (pDelegate)
            return pDelegate->GetStateAddRef(stateArg);
        return 0;
    }

    virtual void GetStatesAddRef(GFxState **stateListArg, const GFxState::StateType *statesArg, UInt countArg) const
    {
        const StatePtr *stateVar;

        bool notFoundVar = 0;

        {
            GLock::Locker lockVar(&StateLock);

            for (UInt iVar = 0; iVar < countArg; iVar++)
            {
                if (stateListArg[iVar] == 0)
                {
                    stateVar = States.get(statesArg[iVar]);
                    if (stateVar)
                    {
                        stateVar->pState->AddRef();
                        stateListArg[iVar] = stateVar->pState;
                    }
                    else
                    {
                        notFoundVar = true;
                    }
                }
            }
        }

        if (notFoundVar && pDelegate)
            pDelegate->GetStatesAddRef(stateListArg, statesArg, countArg);
    }
};

class GFxLoaderImpl;
class GFxLoaderTask : public GFxTask
{
  protected:
    GPtr<GFxLoadStates> pLoadStates;

  public:
    GFxLoaderTask(GFxLoadStates *pls, TaskId id = Id_Unknown);
    ~GFxLoaderTask();
};

struct GFxLoadProcessNode : public GPodDListNode<GFxLoadProcessNode>, public GNewOverrideBase
{
    GFxLoadProcessNode(GFxLoaderTask *taskArg) : pTask(taskArg)
    {
        GASSERT(pTask);
    }
    GFxLoaderTask *pTask;
};

class GFxLoaderImpl : public GRefCountBase<GFxLoaderImpl>, public GFxSharedState, public GFxLogBase<GFxLoaderImpl>
{
  public:
    struct LoadStackItem
    {
        LoadStackItem(GFxMovieDefImpl *defImplArg) : pDefImpl(defImplArg), pNext(NULL)
        {
        }
        GFxMovieDefImpl *pDefImpl;
        LoadStackItem *pNext;
    };

  private:
    GPtr<GFxSharedStateImpl> pSharedState;

    GPtr<GFxResourceWeakLib> pWeakResourceLib;

    GPodDList<GFxLoadProcessNode> LoadProcesses;
    GLock LoadProcessesLock;

    virtual GFxSharedState *GetSharedImpl() const
    {
        return pSharedState;
    }

    static GFxMovieDefImpl *CreateMovieDefImpl(GFxLoadStates *pls, GFxMovieDataDef *pmd, UInt loadConstants,
                                               GFxMovieBindProcess **ppbindProcess, bool checkCreate,
                                               LoadStackItem *ploadStack);

  public:
    GFxLoaderImpl(GFxResourceLib *pownerLib = 0);

    GFxLoaderImpl(GFxLoaderImpl *psource);

    virtual ~GFxLoaderImpl();

    bool GetMovieInfo(const char *pfilename, GFxMovieInfo *pinfo, bool getTagCount, UInt loadLibConstants);
    GFxMovieDef *CreateMovie(const char *filename, UInt loadConstants);

    static GFxMovieDefImpl *CreateMovie_LoadState(GFxLoadStates *pls, const GFxURLBuilder::LocationInfo &loc,
                                                  UInt loadConstants, LoadStackItem *ploadStack = NULL);

    static GFxMovieDefImpl *CreateMovie_LoadState(GFxLoadStates *pls, GFxMovieDataDef *pmd, UInt loadConstants);

    static GFxMovieDefImpl *BindMovieAndWait(GFxMovieDefImpl *pm, GFxMovieBindProcess *pbp, GFxLoadStates *pls,
                                             UInt loadConstants,
                                             LoadStackItem *ploadStack = NULL); // 0x00913670

    typedef GFxLoader::FileFormatType FileFormatType;

    static FileFormatType DetectFileFormat(GFile *pfile); // 0x00913280

    typedef GFx_TagLoaderFunction LoaderFunction;

    static bool GetTagLoader(UInt tagTypeArg, LoaderFunction *lfArg)
    {
        if (tagTypeArg < GFxTag_SWF_TagTableEnd)
            *lfArg = GFx_SWF_TagLoaderTable[tagTypeArg];
        else if ((tagTypeArg >= GFxTag_GFX_TagTableBegin) && (tagTypeArg < GFxTag_GFX_TagTableEnd))
            *lfArg = GFx_GFX_TagLoaderTable[tagTypeArg - GFxTag_GFX_TagTableBegin];
        else
            *lfArg = 0;
        return (*lfArg) ? 1 : 0;
    }

    bool CheckTagLoader(UInt tagTypeArg) const
    {
        LoaderFunction lfVar;
        return GetTagLoader(tagTypeArg, &lfVar);
    }

    GFxResourceWeakLib *GetWeakLib() const
    {
        return pWeakResourceLib;
    }

    static GFxImageResource *LoadMovieImage(const char *purl, GFxImageLoader *ploder, GFxLog *plog);

    static GImageInfoBase *CreateStaticUserImage(); // 0x00913AE0

    void RegisterLoadProcess(GFxLoaderTask *ptask); // 0x00913540

    void UnRegisterLoadProcess(GFxLoaderTask *ptask); // 0x00913590

    void CancelLoading();

  private:
    GFxLoaderImpl &operator=(const GFxLoaderImpl &);
    GFxLoaderImpl(const GFxLoaderImpl &);
};

#endif
