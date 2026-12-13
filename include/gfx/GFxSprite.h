#ifndef INC_GFXSPRITE_H
#define INC_GFXSPRITE_H

#include "GFxCharacter.h"
#include "GFxDlist.h"

#include "GFxMovieDef.h"

#include "GFxAction.h"
#include "GFxObjectProto.h"

#include "GFxDrawingContext.h"

class GFxSpriteDef;
class GFxSprite;
class GASMovieClipObject;
class GASMovieClipProto;

class GFxMovieRoot;

class GFxSpriteDef : public GFxTimelineIODef
{

    GFxMovieDataDef *pMovieDef;

    GFxStringHash<UInt> NamedFrames;
    int FrameCount;
    int LoadingFrame;

    GTL::garray<Frame> Playlist;

    GFxScale9Grid *pScale9Grid;
    // +0x30: zeroed in GFxSpriteDef::GFxSpriteDef (0x0096C670); GFx_SpriteLoader
    // (0x00910C80) allocates 0x34 bytes. AddFrameName (0x0096C980) sets bit 1, 2
    // or 4 for a "_up", "_down" or "_over" frame label; GFxSprite::OnEvent
    // (0x00967C90) tests them.
    UByte ButtonFrameFlags;

  public:
    GFxSpriteDef(GFxMovieDataDef *pmd);
    ~GFxSpriteDef();

    void InitEmptyClipDef();

    void Read(GFxLoadProcess *p, GFxResourceId charId);

    virtual GFxCharacter *CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id,
                                                  GFxMovieDefImpl *pbindingImpl);

    virtual Float GetWidth() const
    {
        return 1;
    }
    virtual Float GetHeight() const
    {
        return 1;
    }
    virtual bool DefPointTestLocal(const GPointF &pt, bool testShape = 0, const GFxCharacter *pinst = 0) const;

    virtual UInt GetFrameCount() const
    {
        return FrameCount;
    }
    virtual Float GetFrameRate() const
    {
        return pMovieDef->GetFrameRate();
    }
    virtual GRectF GetFrameRect() const
    {
        return GRectF(0, 0, 1, 1);
    }
    virtual UInt GetLoadingFrame() const
    {
        return LoadingFrame;
    }
    virtual UInt GetVersion() const
    {
        return pMovieDef->GetVersion();
    }
    virtual UInt GetSWFFlags() const
    {
        return pMovieDef->GetSWFFlags();
    }
    virtual UInt GetTagCount() const
    {
        return 0;
    }
    virtual UInt32 GetFileBytes() const
    {
        return pMovieDef->GetFileBytes();
    }
    virtual const char *GetFileURL() const
    {
        return pMovieDef->GetFileURL();
    }

    bool GetLabeledFrame(const char *labelArg, UInt *frameNumberArg, bool translateNumbersArg = 1)
    {
        return GFxMovieDataDef::TranslateFrameString(NamedFrames, labelArg, frameNumberArg, translateNumbersArg);
    }

    virtual void AddFrameName(const char *name, GFxLog *plog);
    virtual void SetLoadingPlaylistFrame(const Frame &frameArg)
    {
        GASSERT(Playlist[LoadingFrame].TagCount == 0);
        Playlist[LoadingFrame] = frameArg;
    }

    virtual const Frame GetPlaylist(int frameNumberArg) const
    {
        return Playlist[frameNumberArg];
    }
    virtual bool GetInitActions(Frame *frameArg, int frameNumberArg) const
    {
        GUNUSED2(frameNumberArg, frameArg);

        return false;
    }

    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_SpriteDef);
    }

    void SetScale9Grid(const GRectF &rArg)
    {
        if (pScale9Grid == 0)
            pScale9Grid = new GFxScale9Grid;
        *pScale9Grid = rArg;
    }

    UByte GetButtonFrameFlags() const
    {
        return ButtonFrameFlags;
    }
    const GFxScale9Grid *GetScale9Grid() const
    {
        return pScale9Grid;
    }
};

class GFxSprite : public GFxASCharacter
{
    typedef GFxMovie::PlayState PlayState;

    typedef GFxTimelineDef::Frame Frame;

    GPtr<GFxTimelineDef> pDef;
    GFxMovieRoot *pRoot;
    GFxScale9Grid *pScale9Grid;

    GFxDisplayList DisplayList;

    PlayState PlayStatePriv;
    UInt CurrentFrame;
    GTL::garray<bool> InitActionsExecuted;

    GASEnvironment ASEnvironment;

    SInt Level;

    struct GFxMovieDefRootNode *pRootNode;

    GPtr<GASMovieClipObject> ASMovieClipObj;

    GPtr<GFxDrawingContext> pDrawingAPI;

    union {
        GFxSprite *pMaskCharacter;
        GFxSprite *pMaskOwner;
    };

    enum
    {
        Flags_UpdateFrame = 0x1,
        Flags_HasLoopedPriv = 0x2,
        Flags_Unloaded = 0x4,
        Flags_OnEventLoadCalled = 0x8,

        Flags_LoadedSeparately = 0x10,
        Flags_LockRoot = 0x20
    };
    // The constructor 0x0096CA80 zeroes three more words at +0x1BC, +0x1C0,
    // +0x1C4 before the flag byte at +0x1C8 (the flags are updated at 0x0096CB84,
    // the Bool3W bytes sit at +0x1C9, +0x1CA and the mouse state at +0x1CC).
    // GetTopMostMouseEntity 0x0096B610 reads a sprite pointer at +0x1C0;
    // 0x00967580 reads +0x1C4. Every allocation pushes 0x1D0.
    // The renderer data set through rendererString / rendererFloat (0x14
    // bytes, allocated on first use).
    struct UserDataHolder : public GNewOverrideBase
    {
        GASString UserDataString;        // +0x00
        Float UserDataFloat;             // +0x04
        GRenderer::UserData RenUserData; // +0x08

        UserDataHolder(GASStringContext *psc); // 0x00964DC0
    };

    GPtr<GFxCharacterHandle> pHitArea;
    GFxSprite *pHitAreaHolder;
    UserDataHolder *pUserDataHolder;
    UByte Flags;

    Bool3W FocusEnabled;
    Bool3W TabChildren;

    void SetUpdateFrame(bool vArg = true)
    {
        Flags = (UByte)((vArg) ? (Flags | Flags_UpdateFrame) : (Flags & (~Flags_UpdateFrame)));
    }
    void SetHasLoopedPriv(bool vArg = true)
    {
        Flags = (UByte)((vArg) ? (Flags | Flags_HasLoopedPriv) : (Flags & (~Flags_HasLoopedPriv)));
    }
    void SetUnloaded(bool vArg = true)
    {
        Flags = (UByte)((vArg) ? (Flags | Flags_Unloaded) : (Flags & (~Flags_Unloaded)));
    }
    void SetOnEventLoadCalled(bool vArg = true)
    {
        Flags = (UByte)((vArg) ? (Flags | Flags_OnEventLoadCalled) : (Flags & (~Flags_OnEventLoadCalled)));
    }
    void SetLockRoot(bool vArg = true)
    {
        Flags = (UByte)((vArg) ? (Flags | Flags_LockRoot) : (Flags & (~Flags_LockRoot)));
    }
    void SetLoadedSeparately(bool vArg = true)
    {
        Flags = (UByte)((vArg) ? (Flags | Flags_LoadedSeparately) : (Flags & (~Flags_LoadedSeparately)));
    }

    bool IsUpdateFrame() const
    {
        return (Flags & Flags_UpdateFrame) != 0;
    }
    bool IsOnEventLoadCalled() const
    {
        return (Flags & Flags_OnEventLoadCalled) != 0;
    }
    bool IsLockRoot() const
    {
        return (Flags & Flags_LockRoot) != 0;
    }
    bool IsLoadedSeparately() const
    {
        return (Flags & Flags_LoadedSeparately) != 0;
    }

    void CloneInternalData(const GFxASCharacter *src);

    bool GetMember(GASEnvironment *penv, GASStringContext *psc, const GASString &name, GASValue *pval);

    GFxSprite *GetHitArea();       // 0x00966BF0
    SPInt GetHitAreaIndex() const; // 0x00966C20
    void SetDirtyFlag();

  public:
    void SetRendererString(GASString str); // 0x00965C90
    void SetRendererFloat(Float value);    // 0x00964E30

  private:
  public:
    enum MouseState
    {
        UP = 0,
        DOWN,
        OVER
    };
    MouseState MouseStatePriv;

  public:
    GFxSprite(GFxTimelineDef *pdef, GFxMovieDefImpl *pdefImpl, GFxMovieRoot *pr, GFxASCharacter *parent,
              GFxResourceId id, bool loadedSeparately = false);

    virtual ~GFxSprite();

    void ForceShutdown();

    void ClearDisplayList();

    void SetRootNodeLoadingStat(UInt bytesLoaded, UInt loadingFrame);

    virtual void OnIntervalTimer(void *timer);

    virtual GFxCharacterDef *GetCharacterDef() const
    {
        return pDef.GetPtr();
    }
    virtual GFxMovieDefImpl *GetResourceMovieDef() const;
    virtual GFxFontManager *GetFontManager() const;
    virtual GFxMovieRoot *GetMovieRoot() const;
    virtual GFxASCharacter *GetLevelMovie(SInt level) const;
    virtual GFxASCharacter *GetASRootMovie() const;
    virtual const GFxScale9Grid *GetScale9Grid() const
    {
        return pScale9Grid;
    }
    virtual void PropagateScale9GridExists();

    GASEnvironment *GetASEnvironment()
    {
        return &ASEnvironment;
    }
    const GASEnvironment *GetASEnvironment() const
    {
        return &ASEnvironment;
    }
    GASMovieClipObject *CreateASObject(); // 0x0096CFA0: the movie clip object, built on first use
    GASObject *GetASObject();             // slots 53 and 54 hold the one body (0x0096D010)
    GASObject *GetASObject() const;
    GINLINE GASMovieClipObject *GetMovieClipObject()
    {
        return ASMovieClipObj;
    }

    bool IsUnloaded() const
    {
        return (Flags & Flags_Unloaded) != 0;
    }

    virtual GRectF GetBounds(const Matrix &transform) const;
    virtual GRectF GetRectBounds(const Matrix &transform) const;

    UInt GetCurrentFrame() const
    {
        return CurrentFrame;
    }
    UInt GetFrameCount() const
    {
        return pDef->GetFrameCount();
    }
    UInt32 GetBytesLoaded() const;
    UInt GetLoadingFrame() const;

    inline SInt GetLevel() const
    {
        return Level;
    }
    void SetLevel(SInt level);
    inline bool IsLevelsMovie() const
    {
        return Level >= 0;
    }

    void ExecuteFrame0Events();

    bool GetLabeledFrame(const char *labelArg, UInt *frameNumberArg, bool translateNumbersArg = 1)
    {
        return pDef->GetLabeledFrame(labelArg, frameNumberArg, translateNumbersArg);
    }

    void SetPlayState(PlayState sArg)
    {
        PlayStatePriv = sArg;
    }
    PlayState GetPlayState() const
    {
        return PlayStatePriv;
    }

    void Restart();

    virtual bool HasLooped() const
    {
        return (Flags & Flags_HasLoopedPriv) != 0;
    }

    GINLINE int Transition(int a, int b) const
    {
        return (a << 2) | b;
    }

    virtual GFxASCharacter *GetTopMostMouseEntity(const GPointF &pt, bool testAll = false,
                                                  const GFxASCharacter *ignoreMC = NULL); // 0x0096B610

    void IncrementFrameAndCheckForLoop();

    virtual void AdvanceFrame(bool nextFrame, Float framePos);

    void ExecuteFrameTags(UInt frame, bool stateOnly = false, bool noRemove = false,
                          GFxActionPriority::Priority prio = GFxActionPriority::AP_Frame);

    void ExecuteInitActionFrameTags(UInt frame);

    void ExecuteFrameTagsReverse(UInt frame);

    GFxPlaceObject2 *FindPreviousPlaceObjectInfo(GFxCharPosInfo *ppos, UInt *pframe, int depth, GFxResourceId id,
                                                 UInt findPrevFlags);

    GFxPlaceObject2 *FindPreviousPlaceObject2(UInt *pframe, int depth, GFxResourceId id);

    void ExecuteRemoveTags(UInt frame);

    void GotoFrame(UInt targetFrameNumber);

    bool GotoLabeledFrame(const char *label, SInt offset = 0);

    void Display(GFxDisplayContext &context); // 0x00967580

    enum
    {
        FindPrev_AllowMove = 1,
        FindPrev_NeedMatrix = 2,
        FindPrev_NeedCXForm = 4,
        FindPrev_NeedBlend = 8,
        FindPrev_NeedFilters = 16
    };

    GFxCharacter *AddDisplayObject(const GFxCharPosInfo &pos, const GASString &name,
                                   const GTL::garray<GFxSwfEvent *> &eventHandlers, GASObjectInterface *pinitSource,
                                   bool replaceIfDepthIsOccupied, UInt createFrame = GFC_MAX_UINT,
                                   bool placeObject = false, GFxCharacterCreateInfo *pcharCreateOverride = 0,
                                   GFxASCharacter *origChar = 0); // 0x0096D730

    void MoveDisplayObject(const GFxCharPosInfo &pos);
    void ReplaceDisplayObject(const GFxCharPosInfo &pos, const GASString &name);
    void ReplaceDisplayObject(const GFxCharPosInfo &pos, GFxCharacter *ch, const GASString &name);

    void RemoveDisplayObject(SInt depth, GFxResourceId id);

    void RemoveDisplayObject()
    {
        GFxASCharacter::RemoveDisplayObject();
    }

    virtual bool ReplaceChildCharacterOnLoad(GFxASCharacter *poldChar, GFxASCharacter *pnewChar);
    virtual bool ReplaceChildCharacter(GFxASCharacter *poldChar, GFxASCharacter *pnewChar);

    GFxCharacter *GetCharacterAtDepth(int depth);

    GFxResourceId GetIdAtDepth(int depth);

    void ExecuteImportedInitActions(GFxMovieDefImpl *psourceMovie);

    void AddActionBuffer(GASActionBuffer *a, GFxActionPriority::Priority prio = GFxActionPriority::AP_Frame);

    static void SpriteSwapDepths(const GASFnCall &fn);

    SInt GetLargestDepthInUse() const
    {
        return DisplayList.GetLargestDepthInUse();
    }

    bool ActsAsButton() const;

    virtual UInt32 GetStandardMemberBitMask() const;

    virtual bool SetStandardMember(StandardMember member, const GASValue &val, bool opcodeFlag);
    virtual bool GetStandardMember(StandardMember member, GASValue *val, bool opcodeFlag) const;

    virtual bool GetMember(GASEnvironment *envArg, const GASString &nameArg, GASValue *valArg)
    {
        return GetMember(envArg, NULL, nameArg, valArg);
    }
    virtual bool DeleteMember(GASStringContext *psc, const GASString &name); // 0x00965400
    virtual void VisitMembers(GASStringContext *psc, MemberVisitor *pvisitor, UInt visitFlags = 0) const;
    virtual void SetStateChangeFlags(UInt8 flags); // 0x00966BA0 (GFxCharacter slot 39)
    virtual ObjectType GetObjectType() const
    {
        return Object_Sprite;
    }
    virtual bool SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val,
                              const GASPropFlags &flags = GASPropFlags());
    virtual bool GetMemberRaw(GASStringContext *scArg, const GASString &nameArg, GASValue *valArg)
    {
        return GetMember(NULL, scArg, nameArg, valArg);
    }

    virtual GFxASCharacter *GetRelativeTarget(const GASString &name, bool first_call);

    virtual void CallFrameActions(UInt frameNumber);

    virtual void PropagateMouseEvent(const GFxEventId &id); // 0x00966020
    virtual void PropagateKeyEvent(const GFxEventId &id, int *pkeyMask);

    virtual bool OnEvent(const GFxEventId &id);

    virtual void OnEventUnload();

    virtual bool OnKeyEvent(const GFxEventId &id, int *pkeyMask);

    virtual bool ExecuteBuffer(GASActionBuffer *pactionbuffer);

    virtual bool ExecuteEvent(const GFxEventId &id);

    virtual bool OnButtonEvent(const GFxEventId &id);

    virtual void OnEventLoad();

    virtual void OnEventXmlsocketOnxml();

    virtual void OnEventIntervalTimer();

    virtual void OnEventLoadProgress();

    bool Invoke(const char *methodName, GASValue *presult, UInt numArgs);
    bool InvokeArgs(const char *methodName, GASValue *presult, const char *methodArgFmt, va_list args);

    void SetHasButtonHandlers(bool has);

    virtual bool PointTestLocal(const GPointF &pt, UInt8 hitTestMask = 0) const;

    void CalcDisplayListHitTestMaskArray(GTL::garray<UByte> *phitTest, const GPointF &p, bool testShape) const;

    void NotifyMemberChanged(const GASString &name, const GASValue &val);

    virtual bool IsTabable() const;
    virtual void FillTabableArray(GTL::garray<GPtr<GFxASCharacter> > &array, bool *tabIndexed,
                                  Bool3W tabChildren = Bool3W());

    virtual bool IsFocusEnabled() const;

    virtual void OnGettingKeyboardFocus();

    virtual bool OnLosingKeyboardFocus(GFxASCharacter *newFocusCh, GFxFocusMovedType fmt);

    virtual void OnInsertionAsLevel(int level);

    UInt GetCursorType() const;

    void SetMask(GFxSprite *ch);
    GFxSprite *GetMask() const;

    void SetMaskOwner(GFxSprite *ch);
    GFxSprite *GetMaskOwner() const;

    void SetHitArea(GFxASCharacter *phitArea); // 0x0096BB70
    GFxSprite *GetHitAreaHolder() const
    {
        return pHitAreaHolder;
    }

    void SetScale9Grid(const GFxScale9Grid *gr);
    virtual void SetVisible(bool visible);

    void Clear();
    void SetNoFill();
    void SetNoLine();
    void SetLineStyle(Float lineWidth, UInt rgba = 0, bool hinting = false,
                      GFxLineStyle::LineStyle scaling = GFxLineStyle::LineScaling_Normal,
                      GFxLineStyle::LineStyle caps = GFxLineStyle::LineCap_Round,
                      GFxLineStyle::LineStyle joins = GFxLineStyle::LineJoin_Round, Float miterLimit = 3.0f);
    GFxFillStyle *BeginFill();
    GFxFillStyle *CreateLineComplexFill();
    void BeginFill(UInt rgba);
    void BeginBitmapFill(GFxFillType fillType, GFxImageResource *pimageRes, const Matrix &mtx);
    void EndFill();
    void MoveTo(Float x, Float y);
    void LineTo(Float x, Float y);
    void CurveTo(Float cx, Float cy, Float ax, Float ay);
    bool AcquirePath(bool newShapeFlag);
};

class GASMovieClipObject : public GASObject
{
    friend class GASMovieClipProto;

    GWeakPtr<GFxSprite> pSprite;

    void commonInit();

  protected:
    bool HasButtonHandlers;

    UByte DynButtonHandlerCount;

    void TrackMemberButtonHandler(GASStringContext *psc, const GASString &name, bool deleteFlag = 0);

    GASMovieClipObject(GASStringContext *scArg = 0) : GASObject()
    {
        GUNUSED(scArg);
        commonInit();
    }
    // Inlined into GASPrototype<GASMovieClipObject>'s constructor 0x0096D020 (Set__proto__, then commonInit).
    GASMovieClipObject(GASStringContext *psc, GASObject *pprototype) : GASObject()
    {
        Set__proto__(psc, pprototype);
        commonInit();
    }

  public:
    GASMovieClipObject(GASEnvironment *penv);                             // 0x00939DF0
    GASMovieClipObject(GASGlobalContext *gCtxtArg, GFxSprite *spriteArg); // 0x0096C8E0

    // vftable 0x00B4AF2C keeps GASObject::SetMember; the override is SetMemberRaw (slot 12).
    virtual bool SetMemberRaw(GASStringContext *psc, const GASString &name, const GASValue &val,
                              const GASPropFlags &flags = GASPropFlags()); // 0x0096A240

    virtual bool DeleteMember(GASStringContext *psc, const GASString &name);

    virtual void Set__proto__(GASStringContext *psc, GASObject *protoObj);

    bool ActsAsButton() const;

    GINLINE void SetHasButtonHandlers(bool has)
    {
        HasButtonHandlers = has;
    }

    virtual ObjectType GetObjectType() const
    {
        return Object_MovieClipObject;
    }

    GPtr<GFxSprite> GetSprite()
    {
        return pSprite;
    }

    void ForceShutdown();

    virtual GFxASCharacter *GetASCharacter()
    {
        return GPtr<GFxSprite>(pSprite).GetPtr();
    }
};

class GASMovieClipProto : public GASPrototype<GASMovieClipObject>
{
  public:
    GASMovieClipProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);
};

#endif
