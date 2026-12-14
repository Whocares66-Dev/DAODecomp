#ifndef INC_GFXBUTTON_H
#define INC_GFXBUTTON_H

#include "GRefCount.h"

#include "GFxTags.h"
#include "GFxCharacter.h"
#include "GFxAction.h"
#include "GFxObjectProto.h"
#include "GFxInputEventsQueue.h"

class GFxMouseState;
class GFxButtonRecord;
class GFxButtonAction;
class GFxButtonCharacterDef;
class GASButtonObject;
class GASButtonProto;
class GFxSoundSampleImpl;

class GFxLoadProcess;

// One mouse's state; GFxMovieRoot keeps four of them (MouseState at +0x8F8,
// 0x30 bytes apart, GFxMovieRoot::GetMouseState 0x009507D0 indexes them by the
// mouse index). Layout: the constructor 0x00951670 (called for each of the four
// by GFxMovieRoot::GFxMovieRoot 0x0095AB60) zeroes +0..+0x1C and +0x28, the
// floats at +0x20/+0x24 and the low five flag bits of +0x2C; ~GFxMovieRoot
// 0x0095B470 releases the weak-pointer proxies at +0x10, +8 and +0.
// GFxMouseState::SetActiveEntity 0x00952150 stores its argument at +0 (proxy,
// object), first copying the old one to +8 and flag bit 0 to bit 1.
// GFx_GenerateMouseEvents 0x0096EF90 tests and sets bit 2 (0x4) of +0x2C around
// the roll-over events, and takes the entity at +0x10 (GetActiveEntity
// 0x0096EF20) and the one at +0 (GetTopmostEntity 0x0092B7C0) and compares
// them: the active and the topmost entity. GetMouseState returns +0x20/+0x24
// as the position and +0x18 as the buttons; NotifyMouseState 0x009506F0
// compares its buttons with +0x18.
class GFxMouseState
{
  public:
    mutable GWeakPtr<GFxASCharacter> TopmostEntity;
    GWeakPtr<GFxASCharacter> PrevTopmostEntity;
    GWeakPtr<GFxASCharacter> ActiveEntity;
    UInt CurButtonsState;
    UInt PrevButtonsState;
    GPointF LastPosition;
    UInt CursorType;
    UInt8 TopmostEntityIsNull : 1;
    UInt8 PrevTopmostEntityIsNull : 1;
    UInt8 MouseInsideEntityLast : 1;
    UInt8 PositionChanged : 1;
    UInt8 Activated : 1;

    GFxMouseState();
    void UpdateState(const GFxInputEventsQueue::Entry *event); // 0x009516A0

    GPtr<GFxASCharacter> GetActiveEntity(); // 0x0096EF20
    // Emitted out of line at 0x0092B7C0; both of its callers call it.
    GPtr<GFxASCharacter> GetTopmostEntity() const
    {
        return TopmostEntity;
    }
    void SetActiveEntity(GFxASCharacter *pent); // 0x00952150
    bool IsTopmostEntityChanged();              // 0x0094F280

    void RememberButtons()
    {
        PrevButtonsState = CurButtonsState;
    }

    GPointF GetLastPosition() const
    {
        return LastPosition;
    }
    UInt GetButtonsState() const
    {
        return CurButtonsState;
    }
};

// cdecl (0x0095A09D: two arguments, add esp 8); the mouse index goes to each
// event's MouseIndex.
void GFx_GenerateMouseEvents(UInt mouseIndex, GFxMouseState *ms);

class GFxButtonRecord
{
  public:
    GRenderer::Matrix ButtonMatrix;
    GRenderer::Cxform ButtonCxform;
    GFxResourceId CharacterId;
    UInt16 ButtonLayer;
    GRenderer::BlendType BlendMode;
    enum
    {
        Flag_HitTest = 1,
        Flag_Down = 2,
        Flag_Over = 4,
        Flag_Up = 8
    };
    UByte Flags;

    GFxButtonRecord() : Flags(0)
    {
    }
    GINLINE GFxButtonRecord(const GFxButtonRecord &src)
        : ButtonMatrix(src.ButtonMatrix), ButtonCxform(src.ButtonCxform), CharacterId(src.CharacterId),
          ButtonLayer(src.ButtonLayer), BlendMode(src.BlendMode), Flags(src.Flags)
    {
    }

    enum MouseState
    {
        Event_MouseUp,
        Event_MouseDown,
        MOUSE_OVER
    };
    bool MatchMouseState(MouseState mouseStateArg) const
    {
        if ((mouseStateArg == Event_MouseUp && (Flags & Flag_Up)) ||
            (mouseStateArg == Event_MouseDown && (Flags & Flag_Down)) ||
            (mouseStateArg == MOUSE_OVER && (Flags & Flag_Over)))
            return 1;
        return 0;
    }

    bool Read(GFxLoadProcess *p, GFxTagType tagType);
};

class GFxButtonAction
{
  public:
    enum ConditionType
    {
        IDLE_TO_OVER_UP = 1 << 0,
        OVER_UP_TO_IDLE = 1 << 1,
        OVER_UP_TO_OVER_DOWN = 1 << 2,
        OVER_DOWN_TO_OVER_UP = 1 << 3,
        OVER_DOWN_TO_OUT_DOWN = 1 << 4,
        OUT_DOWN_TO_OVER_DOWN = 1 << 5,
        OUT_DOWN_TO_IDLE = 1 << 6,
        IDLE_TO_OVER_DOWN = 1 << 7,
        OVER_DOWN_TO_IDLE = 1 << 8,
    };
    int Conditions;
    GTL::garray<GASActionBufferData *> Actions;

    ~GFxButtonAction();
    void Read(GFxStream *in, GFxTagType tagType);
};

class GFxButtonCharacterDef : public GFxCharacterDef
{
  public:
    class GFxSoundEnvelope
    {
      public:
        UInt32 Mark44;
        UInt16 Level0;
        UInt16 Level1;
    };

    class GFxSoundInfo
    {
      public:
        void Read(GFxStream *in);

        bool NoMultiple;
        bool StopPlayback;
        bool HasEnvelope;
        bool HasLoops;
        bool HasOutPoint;
        bool HasInPoint;
        UInt32 InPoint;
        UInt32 OutPoint;
        UInt16 LoopCount;
        GTL::garray<GFxSoundEnvelope> Envelopes;
    };

    class GFxButtonSoundInfo
    {
      public:
        UInt16 SoundId;
        GFxSoundSampleImpl *Sam;
        GFxSoundInfo SoundStyle;
    };

    class GFxButtonSoundDef : public GNewOverrideBase
    {
      public:
        void Read(GFxLoadProcess *p);
        GFxButtonSoundInfo ButtonSounds[4];
    };

    bool Menu;
    GTL::garray<GFxButtonRecord> ButtonRecords;
    GTL::garray<GFxButtonAction> ButtonActions;
    GFxButtonSoundDef *Sound;
    GFxScale9Grid *pScale9Grid;

    GFxButtonCharacterDef();
    virtual ~GFxButtonCharacterDef();

    GFxCharacter *CreateCharacterInstance(GFxASCharacter *pparent, GFxResourceId id, GFxMovieDefImpl *pbindingImpl);
    void Read(GFxLoadProcess *p, GFxTagType tagType);

    virtual GRectF GetBoundsLocal() const
    {

        GASSERT(0);
        return GRectF(0);
    }

    void SetScale9Grid(const GRectF &rArg)
    {
        if (pScale9Grid == 0)
            pScale9Grid = new GFxScale9Grid;
        *pScale9Grid = rArg;
    }

    const GFxScale9Grid *GetScale9Grid() const
    {
        return pScale9Grid;
    }

    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_ButtonDef);
    }
};

class GASButtonObject : public GASObject
{
    friend class GASButtonProto;

    GWeakPtr<GFxASCharacter> pButton;

    void commonInit();

  protected:
    GASButtonObject(GASStringContext *scArg = 0) : GASObject()
    {
        GUNUSED(scArg);
        commonInit();
    }
    // Inlined into GASPrototype<GASButtonObject>'s constructor 0x00971EE0.
    GASButtonObject(GASStringContext *psc, GASObject *pprototype) : GASObject()
    {
        Set__proto__(psc, pprototype);
    }

  public:
    GASButtonObject(GASEnvironment *penv); // 0x00970020
    GASButtonObject(GASGlobalContext *gCtxtArg,
                    GFxASCharacter *buttonArg); // 0x0096FF90

    virtual ObjectType GetObjectType() const
    {
        return Object_ButtonASObject;
    }

    GFxASCharacter *GetASCharacter()
    {
        return GPtr<GFxASCharacter>(pButton).GetPtr();
    }
};

class GASButtonProto : public GASPrototype<GASButtonObject>
{
  public:
    GASButtonProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor);

    static void GlobalCtor(const GASFnCall &fn);
};

#endif
