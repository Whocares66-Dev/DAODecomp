#ifndef INC_GFXBUTTON_H
#define INC_GFXBUTTON_H

#include "GRefCount.h"

#include "GFxTags.h"
#include "GFxCharacter.h"
#include "GFxAction.h"
#include "GFxObjectProto.h"

class GFxMouseButtonState;
class GFxButtonRecord;
class GFxButtonAction;
class GFxButtonCharacterDef;
class GASButtonObject;
class GASButtonProto;
class GFxSoundSampleImpl;

class GFxLoadProcess;

class GFxMouseButtonState : public GNewOverrideBase
{
    public:
    GWeakPtr<GFxASCharacter> ActiveEntity;
    GWeakPtr<GFxASCharacter> TopmostEntity;

    UInt MouseButtonStateLast;
    UInt MouseButtonStateCurrent;

    bool MouseInsideEntityLast;

    GFxMouseButtonState()
    :
    MouseButtonStateLast(0),
    MouseButtonStateCurrent(0),
    MouseInsideEntityLast(false)
    {
    }
};

void GFx_GenerateMouseButtonEvents(GFxMouseButtonState* ms);

enum GFxMouseState
{
    Event_MouseUp,
    Event_MouseDown,
    MOUSE_OVER
};

class GFxButtonRecord
{
    public:
    bool HitTest;
    bool Down;
    bool Over;
    bool Up;

    GFxResourceId CharacterId;
    int ButtonLayer;

    GRenderer::BlendType BlendMode;

    GRenderer::Matrix ButtonMatrix;
    GRenderer::Cxform ButtonCxform;

    bool MatchMouseState(GFxMouseState mouseStateArg) const
    {
        if ((mouseStateArg == Event_MouseUp && Up) ||
        (mouseStateArg == Event_MouseDown && Down) ||
        (mouseStateArg == MOUSE_OVER && Over) )
        return 1;
        return 0;
    }

    bool Read(GFxLoadProcess* p, GFxTagType tagType);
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
    GTL::garray<GASActionBufferData*> Actions;

    ~GFxButtonAction();
    void Read(GFxStream* in, GFxTagType tagType);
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
        void Read(GFxStream* in);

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
        GFxSoundSampleImpl* Sam;
        GFxSoundInfo SoundStyle;
    };

    class GFxButtonSoundDef : public GNewOverrideBase
    {
        public:
        void Read(GFxLoadProcess* p);
        GFxButtonSoundInfo ButtonSounds[4];
    };

    bool Menu;
    GTL::garray<GFxButtonRecord> ButtonRecords;
    GTL::garray<GFxButtonAction> ButtonActions;
    GFxButtonSoundDef* Sound;
    GFxScale9Grid* pScale9Grid;

    GFxButtonCharacterDef();
    virtual ~GFxButtonCharacterDef();

    GFxCharacter* CreateCharacterInstance(GFxASCharacter* pparent, GFxResourceId id,
    GFxMovieDefImpl *pbindingImpl);
    void Read(GFxLoadProcess* p, GFxTagType tagType);

    virtual GRectF GetBoundsLocal() const
    {

        GASSERT(0);
        return GRectF(0);

    }

    void SetScale9Grid(const GRectF& rArg)
    {
        if (pScale9Grid == 0)
        pScale9Grid = new GFxScale9Grid;
        *pScale9Grid = rArg;
    }

    const GFxScale9Grid* GetScale9Grid() const { return pScale9Grid; }

    virtual UInt GetResourceTypeCode() const { return MakeTypeCode(RT_ButtonDef); }

};

class GASButtonObject : public GASObject
{
    friend class GASButtonProto;

    GWeakPtr<GFxASCharacter> pButton;

    void commonInit ();
    protected:

    GASButtonObject(GASStringContext *scArg = 0) : GASObject() { GUNUSED(scArg); commonInit(); }
    public:
    GASButtonObject(GASGlobalContext* gCtxtArg, GFxASCharacter* buttonArg) : pButton(buttonArg)
    {
        commonInit ();
        GASStringContext* scVar = buttonArg->GetASEnvironment()->GetSC();
        Set__proto__ (scVar, gCtxtArg->GetPrototype(GASBuiltin_Button));
    }

    virtual ObjectType GetObjectType() const { return Object_ButtonASObject; }

    GFxASCharacter* GetASCharacter() { return GPtr<GFxASCharacter>(pButton).GetPtr(); }
};

class GASButtonProto : public GASPrototype<GASButtonObject>
{
    public:
    GASButtonProto(GASStringContext *psc, GASObject* prototype, const GASFunctionRef& constructor);

    static void GlobalCtor(const GASFnCall& fn);

};

#endif
