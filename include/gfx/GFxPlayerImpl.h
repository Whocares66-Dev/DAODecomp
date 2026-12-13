#ifndef INC_GFXPLAYERIMPL_H
#define INC_GFXPLAYERIMPL_H

#include "GFxCharacter.h"
#include "GMath.h"

#include "GFxButton.h"
#include "GFxDlist.h"
#include "GFxLoaderImpl.h"
#include "GFxFontResource.h"
#include "GFxShape.h"
#include "GFxMovieClipLoader.h"
#include "GFxLoadVars.h"
#include "GFxFileLoaders.h"

#include "GContainers.h"

#include "GFxFontManager.h"

#include "GFxMovieDef.h"

#if defined(GFC_OS_WIN32) && !defined(GFC_NO_BUILTIN_KOREAN_IME) && !defined(GFC_NO_IME_SUPPORT)
#include "GFxIMEImm32Dll.h"
#endif

class GFxMovieDefImpl;
class GFxMovieRoot;
class GFxSpriteDef;
class GFxSprite;

class GFxImportInfo;
class GFxSwfEvent;
class GFxLoadQueueEntry;
class GFxDoublePrecisionGuard;

class GFxPlaceObject2;
class GFxRemoveObject2;
class GFxSetBackgroundColor;
class GFxTextAllocator;

class GFxLoader;

class GASIntervalTimer;
class GFxLoadXMLTask;
class GFxLoadCSSTask;

class GFxIMECandidateListStyle;
class GFxFontManagerStates;

class GFxLoadQueueEntry : public GNewOverrideBase
{
    friend class GFxMovieRoot;

    GFxLoadQueueEntry *pNext;

  public:
    enum LoadTypeFlags
    {
        LTF_None = 0,
        LTF_UnloadFlag = 0x01,
        LTF_LevelFlag = 0x02,
        LTF_VarsFlag = 0x04,
        LTF_XMLFlag = 0x08,
        LTF_CSSFlag = 0x10
    };
    enum LoadType
    {
        LT_LoadMovie = LTF_None,
        LT_UnloadMovie = LTF_UnloadFlag,
        LT_LoadLevel = LTF_LevelFlag,
        LT_UnloadLevel = LTF_UnloadFlag | LTF_LevelFlag,
    };

    enum LoadMethod
    {
        LM_None,
        LM_Get,
        LM_Post
    };

    LoadType Type;
    LoadMethod Method;
    GFxString URL;
    SInt Level;
    GPtr<GFxCharacterHandle> pCharacter;
    bool QueitOpen;

    GASValue MovieClipLoaderHolder;
    GASValue LoadVarsHolder;
    // A script object and its file loader travel together: the XML and CSS tasks take them by value
    // (0x0094F800, 0x0094F900).
    template <class T> struct LoadHolder
    {
        GASValue ASObj;
        GPtr<T> Loader;
    };
    LoadHolder<GFxXMLFileLoader> XMLHolder;
    LoadHolder<GFxASCSSFileLoader> CSSHolder;
    bool Canceled;

    ~GFxLoadQueueEntry(); // 0x0094F6F0

    void PConstruct(LoadType typeArg, GFxCharacterHandle *charArg, SInt levelArg, const GFxString &urlArg,
                    LoadMethod methodArg, bool queitOpenArg)
    {
        Type = typeArg;
        pCharacter = charArg;
        Method = methodArg;
        Level = levelArg;
        pNext = 0;
        URL = urlArg;
        QueitOpen = queitOpenArg;
        Canceled = false;
    }

    GFxLoadQueueEntry(const GFxString &urlArg, LoadMethod methodArg, bool loadingVarsArg = false,
                      bool queitOpenArg = false)
    {
        LoadTypeFlags typeFlagVar;
        if (loadingVarsArg)
        {
            typeFlagVar = LTF_VarsFlag;
        }
        else
        {
            typeFlagVar = urlArg ? LTF_None : LTF_UnloadFlag;
        }
        PConstruct((LoadType)(typeFlagVar), NULL, -1, urlArg, methodArg, queitOpenArg);
    }

    GFxLoadQueueEntry(GFxCharacterHandle *charArg, const GFxString &urlArg, LoadMethod methodArg,
                      bool loadingVarsArg = false, bool queitOpenArg = false)
    {
        LoadTypeFlags typeFlagVar;
        if (loadingVarsArg)
        {
            typeFlagVar = LTF_VarsFlag;
        }
        else
        {
            typeFlagVar = urlArg ? LTF_None : LTF_UnloadFlag;
        }
        PConstruct((LoadType)(typeFlagVar), charArg, -1, urlArg, methodArg, queitOpenArg);
    }

    GFxLoadQueueEntry(SInt levelArg, const GFxString &urlArg, LoadMethod methodArg, bool loadingVarsArg = false,
                      bool queitOpenArg = false); // 0x0094F470

    void CancelByNamePath(const GASString &namePathArg)
    {
        if (pCharacter && pCharacter->GetNamePath() == namePathArg)
            Canceled = true;
    }
    void CancelByLevel(SInt levelArg)
    {
        if (Level != -1 && Level == levelArg)
            Canceled = true;
    }
    void CancelByXML(GASObject *pxmlObj)
    {
        if (!XMLHolder.ASObj.IsUndefined() && pxmlObj == XMLHolder.ASObj.ToObject())
            Canceled = true;
    }
    void CancelByCSS(GASObject *pcssObj)
    {
        if (!CSSHolder.ASObj.IsUndefined() && pcssObj == CSSHolder.ASObj.ToObject())
            Canceled = true;
    }
};

class GFxLoadQueueEntryMT : public GNewOverrideBase
{
  protected:
    friend class GFxMovieRoot;
    GFxLoadQueueEntryMT *pNext;
    GFxLoadQueueEntryMT *pPrev;

    GFxMovieRoot *pMovieRoot;
    GFxLoadQueueEntry *pQueueEntry;

  public:
    GFxLoadQueueEntryMT(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot);
    virtual ~GFxLoadQueueEntryMT();

    virtual bool LoadFinished() = 0;
    // slot 2: only a movie load waits for its preload task (0x0094F790); the
    // others take the base's true (folded stub 0x004137C0).
    virtual bool IsPreloadingFinished()
    {
        return true;
    }
};

class GFxMoviePreloadTask : public GFxTask
{
  public:
    GFxMoviePreloadTask(GFxMovieRoot *pmovieRoot, const GFxString &url, bool stripped, bool quietOpen);

    virtual void Execute();

    GFxMovieDefImpl *GetMoiveDefImpl();

    bool IsDone() const; // 0x0094F6E0

  private:
    GPtr<GFxLoadStates> pLoadStates;
    UInt LoadFlags;
    GFxString Level0Path;

    GFxString Url;
    GFxString UrlStrGfx;
    GPtr<GFxMovieDefImpl> pDefImpl;
    volatile UInt32 Done;
};

class GFxLoadQueueEntryMT_LoadMovie : public GFxLoadQueueEntryMT
{
    friend class GFxMovieRoot;

    GPtr<GFxMoviePreloadTask> pPreloadTask;
    GPtr<GFxSprite> pNewChar;
    bool FirstCheck;
    GPtr<GFxASCharacter> pOldChar;
    GFxResourceId NewCharId;
    bool CharSwitched;
    UInt BytesLoaded;
    bool FirstFrameLoaded;

  public:
    GFxLoadQueueEntryMT_LoadMovie(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot);
    ~GFxLoadQueueEntryMT_LoadMovie();

    bool LoadFinished();
    bool IsPreloadingFinished(); // 0x0094F790
};

class GFxLoadVarsTask : public GFxTask
{
  public:
    GFxLoadVarsTask(GFxLoadStates *pls, const GFxString &level0Path, const GFxString &url); // 0x0094DF30

    virtual void Execute(); // 0x00952330

    // False until Execute has finished; then the data, its length and the read result.
    bool GetData(GFxString *data, SInt *fileLen, bool *succeeded) const; // 0x0094F7C0

  private:
    // Layout from the constructor 0x0094DF30 and the destructor 0x0094DFB0 (0x34 bytes).
    GPtr<GFxLoadStates> pLoadStates; // +0x18
    GFxString Level0Path;            // +0x1C
    GFxString Url;                   // +0x20
    GFxString Data;                  // +0x24
    SInt FileLen;                    // +0x28
    volatile UInt32 Done;            // +0x2C, set with InterlockedExchange at the end of Execute
    bool Succeeded;                  // +0x30: the read result, or true when the file did not open
};

// Reads a LoadVars file (UTF-8 or UTF-16 with a byte order mark) into pdata.
bool GFx_ReadLoadVariables(GFile *pfile, GFxString *pdata, SInt *pfileLen); // 0x0094EFC0

class GFxLoadQueueEntryMT_LoadVars : public GFxLoadQueueEntryMT
{
    GPtr<GFxLoadVarsTask> pTask;
    GPtr<GFxLoadStates> pLoadStates;

  public:
    GFxLoadQueueEntryMT_LoadVars(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot);
    ~GFxLoadQueueEntryMT_LoadVars();

    bool LoadFinished();
};

class GFxLoadQueueEntryMT_LoadXML : public GFxLoadQueueEntryMT
{
    GPtr<GFxLoadXMLTask> pTask;
    GPtr<GFxLoadStates> pLoadStates;

  public:
    GFxLoadQueueEntryMT_LoadXML(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot);
    ~GFxLoadQueueEntryMT_LoadXML();

    bool LoadFinished();
};

class GFxLoadQueueEntryMT_LoadCSS : public GFxLoadQueueEntryMT
{
    GPtr<GFxLoadCSSTask> pTask;
    GPtr<GFxLoadStates> pLoadStates;

  public:
    GFxLoadQueueEntryMT_LoadCSS(GFxLoadQueueEntry *pqueueEntry, GFxMovieRoot *pmovieRoot);
    ~GFxLoadQueueEntryMT_LoadCSS();

    bool LoadFinished();
};

class GFxASMouseListener
{
  public:
    virtual ~GFxASMouseListener()
    {
    }

    virtual void OnMouseMove(GASEnvironment *penv, UInt mouseIndex) const = 0;
    virtual void OnMouseDown(GASEnvironment *penv, UInt mouseIndex, UInt button, GFxASCharacter *ptarget) const = 0;
    virtual void OnMouseUp(GASEnvironment *penv, UInt mouseIndex, UInt button, GFxASCharacter *ptarget) const = 0;
    virtual void OnMouseWheel(GASEnvironment *penv, UInt mouseIndex, int sdelta, GFxASCharacter *ptarget) const = 0;

    virtual bool IsEmpty() const = 0;
};

struct GFxMovieDefRootNode : public GPodDListNode<GFxMovieDefRootNode>, public GNewOverrideBase
{

    UInt SpriteRefCount;

    GFxMovieDefImpl *pDefImpl;

    UInt LoadingFrame;
    UInt32 BytesLoaded;

    bool ImportFlag;

    GPtr<GFxFontManager> pFontManager;

    GFxMovieDefRootNode(GFxMovieDefImpl *defImplArg, bool importFlagArg = 0)
        : SpriteRefCount(1), pDefImpl(defImplArg), ImportFlag(importFlagArg)
    {
    }
};

class GFxMovieRoot : public GFxMovieView, public GFxActionPriority
{
  public:
    typedef GRenderer::Matrix Matrix;

    struct LevelInfo
    {

        SInt Level;
        GPtr<GFxSprite> pSprite;
    };

    GTL::garray<LevelInfo> MovieLevels;

    GFxSprite *pLevel0Movie;

    GPtr<GFxMovieDefImpl> pLevel0Def;

    GPodDList<GFxMovieDefRootNode> RootMovieDefNodes;

    bool ViewportSet;
    GViewport Viewport;
    Float PixelScale;

    Float ViewScaleX, ViewScaleY;
    Float ViewOffsetX, ViewOffsetY;
    ScaleModeType ViewScaleMode;
    AlignType ViewAlignment;
    // Layout from the exe from here on: GFxMovieRoot::GFxMovieRoot 0x0095AB60
    // (allocated with 0x0B20 bytes by 0x00917C70; the 64-bit member at +0xA98
    // makes it 8-aligned), ~GFxMovieRoot 0x0095B470 and the vftable slots listed
    // at GFxMovieView. SafeRect: GetSafeRect 0x0095B140 / SetSafeRect 0x0095B170.
    GRectF VisibleFrameRect;
    GRectF SafeRect;
    Matrix ViewportMatrix;

    GPtr<GFxSharedStateImpl> pSharedState;

    bool CachedLogFlag;
    mutable GPtr<GFxLog> pCachedLog;

    // +0xCC: 0x009BF6E0 sends the cursor event to the handler stored here.
    GPtr<GFxUserEventHandler> pUserEventHandler;
    GPtr<GFxFSCommandHandler> pFSCommandHandler;
    GPtr<GFxExternalInterface> pExtIntfHandler;
    // +0xD8: the constructor stores a new GFxFontManagerStates (0x28 bytes,
    // vftable 0x00B4C644) made on pSharedState.
    GPtr<GFxFontManagerStates> pFontManagerStates;
    // +0xDC: created on first use by GetTextAllocator (0x00956180); +0xE0 zeroed
    // by the constructor.
    GPtr<GFxTextAllocator> pTextAllocator;
    UInt unkE0;

    GFxTextAllocator *GetTextAllocator(); // 0x00956180

    GFxLog *GetCachedLog() const
    {

        if (!CachedLogFlag)
            pCachedLog = GetLog();
        return pCachedLog;
    }

    bool VerboseAction;
    bool LogRootFilenames;
    bool LogChildFilenames;
    bool LogLongFilenames;
    bool SuppressActionErrors;

    Float TimeElapsed;

    Float TimeRemainder;

    Float FrameTime;

    // +0xF8..+0x8F3: constructed by 0x0094F0F0; NotifyMouseState passes it the
    // mouse index and position (0x0094DBF0).
    GFxInputEventsQueue InputEventsQueue;

    // +0x8F4: SetBackgroundColor 0x0095B020, Get/SetBackgroundAlpha read and
    // write +0x8F7.
    GColor BackgroundColor;
    enum MouseButtonMask
    {
        MouseButton_Left = 1,
        MouseButton_Right = 2,
        MouseButton_Middle = 4,

        MouseButton_AllMask = MouseButton_Left | MouseButton_Right | MouseButton_Middle
    };
    enum
    {
        MaxMouseStates = 4
    };
    GFxMouseState MouseState[MaxMouseStates];
    // +0x9B8: Set/GetMouseCursorCount (1 after construction); +0x9BC: GetUserData
    // 0x0095B050 / SetUserData.
    UInt MouseCursorCount;
    void *UserData;
    bool MouseSupportEnabled;

    const GFxASMouseListener *pASMouseListener;
    bool LevelClipsChanged;

    bool AdvanceCalled;
    // +0x9CA: GetDirtyFlag 0x0094D930; +0x9CB:
    // Set/Clear/IsNoInvisibleAdvanceFlag; +0x9CC zeroed, read by 0x00956C00.
    bool DirtyFlag;
    bool NoInvisibleAdvanceFlag;
    bool MouseCursorTypeOverridden;

    // +0x9D0: the constructor's GFxKeyboardState (0x688 bytes); +0x9D4: its
    // global context (0x29C bytes, made with this).
    GPtr<GFxKeyboardState> pKeyboardState;

    GPtr<GASGlobalContext> pGlobalContext;

    struct ReturnValueHolder : public GNewOverrideBase
    {
        wchar_t *CharBuffer;
        UInt CharBufferSizeInBytes;
        GTL::garray_cc<GASString> StringArray;
        UInt StringArrayPos;

        ReturnValueHolder(GASGlobalContext *mgrArg)
            : CharBuffer(0), CharBufferSizeInBytes(0), StringArray(mgrArg->GetBuiltin(GASBuiltin_empty_)),
              StringArrayPos(0)
        {
        }
        ~ReturnValueHolder()
        {
            if (CharBuffer)
                GFREE(CharBuffer);
        }

        inline wchar_t *PreAllocateBuffer(UInt sizeArg)
        {
            sizeArg = (sizeArg + 4095) & (~(4095));
            if (CharBufferSizeInBytes < sizeArg ||
                (CharBufferSizeInBytes > sizeArg && (CharBufferSizeInBytes - sizeArg) > 4096))
            {
                CharBuffer = static_cast<wchar_t *>(GREALLOC(CharBuffer, sizeArg));
                CharBufferSizeInBytes = sizeArg;
            }
            return CharBuffer;
        }
        inline void ResetPos()
        {
            StringArrayPos = 0;
        }
        inline void ResizeStringArray(UInt nArg)
        {
            StringArray.resize(GTL::gmax(1u, nArg));
        }
    };

    ReturnValueHolder *pRetValHolder;

    GASValue ExternalIntfRetVal;

    // An invoke alias (looked up by 0x009560D0): the 'this' object or character
    // and the function the Invoke functions call instead of a method name.
    struct InvokeAliasInfo
    {
        GPtr<GASObject> ThisObject;
        GPtr<GFxCharacterHandle> ThisChar;
        GASFunctionRef Function;
    };

    // +0x9EC: the invoke aliases (ResolveInvokeAlias 0x009560D0 looks names up
    // here); the destructor deletes the hash (0x00955BD0, then freed).
    GASStringHash<InvokeAliasInfo> *pInvokeAliases;
    // +0x9F0: incremented by 0x0094E0C0 for each new instance name.
    UInt32 InstanceNameCount;

    class DragState
    {
      public:
        GFxASCharacter *pCharacter;
        bool LockCenter;
        bool Bound;

        GPointF BoundLT;
        GPointF BoundRB;

        GPointF CenterDelta;

        DragState() : pCharacter(0), LockCenter(0), Bound(0), BoundLT(0.0), BoundRB(0.0), CenterDelta(0.0)
        {
        }

        void InitCenterDelta(bool lockCenter);
    };

    DragState CurrentDragState;

    struct StickyVarNode : public GNewOverrideBase
    {
        GASString Name;
        GASValue Value;
        StickyVarNode *pNext;
        bool Permanent;

        StickyVarNode(const GASString &nameArg, const GASValue &valueArg, bool ermanentArg)
            : Name(nameArg), Value(valueArg), pNext(0), Permanent(ermanentArg)
        {
        }
        StickyVarNode(const StickyVarNode &nodeArg)
            : Name(nodeArg.Name), Value(nodeArg.Value), pNext(nodeArg.pNext), Permanent(nodeArg.Permanent)
        {
        }
        const StickyVarNode &operator=(const StickyVarNode &nodeArg)
        {
            pNext = nodeArg.pNext;
            Name = nodeArg.Name;
            Value = nodeArg.Value;
            Permanent = nodeArg.Permanent;
            return *this;
        }
    };

    // +0xA14: ClearStickyVariables 0x00955A40 walks and clears the hash here
    // (called from ~GFxMovieRoot).
    GASStringHash<StickyVarNode *> StickyVariables;

    struct ActionEntry : public GNewOverrideBase
    {
        enum EntryType
        {
            Entry_None,
            Entry_Buffer,
            Entry_Event,
            Entry_Function,
            Entry_CFunction
        };

        ActionEntry *pNextEntry;
        EntryType Type;
        GPtr<GFxCharacterHandle> pCharacter;
        GPtr<GASActionBuffer> pActionBuffer;
        GFxEventId EventId;
        GASFunctionRef Function;
        GASCFunctionPtr CFunction;
        GASValueArray FunctionParams;

        UInt SessionId;

        GINLINE ActionEntry();
        GINLINE ActionEntry(const ActionEntry &src);
        GINLINE const ActionEntry &operator=(const ActionEntry &src);

        GINLINE ActionEntry(GFxASCharacter *pcharacter, GASActionBuffer *pbuffer);
        GINLINE ActionEntry(GFxASCharacter *pcharacter, const GFxEventId id);
        GINLINE ActionEntry(GFxASCharacter *pcharacter, const GASFunctionRef &function,
                            const GASValueArray *params = 0);
        GINLINE ActionEntry(GFxASCharacter *pcharacter, const GASCFunctionPtr function,
                            const GASValueArray *params = 0);

        GINLINE void SetAction(GFxASCharacter *pcharacter, GASActionBuffer *pbuffer);
        GINLINE void SetAction(GFxASCharacter *pcharacter, const GFxEventId id);
        GINLINE void SetAction(GFxASCharacter *pcharacter, const GASFunctionRef &function,
                               const GASValueArray *params = 0);
        GINLINE void SetAction(GFxASCharacter *pcharacter, const GASCFunctionPtr function,
                               const GASValueArray *params = 0);
        GINLINE void ClearAction();

        void Execute(GFxMovieRoot *proot) const; // 0x0094E5F0

        bool operator==(const ActionEntry &) const;
    };

    struct ActionQueueEntry
    {

        ActionEntry *pActionRoot;

        ActionEntry *pInsertEntry;

        ActionEntry *pLastEntry;

        ActionQueueEntry()
        {
            Reset();
        }
        inline void Reset()
        {
            pActionRoot = pLastEntry = pInsertEntry = NULL;
        }
    };
    struct ActionQueueType
    {
        ActionQueueEntry Entries[AP_Count];

        int ModId;

        ActionEntry *pFreeEntry;
        UInt CurrentSessionId;
        UInt FreeEntriesCount;
        UInt LastSessionId;

        ActionQueueType();
        ~ActionQueueType();

        ActionQueueEntry &operator[](UInt iArg)
        {
            GASSERT(iArg < AP_Count);
            return Entries[iArg];
        }
        const ActionQueueEntry &operator[](UInt iArg) const
        {
            GASSERT(iArg < AP_Count);
            return Entries[iArg];
        }

        ActionEntry *InsertEntry(Priority prio); // 0x00955F90
        void AddToFreeList(ActionEntry *);
        void Clear();
        ActionEntry *GetInsertEntry(Priority rioArg)
        {
            return Entries[rioArg].pInsertEntry;
        }
        ActionEntry *SetInsertEntry(Priority rioArg, ActionEntry *insertEntryArg)
        {
            ActionEntry *ieVar = Entries[rioArg].pInsertEntry;
            Entries[rioArg].pInsertEntry = insertEntryArg;
            return ieVar;
        }
        void FlushOnLoadQueues();
        ActionEntry *FindEntry(Priority prio, const ActionEntry &);

        UInt StartNewSession(UInt *pprevSessionId);
        void RestoreSession(UInt sIdArg)
        {
            CurrentSessionId = sIdArg;
        }
    };
    struct ActionQueueIterator
    {
        int ModId;
        ActionQueueType *pActionQueue;
        ActionEntry *pLastEntry;
        int CurrentPrio;

        ActionQueueIterator(ActionQueueType *); // 0x0094D600
        ~ActionQueueIterator();                 // 0x00956810

        const ActionEntry *getNext(); // 0x00956830
    };
    struct ActionQueueSessionIterator : public ActionQueueIterator
    {
        UInt SessionId;

        ActionQueueSessionIterator(ActionQueueType *, UInt sessionId);

        const ActionEntry *getNext();
    };
    ActionQueueType ActionQueue;

    // +0xA80 (GetTopMostEntity 0x0094E6D0).
    GTL::garray<GPtr<GFxCharacter> > TopmostLevelCharacters;
    // +0xA8C: the sprites that have a hit area (GFxSprite::SetHitArea
    // 0x0096BB70 adds and removes them; GetHitAreaIndex 0x00966C20 searches).
    GTL::garray<GPtr<GFxSprite> > SpritesWithHitArea;
    // +0xA98: the constructor's start time, 0x0041A9D0() / 1000; 0x0094EB80
    // subtracts it as 64 bits.
    UInt64 StartTimeMs;

    bool OnEventXmlsocketOndataCalled;
    bool OnEventXmlsocketOnxmlCalled;
    bool OnEventLoadProgressCalled;

    // +0xAA4 / +0xAB0: AddIntervalTimer 0x009559F0 appends here and returns the
    // incremented id.
    GTL::garray<GASIntervalTimer *> IntervalTimers;
    int LastIntervalTimerId;

    bool IsShowingRect;
    // +0xAB5 and +0xAB8: FillTabableArray builds the focus order. Advance and Restart invalidate it.
    bool TabableArrayInitialized;
    GTL::garray<GPtr<GFxASCharacter> > TabableArray;
    mutable GWeakPtr<GFxASCharacter> LastFocused;
    // +0xACC: Selection.modalClip (the setter 0x009BE260 passes it to
    // 0x00950D30); released as a GFxCharacterHandle.
    GPtr<GFxCharacterHandle> ModalClip;
    // +0xAD0 and +0xAD4: FinalizeProcessFocusKey saves these for InitFocusKeyInfo.
    UInt16 PreviousFocusKey;
    GRectF PreviousFocusRect;
    // +0xAE4..+0xAE7: the Selection properties disableFocusAutoRelease,
    // alwaysEnableArrowKeys, disableFocusRolloverEvent and disableFocusKeys
    // (setter 0x009BE260 stores 1 or 2, Bool3W's True/False; GFxSprite 0x00970350
    // tests +0xAE6 == 1).
    Bool3W DisableFocusAutoRelease;
    Bool3W AlwaysEnableFocusArrowKeys;
    Bool3W DisableFocusRolloverEvent;
    Bool3W DisableFocusKeys;

    // +0xAE8: 0x0094EF30 sets the color by tag only while this is false, then
    // sets it; +0xAE9: IsMovieFocused 0x0095B070.
    bool BackgroundSetByTag;
    bool MovieIsFocused;

    GFxIMECandidateListStyle *pIMECandidateListStyle;
#if defined(GFC_OS_WIN32) && !defined(GFC_NO_BUILTIN_KOREAN_IME) && !defined(GFC_NO_IME_SUPPORT)
    GFxIMEImm32Dll Imm32Dll;
#endif

    GFxMovieRoot();
    ~GFxMovieRoot();

    bool SetLevelMovie(SInt level, GFxSprite *psprite);

    bool ReleaseLevelMovie(SInt level);

    GFxSprite *GetLevelMovie(SInt level) const;

    GFxASCharacter *FindTarget(const GASString &path) const;

    static SInt ParseLevelName(const char *pname, const char **ptail, bool caseSensitive);

    void SetDragState(const DragState &stArg)
    {
        CurrentDragState = stArg;
    }
    void GetDragState(DragState *stArg)
    {
        *stArg = CurrentDragState;
    }
    void StopDrag()
    {
        CurrentDragState.pCharacter = NULL;
    }

    virtual void GetMouseState(UInt mouseIndex, Float *x, Float *y, UInt *buttons);
    const GFxMouseState *GetMouseState(UInt mouseIndex) const
    {
        if (mouseIndex >= MaxMouseStates)
            return NULL;
        return &MouseState[mouseIndex];
    }

    Float GetPixelScale() const
    {
        return PixelScale;
    }

    Float GetTimer() const
    {
        return TimeElapsed;
    }
    UInt64 GetASTimerMs() const; // 0x0094EB80
    Float GetFrameTime() const
    {
        return FrameTime;
    }

    GASString CreateNewInstanceName();

    GFxLoadQueueEntry *pLoadQueueHead;

    void AddLoadQueueEntry(GFxLoadQueueEntry *pentry);

    void AddLoadQueueEntry(const char *ptarget, const char *purl, GASEnvironment *env,
                           GFxLoadQueueEntry::LoadMethod method = GFxLoadQueueEntry::LM_None,
                           GASMovieClipLoader *pmovieClipLoader = NULL);
    void AddLoadQueueEntry(GFxASCharacter *ptarget, const char *purl,
                           GFxLoadQueueEntry::LoadMethod method = GFxLoadQueueEntry::LM_None,
                           GASMovieClipLoader *pmovieClipLoader = NULL);

    void AddVarLoadQueueEntry(const char *ptarget, const char *purl,
                              GFxLoadQueueEntry::LoadMethod method = GFxLoadQueueEntry::LM_None);
    void AddVarLoadQueueEntry(GFxASCharacter *ptarget, const char *purl,
                              GFxLoadQueueEntry::LoadMethod method = GFxLoadQueueEntry::LM_None);
    void AddVarLoadQueueEntry(GASLoadVarsObject *ploadVars, const char *purl,
                              GFxLoadQueueEntry::LoadMethod method = GFxLoadQueueEntry::LM_None);
    void AddCssLoadQueueEntry(GASObject *pcssobj, GFxASCSSFileLoader *pcssfileloader, const char *purl,
                              GFxLoadQueueEntry::LoadMethod method = GFxLoadQueueEntry::LM_None); // 0x00954820

    void ProcessLoadQueue();
    void ProcessLoadVars(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path);
    void ProcessLoadXML(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path); // 0x0094E2A0
    void ProcessLoadCSS(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path); // 0x0094E3B0

    void LoadVars(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &data, SInt fileLen); // 0x00955E30

    GFxSprite *CreateEmptySprite(GFxLoadStates *pls, SInt level); // 0x009558B0

    void ProcessLoadMovieClip(GFxLoadQueueEntry *pentry, GFxLoadStates *pls, const GFxString &level0Path);

    GFxLoadQueueEntryMT *pLoadQueueMTHead;
    void AddLoadQueueEntryMT(GFxLoadQueueEntry *pqueueEntry); // 0x00954080
    void AddMovieLoadQueueEntry(GFxLoadQueueEntry *pentry);

    typedef GFxLoader::FileFormatType FileFormatType;

    GFxMovieDefImpl *CreateImageMovieDef(GFxImageResource *pimageResource, bool bilinear, const char *purl,
                                         GFxLoadStates *pls = 0);

    bool GetLevel0Path(GFxString *ppath) const; // 0x0094E4C0

    void DoActions(); // 0x009569D0

    // 0x0094E020: CreateInstance calls it once the level-0 sprite is set: hands the global
    // context and a version-8 string context to state 0x1B when one is installed.
    void InitExtensions();

    // Called by Advance for each mouse after its entity is known: when the topmost
    // entity changed, sets that mouse's cursor to the entity's cursor type.
    void CheckMouseCursorType(UInt mouseIndex, GFxASCharacter *ptopMouseCharacter); // 0x00958050
    void ChangeMouseCursorType(UInt mouseIndex, UInt newCursorType);                // 0x00956C00

    void DoActionsForSession(UInt sessionId);

    ActionEntry *InsertEmptyAction(Priority rioArg = AP_Frame)
    {
        return ActionQueue.InsertEntry(rioArg);
    }
    bool HasActionEntry(const ActionEntry &entryArg, Priority rioArg = AP_Frame)
    {
        return ActionQueue.FindEntry(rioArg, entryArg) != NULL;
    }

    virtual void SetViewport(const GViewport &viewDesc);
    virtual void GetViewport(GViewport *pviewDesc) const; // 0x0094D620
    virtual void SetViewScaleMode(ScaleModeType);
    virtual ScaleModeType GetViewScaleMode() const
    {
        return ViewScaleMode;
    }
    virtual void SetViewAlignment(AlignType);
    virtual AlignType GetViewAlignment() const
    {
        return ViewAlignment;
    }
    virtual GRectF GetVisibleFrameRect() const
    {
        return TwipsToPixels(VisibleFrameRect);
    }
    virtual GRectF GetSafeRect() const
    {
        return SafeRect;
    }
    const GRectF &GetVisibleFrameRectInTwips() const
    {
        return VisibleFrameRect;
    }

    void UpdateViewport();

    virtual void SetMouseCursorCount(UInt nArg)
    {
        MouseCursorCount = (nArg <= MaxMouseStates) ? nArg : MaxMouseStates;
    }
    virtual UInt GetMouseCursorCount() const
    {
        return MouseCursorCount;
    }

    virtual void SetVerboseAction(bool verboseActionArg)
    {
        VerboseAction = verboseActionArg;
    }

    virtual void SetActionErrorsSuppress(bool suppressActionErrorsArg)
    {
        SuppressActionErrors = suppressActionErrorsArg;
    }

    virtual void SetBackgroundColor(const GColor colorArg)
    {
        BackgroundColor = colorArg;
    }
    virtual Float GetBackgroundAlpha() const
    {
        return BackgroundColor.GetAlpha() / 255.0f;
    }

    bool IsBackgroundSetByTag() const
    {
        return BackgroundSetByTag;
    }
    void SetBackgroundColorByTag(const GColor colorArg)
    {
        SetBackgroundColor(colorArg);
        BackgroundSetByTag = true;
    }

    virtual Float Advance(Float deltaT, UInt frameCatchUpCount);

    virtual UInt HandleEvent(const GFxEvent &event);
    virtual void NotifyMouseState(Float x, Float y, UInt buttons, UInt mouseIndex = 0);
    virtual bool HitTest(Float x, Float y,
                         HitTestType testCond = HitTest_Shapes); // 0x00950870

    virtual void *GetUserData() const
    {
        return UserData;
    }
    virtual void SetUserData(void *udArg)
    {
        UserData = udArg;
    }

    virtual bool AttachDisplayCallback(const char *pathToObject, void (*callback)(void *userPtr), void *userPtr);

    virtual void SetExternalInterfaceRetVal(const GFxValue &); // 0x0094EA90

    int AddIntervalTimer(GASIntervalTimer *timer);
    void ClearIntervalTimer(int timerId);
    void ShutdownTimers();

    virtual GFxMovieDef *GetMovieDef() const;

    virtual UInt GetCurrentFrame() const;
    virtual bool HasLooped() const;
    virtual void Restart();
    virtual void GotoFrame(UInt targetFrameNumber);
    virtual bool GotoLabeledFrame(const char *label, SInt offset = 0);

    virtual void Display();

    virtual void SetPlayState(PlayState s);
    virtual PlayState GetPlayState() const;
    virtual void SetVisible(bool visible);
    virtual bool GetVisible() const;

    virtual bool SetVariable(const char *ppathToVar, const GFxValue &value,
                             SetVarType setType = SV_Sticky); // 0x0095A3B0
    virtual bool GetVariable(GFxValue *pval,
                             const char *ppathToVar) const; // 0x00954AD0
    virtual bool SetVariableArray(SetArrayType type, const char *ppathToVar, UInt index, const void *pdata, UInt count,
                                  SetVarType setType = SV_Sticky); // 0x0095A510
    virtual bool SetVariableArraySize(const char *ppathToVar, UInt count,
                                      SetVarType setType = SV_Sticky); // 0x0095A990
    virtual unsigned GetVariableArraySize(const char *ppathToVar);     // 0x0094E8B0
    virtual bool GetVariableArray(SetArrayType type, const char *ppathToVar, UInt index, void *pdata,
                                  UInt count); // 0x00954C20

    virtual bool IsAvailable(const char *ppathToVar) const; // 0x0094D830

    virtual bool Invoke(const char *pmethodName, GFxValue *presult, const GFxValue *pargs, UInt numArgs); // 0x00956E80
    virtual bool Invoke(const char *pmethodName, GFxValue *presult, const char *pargFmt, ...);
    virtual bool InvokeArgs(const char *pmethodName, GFxValue *presult, const char *pargFmt,
                            va_list args); // 0x009571D0

    InvokeAliasInfo *ResolveInvokeAlias(const char *pstr); // 0x009560D0
    bool InvokeAlias(const char *pmethodName, const InvokeAliasInfo &alias, GASValue *presult,
                     UInt numArgs); // 0x00950A90
    bool InvokeAlias(const char *pmethodName, const InvokeAliasInfo &alias, GASValue *presult, const char *pargFmt,
                     va_list args); // 0x0094E9A0
    // ExternalInterface.addCallback (0x009CB4A0) registers an alias Invoke calls instead of a method name.
    void AddInvokeAlias(const GASString &alias, GFxCharacterHandle *pthisChar, GASObject *pthisObj,
                        const GASFunctionRef &func); // 0x0095B880

    void GFxValue2ASValue(const GFxValue &gfxVal,
                          GASValue *pdestVal) const; // 0x0094E7A0
    void ASValue2GFxValue(GASEnvironment *penv, const GASValue &value,
                          GFxValue *pdestVal) const; // 0x00954910

    void AddStickyVariable(const GASString &fullPath, const GASValue &val,
                           SetVarType setType); // 0x00958090
    void ResolveStickyVariables(GFxASCharacter *pcharacter);
    void ClearStickyVariables();

    GFxASCharacter *GetTopMostEntity(const GPointF &mousePos, bool testAll,
                                     const GFxASCharacter *ignoreMC = NULL); // 0x0094E6D0

    void OnMovieFocus(bool set);
    virtual bool IsMovieFocused() const
    {
        return MovieIsFocused;
    }

    virtual bool GetDirtyFlag(bool doReset = true);

    void SetDirtyFlag()
    {
        DirtyFlag = true;
    }

    virtual void SetNoInvisibleAdvanceFlag(bool fArg)
    {
        NoInvisibleAdvanceFlag = fArg;
    }
    virtual void ClearNoInvisibleAdvanceFlag()
    {
        SetNoInvisibleAdvanceFlag(false);
    }
    virtual bool IsNoInvisibleAdvanceFlagSet() const
    {
        return NoInvisibleAdvanceFlag;
    }

    virtual GFxSharedState *GetSharedImpl() const
    {
        return pSharedState.GetPtr();
    }

    virtual void SetSafeRect(const GRectF &rect)
    {
        SafeRect = rect;
    }

    virtual void SetBackgroundAlpha(Float alpha)
    {
        BackgroundColor.SetAlpha(GTL::gclamp<UByte>(UByte(alpha * 255.0), 0, 255));
    }

    GFxKeyboardState *GetKeyboardState() const
    {
        return pKeyboardState;
    }

  public: // the focus-key processing is driven from Selection.moveFocus too
    // 0x1C bytes on Advance's stack (0x00959A63): the constructor zeroes the
    // pointer at +0, the word at +0x18 and the byte at +0x1B and nothing else;
    // FinalizeProcessFocusKey 0x009533A0 reads the index at +4, four floats at
    // +8..+0x14 (the focus rectangle, copied to +0xAD4), the word at +0x18
    // (copied to +0xAD0) and the flag at +0x1B.
    struct ProcessFocusKeyInfo
    {
        GPtr<GFxASCharacter> CurFocused;
        int CurFocusIdx;
        GRectF PreviousRect;
        short PreviousKey;
        UInt8 ManualFocus;
        bool Initialized;

        ProcessFocusKeyInfo() : PreviousKey(0), Initialized(false)
        {
        }
    };

    void InitFocusKeyInfo(ProcessFocusKeyInfo *pfocusInfo); // 0x00952810
    void ProcessFocusKey(short keycode, GFxEvent::EventType event, const GFxSpecialKeysState &specialKeysState,
                         ProcessFocusKeyInfo *pfocusInfo);
    void FinalizeProcessFocusKey(ProcessFocusKeyInfo *pfocusInfo);
    void FillTabableArray(); // 0x00952740: sort by tab index or position once per frame

  public:
    void DisplayFocusRect(const GFxDisplayContext &context);

    void HideFocusRect();

    GPtr<GFxASCharacter> GetFocusedCharacter()
    {
        return GPtr<GFxASCharacter>(LastFocused);
    }

    bool IsFocused(const GFxASCharacter *chArg) const
    {
        GPtr<GFxASCharacter> lchVar = LastFocused;
        return lchVar.GetPtr() == chArg;
    }

    bool IsKeyboardFocused(const GFxASCharacter *chArg) const
    {
        return (IsFocused(chArg) && IsFocusRectShown());
    }

    void SetFocusTo(GFxASCharacter *);
    void SetModalClip(GFxSprite *pmovie); // 0x00950D30 (Selection.modalClip)
    GFxSprite *GetModalClip();            // 0x0094EB00 (Selection.modalClip)

    void ResetFocus()
    {
        LastFocused = NULL;
    }

    void QueueSetFocusTo(GFxASCharacter *ch, GFxASCharacter *ptopMostCh,
                         GFxFocusMovedType fmt = GFx_FocusMovedByKeyboard);

    void TransferFocus(GFxASCharacter *pNewFocus, GFxFocusMovedType fmt = GFx_FocusMovedByKeyboard);

    void SetKeyboardFocusTo(GFxASCharacter *);

    inline bool IsFocusRectShown() const
    {
        return IsShowingRect;
    }

    void ActivateFocusCapture();

    void AddTopmostLevelCharacter(GFxCharacter *);
    void RemoveTopmostLevelCharacter(GFxCharacter *);
    void DisplayTopmostLevelCharacters(GFxDisplayContext &context) const; // 0x0094EB40

    void SetIMECandidateListStyle(const GFxIMECandidateListStyle &st);

    void GetIMECandidateListStyle(GFxIMECandidateListStyle *pst) const;

#if defined(GFC_OS_WIN32) && !defined(GFC_NO_BUILTIN_KOREAN_IME) && !defined(GFC_NO_IME_SUPPORT)

    UInt HandleKoreanIME(const GFxIMEEvent &imeEvent);
#endif
};

GINLINE GFxMovieRoot::ActionEntry::ActionEntry()
{
    pNextEntry = 0;
    Type = Entry_None;
    pActionBuffer = 0;
    SessionId = 0;
}

GINLINE
GFxMovieRoot::ActionEntry::ActionEntry(const GFxMovieRoot::ActionEntry &src)
{
    pNextEntry = src.pNextEntry;
    Type = src.Type;
    pCharacter = src.pCharacter;
    pActionBuffer = src.pActionBuffer;
    EventId = src.EventId;
    Function = src.Function;
    CFunction = src.CFunction;
    FunctionParams = src.FunctionParams;
    SessionId = src.SessionId;
}

GINLINE const GFxMovieRoot::ActionEntry &GFxMovieRoot::ActionEntry::operator=(const GFxMovieRoot::ActionEntry &src)
{
    pNextEntry = src.pNextEntry;
    Type = src.Type;
    pCharacter = src.pCharacter;
    pActionBuffer = src.pActionBuffer;
    EventId = src.EventId;
    Function = src.Function;
    CFunction = src.CFunction;
    FunctionParams = src.FunctionParams;
    SessionId = src.SessionId;
    return *this;
}

GINLINE GFxMovieRoot::ActionEntry::ActionEntry(GFxASCharacter *pcharacter, GASActionBuffer *pbuffer)
{
    pNextEntry = 0;
    Type = Entry_Buffer;
    pCharacter = pcharacter->GetCharacterHandle();
    pActionBuffer = pbuffer;
    SessionId = 0;
}

GINLINE GFxMovieRoot::ActionEntry::ActionEntry(GFxASCharacter *pcharacter, const GFxEventId id)
{
    pNextEntry = 0;
    Type = Entry_Event;
    pCharacter = pcharacter->GetCharacterHandle();
    pActionBuffer = 0;
    EventId = id;
    SessionId = 0;
}

GINLINE GFxMovieRoot::ActionEntry::ActionEntry(GFxASCharacter *pcharacter, const GASFunctionRef &function,
                                               const GASValueArray *params)
{
    pNextEntry = 0;
    Type = Entry_Function;
    pCharacter = pcharacter->GetCharacterHandle();
    pActionBuffer = 0;
    Function = function;
    if (params)
        FunctionParams = *params;
    SessionId = 0;
}

GINLINE GFxMovieRoot::ActionEntry::ActionEntry(GFxASCharacter *pcharacter, const GASCFunctionPtr function,
                                               const GASValueArray *params)
{
    pNextEntry = 0;
    Type = Entry_CFunction;
    pCharacter = pcharacter->GetCharacterHandle();
    pActionBuffer = 0;
    CFunction = function;
    if (params)
        FunctionParams = *params;
    SessionId = 0;
}

GINLINE void GFxMovieRoot::ActionEntry::SetAction(GFxASCharacter *pcharacter, GASActionBuffer *pbuffer)
{
    Type = Entry_Buffer;
    pCharacter = pcharacter->GetCharacterHandle();
    pActionBuffer = pbuffer;
    EventId.Id = GFxEventId::Event_Invalid;
}

GINLINE void GFxMovieRoot::ActionEntry::SetAction(GFxASCharacter *pcharacter, const GFxEventId id)
{
    Type = Entry_Event;
    pCharacter = pcharacter->GetCharacterHandle();
    pActionBuffer = 0;
    EventId = id;
}

GINLINE void GFxMovieRoot::ActionEntry::SetAction(GFxASCharacter *pcharacter, const GASFunctionRef &function,
                                                  const GASValueArray *params)
{
    Type = Entry_Function;
    pCharacter = pcharacter->GetCharacterHandle();
    pActionBuffer = 0;
    Function = function;
    if (params)
        FunctionParams = *params;
}

GINLINE void GFxMovieRoot::ActionEntry::SetAction(GFxASCharacter *pcharacter, const GASCFunctionPtr function,
                                                  const GASValueArray *params)
{
    Type = Entry_CFunction;
    pCharacter = pcharacter->GetCharacterHandle();
    pActionBuffer = 0;
    CFunction = function;
    if (params)
        FunctionParams = *params;
}

GINLINE void GFxMovieRoot::ActionEntry::ClearAction()
{
    Type = Entry_None;
    pActionBuffer = 0;
    pCharacter = 0;
    Function.DropRefs();
    FunctionParams.resize(0);
}

GINLINE bool GFxMovieRoot::ActionEntry::operator==(const GFxMovieRoot::ActionEntry &e) const
{
    return Type == e.Type && pActionBuffer == e.pActionBuffer && pCharacter == e.pCharacter &&
           CFunction == e.CFunction && Function == e.Function && EventId == e.EventId;
}

class GFxDoublePrecisionGuard
{
    unsigned fpc;

  public:
    GFxDoublePrecisionGuard()
    {
#if defined(GFC_CC_MSVC) && defined(GFC_CPU_X86)
#if (GFC_CC_MSVC >= 1400)

        _controlfp_s(&fpc, 0, 0);

        unsigned _fpcVar;
        _controlfp_s(&_fpcVar, _PC_64, _MCW_PC);
#else

        fpc = _controlfp(0, 0);

        _controlfp(_PC_64, _MCW_PC);
#endif

#endif
    }

    ~GFxDoublePrecisionGuard()
    {
#if defined(GFC_CC_MSVC) && defined(GFC_CPU_X86)
#if (GFC_CC_MSVC >= 1400)

        unsigned _fpcVar;
        _controlfp_s(&_fpcVar, fpc, _MCW_PC);
#else
        _controlfp(fpc, _MCW_PC);
#endif

#endif
    }
};

#endif
