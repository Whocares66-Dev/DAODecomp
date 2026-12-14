#ifndef INC_GFXCHARACTER_H
#define INC_GFXCHARACTER_H

#include "GTLTypes.h"
#include "GRefCount.h"
#include "GDebug.h"

#include "GRenderer.h"

#include "GFxLog.h"
#include "GFxPlayer.h"

#include "GFxObject.h"

#include "GTypes2DF.h"

#include "GCompoundShape.h"

#include "GFxCharacterDef.h"
#include "GFxScale9Grid.h"

class GFxCharacter;
class GFxASCharacter;
class GFxGenericCharacter;

class GFxPointTestCacheProvider;

class GFxSoundSample;

class GFxMovieRoot;
class GFxMovieDataDef;
class GFxMovieDefImpl;
class GASEnvironment;
struct GFxTextFilter;

enum GFxFocusMovedType
{
    GFx_FocusMovedByMouse = 1,
    GFx_FocusMovedByKeyboard = 2
};

class GFxCharacter : public GRefCountBase<GFxCharacter>, public GFxLogBase<GFxCharacter>
{
    friend class GFxConstShapeNoStyles;
    friend class GFxShapeNoStyles;

  public:
    typedef GRenderer::Matrix Matrix;
    typedef GRenderer::Cxform Cxform;
    typedef GRenderer::BlendType BlendType;

    typedef GASObjectInterface::ObjectType ObjectType;

  protected:
    // Layout from the exe: GFxCharacter ctor 0x0097B700 stores vftables at +0x00
    // and +0x10, Id +0x14, Depth +0x18 (-1), CreateFrame +0x1C (set by the
    // GFxASCharacter ctor 0x0097F7A0), Ratio +0x20, parent +0x24, Cxform ctor at
    // +0x28 (0x20 bytes), Matrix ctor at +0x48 (0x18 bytes), ClipDepth word at
    // +0x68 and Flags byte at +0x6A; size 0x6C (the GFxASCharacter ctor puts
    // GASObjectInterface at +0x6C).
    GFxResourceId Id;
    int Depth;
    UInt CreateFrame;
    Float Ratio;
    GFxASCharacter *pParent; // +0x24

    Cxform ColorTransform;
    Matrix Matrix_1;
    // The last point hit-tested and its result (Mask_PointTestMiss / Mask_PointTestHit in Flags).
    mutable Float PointTestX; // +0x60
    mutable Float PointTestY; // +0x64
    UInt16 ClipDepth;

    enum FlagMasks
    {
        Mask_Scale9GridExists = 0x1,
        Mask_TopmostLevel = 0x2,
        Mask_PointTestMiss = 0x4,
        Mask_PointTestHit = 0x8
    };
    mutable UInt8 Flags; // +0x6A, shared with the point test cache

    void SetTopmostLevelFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_TopmostLevel : Flags &= (~Mask_TopmostLevel);
    }
    void ClearTopmostLevelFlag()
    {
        SetTopmostLevelFlag(false);
    }
    void SetDirtyFlag();                                      // 0x0097B020
    bool CheckPointTestCache(Float x, Float y) const;         // 0x0097B2A0
    void InvalidatePointTestCache();                          // 0x0097B310
    void SetPointTestCache(Float x, Float y, bool hit) const; // 0x0097B2E0
    virtual void UpdateAlphaFlag()
    {
    }

  public:
    GFxCharacter(GFxASCharacter *pparent, GFxResourceId id);
    ~GFxCharacter() throw(); // 0x0097B780

    GFxResourceId GetId() const
    {
        return Id;
    }
    GFxASCharacter *GetParent() const
    {
        return pParent;
    }
    void SetParent(GFxASCharacter *arentArg)
    {
        pParent = arentArg;
    }
    int GetDepth() const
    {
        return Depth;
    }
    void SetDepth(int dArg)
    {
        Depth = dArg;
    }
    UInt GetCreateFrame() const
    {
        return CreateFrame;
    }
    void SetCreateFrame(UInt frameArg)
    {
        CreateFrame = frameArg;
    }
    const Matrix &GetMatrix() const
    {
        return Matrix_1;
    }
    void SetMatrix(const Matrix &mArg)
    {
        GASSERT(mArg.IsValid());
        Matrix_1 = mArg;
    }
    const Cxform &GetCxform() const
    {
        return ColorTransform;
    }
    void SetCxform(const Cxform &cxArg)
    {
        ColorTransform = cxArg;
        UpdateAlphaFlag();
    }
    void ConcatenateCxform(const Cxform &cxArg)
    {
        ColorTransform.Concatenate(cxArg);
        UpdateAlphaFlag();
    }
    void ConcatenateMatrix(const Matrix &mArg)
    {
        Matrix_1.Prepend(mArg);
    }
    Float GetRatio() const
    {
        return Ratio;
    }
    void SetRatio(Float fArg)
    {
        Ratio = fArg;
    }
    UInt16 GetClipDepth() const
    {
        return ClipDepth;
    }
    void SetClipDepth(UInt16 dArg)
    {
        ClipDepth = dArg;
    }

    void SetScale9GridExists(bool vArg)
    {
        (vArg) ? Flags |= Mask_Scale9GridExists : Flags &= (~Mask_Scale9GridExists);
    }
    bool DoesScale9GridExist() const
    {
        return (Flags & Mask_Scale9GridExists) != 0;
    }
    bool IsTopmostLevelFlagSet() const
    {
        return (Flags & Mask_TopmostLevel) != 0;
    }

    virtual const GASString &GetName() const;
    virtual bool GetVisible() const
    {
        return true;
    }
    virtual BlendType GetBlendMode() const
    {
        return GRenderer::Blend_None;
    }
    virtual bool GetAcceptAnimMoves() const
    {
        return true;
    }

    virtual void SetAcceptAnimMoves(bool acceptArg)
    {
        GUNUSED(acceptArg);
        GASSERT(0);
    }
    virtual void SetBlendMode(BlendType blendArg)
    {
        GUNUSED(blendArg);
        GASSERT(blendArg == GRenderer::Blend_None);
    }
    virtual void SetFilters(const GFxTextFilter &)
    {
    }

    virtual void SetName(const GASString &nameArg)
    {
        GFC_DEBUG_WARNING1(1, "GFxCharacter::SetName('%s') called on a non-scriptable character", nameArg.ToCStr());
        GUNUSED(nameArg);
    }

    void GetWorldMatrix(Matrix *pmat) const;
    void GetWorldCxform(Cxform *pcxform) const;
    void GetLevelMatrix(Matrix *pmat) const;

    Matrix GetWorldMatrix() const
    {
        Matrix mVar;
        GetWorldMatrix(&mVar);
        return mVar;
    }
    Cxform GetWorldCxform() const
    {
        Cxform mVar;
        GetWorldCxform(&mVar);
        return mVar;
    }
    Matrix GetLevelMatrix() const
    {
        Matrix mVar;
        GetLevelMatrix(&mVar);
        return mVar;
    }

    GRenderer::BlendType GetActiveBlendMode() const;

    virtual GRectF GetBounds(const Matrix &tArg) const
    {
        GUNUSED(tArg);
        return GRectF(0);
    }
    virtual GRectF GetRectBounds(const Matrix &tArg) const
    {
        GUNUSED(tArg);
        return GRectF(0);
    }

    GINLINE GRectF GetWorldBounds() const
    {
        return GetBounds(GetWorldMatrix());
    }
    GINLINE GRectF GetLevelBounds() const
    {
        return GetBounds(GetLevelMatrix());
    }

    GFxScale9GridInfo *CreateScale9Grid(Float pixelScale) const;
    GFxScale9GridInfo *GetScale9GridInfo(Float pixelScale) const; // 0x0097B7A0

    enum HitTestMask
    {
        HitTest_TestShape = 1,
        HitTest_IgnoreInvisible = 2
    };
    virtual bool PointTestLocal(const GPointF &ptArg, UInt8 hitTestMaskArg = 0) const
    {
        GUNUSED2(ptArg, hitTestMaskArg);
        return false;
    }

    virtual GFxASCharacter *GetTopMostMouseEntity(const GPointF &ptArg, bool testAllArg = false,
                                                  const GFxASCharacter *ignoreMCArg = NULL)
    {
        GUNUSED3(ptArg, testAllArg, ignoreMCArg);
        return NULL;
    }

    virtual const GFxScale9Grid *GetScale9Grid() const
    {
        return 0;
    }
    virtual void PropagateScale9GridExists()
    {
    }

    virtual GFxMovieRoot *GetMovieRoot() const;

    virtual GFxCharacterDef *GetCharacterDef() const = 0;

    virtual GFxMovieDefImpl *GetResourceMovieDef() const;

    virtual class GFxFontManager *GetFontManager() const;

    virtual GFxASCharacter *GetLevelMovie(SInt levelArg) const;

    virtual GFxASCharacter *GetASRootMovie() const;

    UInt GetVersion() const;
    GINLINE bool IsCaseSensitive() const
    {
        return GetVersion() > 6;
    }

    virtual GASEnvironment *GetASEnvironment();
    virtual const GASEnvironment *GetASEnvironment() const; // 0x0097B1D0

    virtual void Display(GFxDisplayContext &)
    {
    }

    virtual void Restart()
    {
    }

    virtual void AdvanceFrame(bool nextFrameArg, Float framePosArg = 0.0f)
    {
        GUNUSED2(nextFrameArg, framePosArg);
    }

    virtual bool OnEvent(const GFxEventId &idArg)
    {
        GUNUSED(idArg);
        return false;
    }

    virtual void OnEventLoad()
    {
        OnEvent(GFxEventId::Event_Load);
    }

    virtual void OnEventUnload();

    virtual bool OnKeyEvent(const GFxEventId &idArg, int *keyMaskArg)
    {
        GUNUSED(keyMaskArg);
        return OnEvent(idArg);
    }

    virtual bool OnCharEvent(UInt32 wcharCodeArg)
    {
        GUNUSED(wcharCodeArg);
        return false;
    }

    virtual bool OnMouseWheelEvent(int mwDeltaArg)
    {
        GUNUSED(mwDeltaArg);
        return false;
    }

    virtual void PropagateMouseEvent(const GFxEventId &idArg)
    {
        OnEvent(idArg);
    }

    enum KeyMask
    {
        KeyMask_KeyPress = 1,
        KeyMask_onKeyDown = 2,
        KeyMask_onKeyUp = 4,
        KeyMask_onClipEvent_keyDown = 8,
        KeyMask_onClipEvent_keyUp = 16,
        KeyMask_FocusedItemHandled = 0x20
    };
    virtual void PropagateKeyEvent(const GFxEventId &idArg, int *keyMaskArg)
    {
        OnKeyEvent(idArg, keyMaskArg);
    }

    virtual GFxLog *GetLog() const;
    virtual bool IsVerboseAction() const;
    virtual bool IsVerboseActionErrors() const;

    virtual ObjectType GetObjectType() const
    {
        return GASObjectInterface::Object_BaseCharacter;
    }
    GINLINE bool IsASCharacter() const
    {
        return GASObjectInterface::IsTypeASCharacter(GetObjectType());
    }
    GFxASCharacter *ToASCharacter();

    virtual bool IsUsedAsMask() const
    {
        return false;
    }

    // slots 39 and 40 of the exe's vftable (0x00B4E71C, 41 slots): Stub::NoOp_4
    // 0x00455850 and Stub::ReturnFalse 0x005C5E80; the game's build has no
    // virtual GetPointTestCacheProvider there (that would be a ReturnZero stub)
    virtual void SetStateChangeFlags(UInt8)
    {
    }
    virtual UInt8 GetStateChangeFlags()
    {
        return 0;
    }
    const GFxPointTestCacheProvider *GetPointTestCacheProvider() const
    {
        return NULL;
    }
};

class GFxCharacterHandle : public GNewOverrideBase
{
    friend class GFxASCharacter;

    SInt RefCount;
    GFxASCharacter *pCharacter;

    GASString Name;

    GASString NamePath;

    void ReleaseCharacter();

  public:
    GFxCharacterHandle(const GASString &pname, GFxASCharacter *pparent, GFxASCharacter *pcharacter = 0);

    ~GFxCharacterHandle();

    GINLINE const GASString &GetName() const
    {
        return Name;
    }
    GINLINE const GASString &GetNamePath() const
    {
        return NamePath;
    }
    GINLINE GFxASCharacter *GetCharacter() const
    {
        return pCharacter;
    }

    GFxASCharacter *ResolveCharacter(GFxMovieRoot *poot) const;

    GINLINE void AddRef()
    {
        RefCount++;
    }
    GINLINE void Release(UInt flags = 0)
    {
        GUNUSED(flags);
        RefCount--;
        if (RefCount <= 0)
            delete this;
    }

    void ChangeName(const GASString &pname, GFxASCharacter *pparent);
};

class GFxASCharacter : public GFxCharacter, public GASObjectInterface
{
    friend class GFxLoadQueueEntryMT_LoadMovie;

  protected:
    GPtr<GFxMovieDefImpl> pDefImpl;

    mutable GPtr<GFxCharacterHandle> pNameHandle;
    BlendType BlendMode;
    int TabIndex;

    struct GeomDataType : public GNewOverrideBase
    {
        int X, Y;
        Double XScale, YScale;
        Double Rotation;
        Matrix OrigMatrix;

        GeomDataType()
        {
            X = Y = 0;
            Rotation = 0;
            XScale = YScale = 100;
        }
    } *pGeomData;

    typedef GTL::garray<GASValue> EventsArray;
    GTL::ghash<GFxEventId, EventsArray, GFxEventIdHashFunctor> EventHandlers;

    enum FlagMasks
    {
        Mask_Visible = 0x1,
        Mask_Alpha0 = 0x2,
        Mask_NoAdvanceLocal = 0x4,
        Mask_NoAdvanceGlobal = 0x8,
        Mask_Enabled = 0x10,
        Mask_TabEnabled = 0x60,
        Mask_FocusRect = 0x180,
        Mask_UseHandCursor = 0x600,
        Mask_HitTestDisable = 0x800,
        Mask_AcceptAnimMoves = 0x1000,
        Mask_TrackAsMenu = 0x2000,
        Mask_InstanceBasedName = 0x4000,
        Mask_UsedAsMask = 0x8000
    };
    UInt16 Flags;
    UInt8 StateChangeFlags; // set through SetStateChangeFlags (slot 39), read by GetStateChangeFlags (slot 40)
    UByte RollOverCnt;

  public:
    UInt IncrementRollOverCnt()
    {
        return RollOverCnt++;
    }
    UInt DecrementRollOverCnt()
    {
        return (RollOverCnt != 0) ? --RollOverCnt : ~0u;
    }
    UByte GetRollOverCnt() const
    {
        return RollOverCnt;
    }

  protected:
    void SetVisibleFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_Visible : Flags &= (~Mask_Visible);
    }
    void ClearVisibleFlag()
    {
        SetVisibleFlag(false);
    }
    bool IsVisibleFlagSet() const
    {
        return (Flags & Mask_Visible) != 0;
    }

    void SetAlpha0Flag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_Alpha0 : Flags &= (~Mask_Alpha0);
    }
    void ClearAlpha0Flag()
    {
        SetAlpha0Flag(false);
    }
    bool IsAlpha0FlagSet() const
    {
        return (Flags & Mask_Alpha0) != 0;
    }

    void SetNoAdvanceLocalFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_NoAdvanceLocal : Flags &= (~Mask_NoAdvanceLocal);
    }
    void ClearNoAdvanceLocalFlag()
    {
        SetNoAdvanceLocalFlag(false);
    }
    bool IsNoAdvanceLocalFlagSet() const
    {
        return (Flags & Mask_NoAdvanceLocal) != 0;
    }

    bool IsAdvanceDisabled() const
    {
        return (Flags & (Mask_NoAdvanceLocal | Mask_NoAdvanceGlobal)) != 0;
    }

    void SetNoAdvanceGlobalFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_NoAdvanceGlobal : Flags &= (~Mask_NoAdvanceGlobal);
    }
    void ClearNoAdvanceGlobalFlag()
    {
        SetNoAdvanceGlobalFlag(false);
    }
    bool IsNoAdvanceGlobalFlagSet() const
    {
        return (Flags & Mask_NoAdvanceGlobal) != 0;
    }

    void SetAcceptAnimMovesFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_AcceptAnimMoves : Flags &= (~Mask_AcceptAnimMoves);
    }
    void ClearAcceptAnimMovesFlag()
    {
        SetAcceptAnimMovesFlag(false);
    }
    bool IsAcceptAnimMovesFlagSet() const
    {
        return (Flags & Mask_AcceptAnimMoves) != 0;
    }

    void SetTrackAsMenuFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_TrackAsMenu : Flags &= (~Mask_TrackAsMenu);
    }
    void ClearTrackAsMenuFlag()
    {
        SetTrackAsMenuFlag(false);
    }
    bool IsTrackAsMenuFlagSet() const
    {
        return (Flags & Mask_TrackAsMenu) != 0;
    }

    void SetEnabledFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_Enabled : Flags &= (~Mask_Enabled);
    }
    void ClearEnabledFlag()
    {
        SetEnabledFlag(false);
    }
    bool IsEnabledFlagSet() const
    {
        return (Flags & Mask_Enabled) != 0;
    }

    void SetInstanceBasedNameFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_InstanceBasedName : Flags &= (~Mask_InstanceBasedName);
    }
    void ClearInstanceBasedNameFlag()
    {
        SetInstanceBasedNameFlag(false);
    }
    bool IsInstanceBasedNameFlagSet() const
    {
        return (Flags & Mask_InstanceBasedName) != 0;
    }

    void SetTabEnabledFlag(bool vArg = true)
    {
        (vArg) ? (Flags |= Mask_TabEnabled)
               : Flags = UInt16((Flags & (~Mask_TabEnabled)) | ((Mask_TabEnabled - 1) & Mask_TabEnabled));
    }
    void ClearTabEnabledFlag()
    {
        SetTabEnabledFlag(false);
    }
    void UndefineTabEnabledFlag()
    {
        Flags &= (~Mask_TabEnabled);
    }
    bool IsTabEnabledFlagDefined() const
    {
        return (Flags & Mask_TabEnabled) != 0;
    }
    bool IsTabEnabledFlagTrue() const
    {
        return (Flags & Mask_TabEnabled) == Mask_TabEnabled;
    }
    bool IsTabEnabledFlagFalse() const
    {
        return IsTabEnabledFlagDefined() && !IsTabEnabledFlagTrue();
    }

    void SetFocusRectFlag(bool vArg = true)
    {
        (vArg) ? (Flags |= Mask_FocusRect)
               : Flags = UInt16((Flags & (~Mask_FocusRect)) | ((Mask_FocusRect - 1) & Mask_FocusRect));
    }
    void ClearFocusRectFlag()
    {
        SetFocusRectFlag(false);
    }
    void UndefineFocusRectFlag()
    {
        Flags &= (~Mask_FocusRect);
    }
    bool IsFocusRectFlagDefined() const
    {
        return (Flags & Mask_FocusRect) != 0;
    }
    bool IsFocusRectFlagTrue() const
    {
        return (Flags & Mask_FocusRect) == Mask_FocusRect;
    }
    bool IsFocusRectFlagFalse() const
    {
        return IsFocusRectFlagDefined() && !IsFocusRectFlagTrue();
    }

    void SetUseHandCursorFlag(bool vArg = true)
    {
        (vArg) ? (Flags |= Mask_UseHandCursor)
               : Flags = UInt16((Flags & (~Mask_UseHandCursor)) | ((Mask_UseHandCursor - 1) & Mask_UseHandCursor));
    }
    void ClearUseHandCursorFlag()
    {
        SetUseHandCursorFlag(false);
    }
    void UndefineUseHandCursorFlag()
    {
        Flags &= (~Mask_UseHandCursor);
    }
    bool IsUseHandCursorFlagDefined() const
    {
        return (Flags & Mask_UseHandCursor) != 0;
    }
    bool IsUseHandCursorFlagTrue() const
    {
        return (Flags & Mask_UseHandCursor) == Mask_UseHandCursor;
    }
    bool IsUseHandCursorFlagFalse() const
    {
        return IsUseHandCursorFlagDefined() && !IsUseHandCursorFlagTrue();
    }

    void SetHitTestDisableFlag(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_HitTestDisable : Flags &= (~Mask_HitTestDisable);
    }
    void ClearHitTestDisableFlag()
    {
        SetHitTestDisableFlag(false);
    }
    bool IsHitTestDisableFlagSet() const
    {
        return (Flags & Mask_HitTestDisable) != 0;
    }

    void SetUsedAsMask(bool vArg = true)
    {
        (vArg) ? Flags |= Mask_UsedAsMask : Flags &= (~Mask_UsedAsMask);
    }
    void ClearUsedAsMask()
    {
        SetUsedAsMask(false);
    }
    bool IsUsedAsMask() const
    {
        return (Flags & Mask_UsedAsMask) != 0;
    }

    void (*pDisplayCallback)(void *);
    void *DisplayCallbackUserPtr;

    GeomDataType &GetGeomData(GeomDataType &) const;
    void SetGeomData(const GeomDataType &);

    void UpdateAlphaFlag();

  public:
    typedef GASObjectInterface::ObjectType ObjectType;

    GFxASCharacter(GFxMovieDefImpl *pbindingDefImpl, GFxASCharacter *pparent, GFxResourceId id);
    ~GFxASCharacter();

    virtual BlendType GetBlendMode() const
    {
        return BlendMode;
    }
    virtual void SetBlendMode(BlendType blendArg)
    {
        BlendMode = blendArg;
        SetDirtyFlag();
    }
    virtual void SetName(const GASString &name);
    virtual const GASString &GetName() const;
    virtual void SetVisible(bool visibleArg)
    {
        SetVisibleFlag(visibleArg);
        SetDirtyFlag();
    }
    virtual bool GetVisible() const
    {
        return IsVisibleFlagSet();
    }
    bool IsDisplayable() const
    {

        return ((Flags & (Mask_Visible | Mask_Alpha0)) == Mask_Visible || (Flags & Mask_UsedAsMask));
    }

    virtual void SetAcceptAnimMoves(bool accept);
    virtual bool GetAcceptAnimMoves() const
    {
        return IsAcceptAnimMovesFlagSet();
    }

    GINLINE bool GetTrackAsMenu() const
    {
        return IsTrackAsMenuFlagSet();
    }
    GINLINE bool GetEnabled() const
    {
        return IsEnabledFlagSet();
    }

    GINLINE bool HasInstanceBasedName() const
    {
        return IsInstanceBasedNameFlagSet();
    }

    void GetAbsolutePath(GFxString *ppath) const;
    GFxCharacterHandle *GetCharacterHandle() const;

    virtual GASGlobalContext *GetGC() const;

    virtual bool IsTabable() const = 0;
    inline bool IsTabIndexed() const
    {
        return TabIndex > 0;
    }
    inline int GetTabIndex() const
    {
        return TabIndex;
    }

    virtual bool IsFocusRectEnabled() const;

    virtual bool IsFocusEnabled() const
    {
        return true;
    }

    virtual bool DoesAcceptMouseFocus() const
    {
        return false;
    }
    virtual void FillTabableArray(GTL::garray<GPtr<GFxASCharacter> > &, bool *, Bool3W = Bool3W())
    {
    }

    virtual void OnEventUnload();
    enum FocusEventType
    {
        KillFocus,
        SetFocus
    };

    virtual void OnFocus(FocusEventType event, GFxASCharacter *oldOrNewFocusCh, GFxFocusMovedType fmt);

    virtual void OnGettingKeyboardFocus()
    {
    }

    virtual bool OnLosingKeyboardFocus(GFxASCharacter *newFocusChArg,
                                       GFxFocusMovedType fmtArg = GFx_FocusMovedByKeyboard)
    {
        GUNUSED2(newFocusChArg, fmtArg);
        return true;
    }

    virtual GRectF GetFocusRect() const
    {
        return GetBounds(GRenderer::Matrix());
    }

    virtual void CloneInternalData(const GFxASCharacter *src);

    bool HasEventHandler(const GFxEventId &id) const;
    bool InvokeEventHandler(GASEnvironment *penv, const GFxEventId &id);
    void SetSingleEventHandler(const GFxEventId &id, const GASValue &method);
    void SetEventHandlers(const GFxEventId &id, const GASValue &method);

    virtual GASObject *GetASObject()
    {
        return NULL;
    }
    virtual GASObject *GetASObject() const
    {
        return NULL;
    }
    virtual bool OnButtonEvent(const GFxEventId &idArg)
    {
        return OnEvent(idArg);
    }

    virtual GFxASCharacter *GetRelativeTarget(const GASString &nameArg, bool first_callArg)
    {
        GUNUSED2(nameArg, first_callArg);
        return 0;
    }

    virtual void SetDisplayCallback(void (*callbackArg)(void *), void *userPtrArg)
    {
        pDisplayCallback = callbackArg;
        DisplayCallbackUserPtr = userPtrArg;
    }
    virtual void DoDisplayCallback() // 0x0091FD40
    {
        if (pDisplayCallback)
            pDisplayCallback(DisplayCallbackUserPtr);
    }

    void DoMouseDrag();

    static void CharacterGetDepth(const GASFnCall &fn);

    enum StandardMember
    {
        M_InvalidMember = -1,

        M_x = 0,
        M_BuiltInProperty_Begin = M_x,
        M_y = 1,
        M_xscale = 2,
        M_yscale = 3,
        M_currentframe = 4,
        M_totalframes = 5,
        M_alpha = 6,
        M_visible = 7,
        M_width = 8,
        M_height = 9,
        M_rotation = 10,
        M_target = 11,
        M_framesloaded = 12,
        M_name = 13,
        M_droptarget = 14,
        M_url = 15,
        M_highquality = 16,
        M_focusrect = 17,
        M_soundbuftime = 18,

        M_quality = 19,
        M_xmouse = 20,
        M_ymouse = 21,
        M_BuiltInProperty_End = M_ymouse,

        M_parent = 22,
        M_blendMode = 23,
        M_cacheAsBitmap = 24,
        M_filters = 25,
        M_enabled = 26,
        M_trackAsMenu = 27,
        M_lockroot = 28,
        M_tabEnabled = 29,
        M_tabIndex = 30,
        M_useHandCursor = 31,
        M_SharedPropertyEnd = M_useHandCursor,

        M_menu,

        M_focusEnabled,
        M_tabChildren,
        M_transform,
        M_scale9Grid,
        M_hitArea,

        M_text,
        M_textWidth,
        M_textHeight,
        M_textColor,
        M_length,
        M_html,
        M_htmlText,
        M_styleSheet,
        M_autoSize,
        M_wordWrap,
        M_multiline,
        M_border,
        M_variable,
        M_selectable,
        M_embedFonts,
        M_antiAliasType,
        M_hscroll,
        M_scroll,
        M_maxscroll,
        M_maxhscroll,
        M_background,
        M_backgroundColor,
        M_borderColor,
        M_bottomScroll,
        M_type,
        M_maxChars,
        M_condenseWhite,
        M_mouseWheelEnabled,

        M_password,

        M_shadowStyle,
        M_shadowColor,
        M_hitTestDisable,
        M_noTranslate,
        M_caretIndex,
        M_numLines,
        M_verticalAutoSize,
        M_fontScaleFactor,
        M_verticalAlign,
        M_textAutoSize,
        M_useRichTextClipboard,
        M_alwaysShowSelection,
        M_selectionBeginIndex,
        M_selectionEndIndex,
        M_selectionBkgColor,
        M_selectionTextColor,
        M_inactiveSelectionBkgColor,
        M_inactiveSelectionTextColor,
        M_noAutoSelection,
        M_disableIME,
        M_topmostLevel,
        M_noAdvance,

        M_autoFit,
        M_blurX,
        M_blurY,
        M_blurStrength,
        M_outline,

        M_shadowAlpha,
        M_shadowAngle,
        M_shadowBlurX,
        M_shadowBlurY,
        M_shadowDistance,
        M_shadowHideObject,
        M_shadowKnockOut,
        M_shadowQuality,
        M_shadowStrength,
        M_shadowOutline,

        // "$version" (0x68): the player version string of a level movie
        // (GFxSprite::GetMember 0x00966320).
        M_version,

        M_StandardMemberCount,

        M_BitMask_PhysicalMembers = (1 << M_x) | (1 << M_y) | (1 << M_xscale) | (1 << M_yscale) | (1 << M_rotation) |
                                    (1 << M_width) | (1 << M_height) | (1 << M_alpha),

        M_BitMask_CommonMembers = (1 << M_visible) | (1 << M_parent) | (1 << M_name)
    };

    virtual UInt32 GetStandardMemberBitMask() const
    {
        return 0;
    }

    StandardMember GetStandardMemberConstant(const GASString &newname) const;
    static bool IsStandardMember(const GASString &memberName, GASString *pcaseInsensitiveName = 0); // 0x0097BA20

    static void InitStandardMembers(GASGlobalContext *pcontext);

    virtual bool SetStandardMember(StandardMember member, const GASValue &val, bool opcodeFlag);
    virtual bool GetStandardMember(StandardMember member, GASValue *val, bool opcodeFlag) const;

    virtual bool SetMember(GASEnvironment *penv, const GASString &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());
    virtual bool SetMember(GASEnvironment *penv, const GASValue &name, const GASValue &val,
                           const GASPropFlags &flags = GASPropFlags());
    virtual bool GetMember(GASEnvironment *envArg, const GASString &nameArg, GASValue *valArg)
    {
        GUNUSED3(envArg, nameArg, valArg);
        GASSERT(0);
        return false;
    }
    virtual bool GetMember(GASEnvironment *penv, const GASValue &name, GASValue *val);
    virtual void VisitMembers(GASStringContext *psc, MemberVisitor *pvisitor, UInt visitFlags = 0) const;
    virtual bool DeleteMember(GASStringContext *psc, const GASString &name);
    virtual bool SetMemberFlags(GASStringContext *psc, const GASString &name, const UByte flags);
    virtual bool HasMember(GASStringContext *psc, const GASString &name, bool inclPrototypes);

    virtual bool SetMemberRaw(GASStringContext *scArg, const GASString &nameArg, const GASValue &valArg,
                              const GASPropFlags &flagsArg = GASPropFlags())
    {
        GUNUSED(scArg);
        return SetMember(GetASEnvironment(), nameArg, valArg, flagsArg);
    }
    virtual bool GetMemberRaw(GASStringContext *scArg, const GASString &nameArg, GASValue *valArg)
    {
        GUNUSED(scArg);
        return GetMember(GetASEnvironment(), nameArg, valArg);
    }

    virtual bool FindMember(GASStringContext *psc, const GASString &name, GASMember *pmember);
    virtual bool InstanceOf(GASEnvironment *penv, const GASObject *prototype,
                            bool inclInterfaces = true) const; // 0x0097BD60
    virtual bool Watch(GASStringContext *psc, const GASString &prop, const GASFunctionRef &callback,
                       const GASValue &userData);
    virtual bool Unwatch(GASStringContext *psc, const GASString &prop);

    virtual void Set__proto__(GASStringContext *psc, GASObject *protoObj);

    void SetProtoToPrototypeOf(GASObjectInterface *psrcObj);

    virtual ObjectType GetObjectType() const
    {
        return GFxCharacter::GetObjectType();
    }
    GINLINE bool IsASCharacter() const
    {
        return GASObjectInterface::IsASCharacter();
    }
    GINLINE GFxASCharacter *ToASCharacter()
    {
        return GASObjectInterface::ToASCharacter();
    }

    GFxASCharacter *CloneDisplayObject(const GASString &newname, SInt depth, GASObjectInterface *psource);

    void RemoveDisplayObject();

    virtual bool ReplaceChildCharacterOnLoad(GFxASCharacter *oldCharArg, GFxASCharacter *newCharArg)
    {
        GUNUSED2(oldCharArg, newCharArg);
        return 0;
    }

    virtual bool ReplaceChildCharacter(GFxASCharacter *oldCharArg, GFxASCharacter *newCharArg)
    {
        GUNUSED2(oldCharArg, newCharArg);
        return 0;
    }

    void CopyPhysicalProperties(GFxASCharacter *poldChar);

    virtual UInt GetCurrentFrame() const
    {
        return 0;
    }
    virtual bool GetLabeledFrame(const char *labelArg, UInt *frameNumberArg, bool translateNumbersArg = 1)
    {
        GUNUSED3(labelArg, frameNumberArg, translateNumbersArg);
        return 0;
    }
    virtual void GotoFrame(UInt targetFrameNumberArg)
    {
        GUNUSED(targetFrameNumberArg);
    }
    virtual void SetPlayState(GFxMovie::PlayState sArg)
    {
        GUNUSED(sArg);
    }

    virtual bool ExecuteBuffer(GASActionBuffer *actionBufferArg)
    {
        GUNUSED(actionBufferArg);
        return false;
    }

    virtual bool ExecuteEvent(const GFxEventId &id);

    virtual bool ExecuteFunction(const GASFunctionRef &function,
                                 const GASValueArray &params); // 0x0097E6C0

    virtual bool ExecuteCFunction(const GASCFunctionPtr function, const GASValueArray &params);

    virtual UInt GetCursorType() const
    {
        return GFxMouseCursorEvent::ARROW;
    }

    virtual void SetStateChangeFlags(UInt8 flags) // 0x0091FDC0
    {
        StateChangeFlags = flags;
    }
    virtual UInt8 GetStateChangeFlags() // 0x0091FDD0
    {
        return StateChangeFlags;
    }
};

inline GFxMovieRoot *GFxCharacter::GetMovieRoot() const
{
    return pParent ? pParent->GetMovieRoot() : NULL;
}

inline GFxMovieDefImpl *GFxCharacter::GetResourceMovieDef() const
{
    return pParent->GetResourceMovieDef();
}

inline GFxFontManager *GFxCharacter::GetFontManager() const
{
    return pParent->GetFontManager();
}

inline GFxASCharacter *GFxCharacter::GetLevelMovie(SInt levelArg) const
{
    return pParent->GetLevelMovie(levelArg);
}

inline GFxASCharacter *GFxCharacter::GetASRootMovie() const
{
    return pParent->GetASRootMovie();
}

class GFxPointTestCache;
class GFxPointTestCacheProvider;

class GFxPointTestCache
{
  public:
    struct CacheNode;

    struct CacheNodeBase : public GNewOverrideBase
    {
        union {
            CacheNodeBase *pHead;
            CacheNode *pNext;
        };
        union {
            CacheNodeBase *pTail;
            CacheNode *pPrev;
        };
    };

    struct CacheNode : public CacheNodeBase
    {

        const GFxPointTestCacheProvider *pProvider;

        GFxPointTestCache *pCache;

        UInt Frame;
        bool ShapesValid;

        GTL::garray<GCompoundShape> Shapes;

        void InsertAtHead(CacheNodeBase *prArg)
        {
            pNext = prArg->pNext;
            pPrev = (CacheNode *)prArg;
            prArg->pNext->pPrev = this;
            prArg->pNext = this;
        }
        void Remove()
        {
            pNext->pPrev = pPrev;
            pPrev->pNext = pNext;
        }

        void MoveToHead(UInt frameArg)
        {
            Remove();
            InsertAtHead(&pCache->Root);
            Frame = frameArg;
        }
    };

    CacheNodeBase Root;

  private:
    CacheNode *pUnused;

    UInt Frame;

  public:
    GFxPointTestCache();
    ~GFxPointTestCache();

    CacheNode *AddNode(const GFxPointTestCacheProvider *pchar);

    void ReleaseNode(CacheNode *pnode);

    void NextFrame();

    void UpdateNode(CacheNode *nodeArg)
    {
        nodeArg->MoveToHead(Frame);
    }
};

class GFxPointTestCacheProvider
{
  public:
    typedef GFxPointTestCache::CacheNode CacheNode;

    GFxPointTestCache *pHitTestCache;
    mutable CacheNode *pHitTestNode;
    mutable GPointF LastHitTest;
    mutable bool LastHitTestResult;
    mutable Float LastHitTestRatio;

    GFxPointTestCacheProvider(GFxPointTestCache *cacheArg)
    {
        LastHitTest.SetPoint(-GFC_MAX_FLOAT, -GFC_MAX_FLOAT);
        LastHitTestResult = 0;
        LastHitTestRatio = -1.0f;
        pHitTestNode = 0;
        pHitTestCache = cacheArg;
    }
    ~GFxPointTestCacheProvider()
    {

        if (pHitTestNode)
            pHitTestNode->pCache->ReleaseNode(pHitTestNode);
    }

    CacheNode *GetNode() const
    {
        return 0;
    }
};

// RTTI (COL 0x00B8980C): GFxGenericCharacter -> GFxCharacter only; the ctor
// 0x0097BE70 stores pDef at +0x6C right after GFxCharacter (size 0x6C) and
// vftable 0x00B4E7D4 at +0 / 0x00B4E7C4 at +0x10. Size 0x70.
class GFxGenericCharacter : public GFxCharacter
{
  public:
    GFxCharacterDef *pDef;

    GFxGenericCharacter(GFxCharacterDef *pdef, GFxASCharacter *pparent, GFxResourceId id);

    virtual GFxCharacterDef *GetCharacterDef() const
    {
        return pDef;
    }

    virtual void Display(GFxDisplayContext &context);

    virtual GRectF GetBounds(const Matrix &transformArg) const
    {
        return transformArg.EncloseTransform(pDef->GetBoundsLocal());
    }
    virtual GRectF GetRectBounds(const Matrix &transformArg) const
    {
        return transformArg.EncloseTransform(pDef->GetRectBoundsLocal());
    }

    virtual bool PointTestLocal(const GPointF &pt, UInt8 hitTestMask = 0) const;

    GFxASCharacter *GetTopMostMouseEntity(const GPointF &pt, bool testAll = false,
                                          const GFxASCharacter *ignoreMC = NULL);
};

class GFxSoundSample : public GFxResource
{
  public:
    virtual GFxSoundSample *ToSoundSample()
    {
        return this;
    }
};

#endif
