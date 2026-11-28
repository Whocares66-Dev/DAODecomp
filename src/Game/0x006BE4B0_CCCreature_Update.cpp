#include <new>
#include "ObjectTimer.h"
#include "EffectList.h"
#include "SEffectsHolder.h"
class CCCreatureStats;
class MeleeRing;
namespace SmartData
{
template <class T> class Attribute
{
  public:
    int pad0[3];
    T value;
    T Get();
    unsigned char GetByte_0xC();
};
} // namespace SmartData
namespace Clock
{
unsigned __int64 Microseconds();
}
class GameMode
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual bool CanUpdatePerception();
    char pad4[0x58];
    int modeNumber;
};
class GameModeDialog
{
  public:
    bool IsParticipant(unsigned);
};
class GameModeController
{
  public:
    char pad0[0x58];
    GameModeDialog **modes;
    char pad5c[0x18];
    GameMode *currentModeObject;
};
class CScriptEvent;
class AIMaster
{
  public:
    int AddEventDeltaTime(int, int, int, int, int, int);
};
class CClientExoApp
{
  public:
    char pad0[0x114];
    GameModeController *gameModeController;
    char pad118[0x94];
    AIMaster *aiMaster;
    int GetControlledCreatureId();
};
extern CClientExoApp *g_clientExoApp;
class CCParty
{
  public:
    int IsInParty(unsigned);
    int IsNonPartyFollower(unsigned);
    bool FindMemberWithinRange2D(float *, float, unsigned *);
    void Update(float);
};
struct Key
{
    int a, b;
    Key(int x, int y) : a(x), b(y)
    {
    }
};
class ScriptVariableTable
{
  public:
    int ForScript_GetLocalInt(const Key &);
};
namespace std
{
class wstring
{
  public:
    int pad[7];
};
} // namespace std
class CScriptEvent
{
  public:
    // CDataArrays is the event's prefix in the engine; the effects header
    // only describes its nonvirtual API, not the polymorphic event layout.
    CDataArrays *DataArrays()
    {
        return reinterpret_cast<CDataArrays *>(this);
    }
    virtual ~CScriptEvent();
    virtual bool Equals(const void *);
    virtual bool NotEquals(unsigned);
    int unk4[7];
    int type;
    unsigned creator, target;
    std::wstring ownScript;
    void *resourceNames;
    void *attachedPointers;
    CScriptEvent();
};
class CreatureEffects : public SEffectsHolder
{
  public:
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int);
    virtual void *GetObjectTimer();
};
class CCCombatData
{
  public:
    int combatState;
    void ClearTargetIfGone();
};
class CCCreatureStats
{
  public:
    void UpdateRegeneration(int, bool);
};
class CCObject
{
  public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual int GetHealth();
    virtual void SetCurrentHealth(int, int);
    void UpdateRoom();
    bool HasCommandOfType(int);
    void QueueExecuteEffect(CGameEffect *);
    int GetPlayingAnimation();
    unsigned char IsAnimationLooping(int);
    void RunEventScript(CScriptEvent **);
    void StepCommands(int, int);
    SmartData::Attribute<unsigned> attr4;
};
class CCCreature : public CCObject
{
  public:
    char pad14[0x70 - 0x14];
    CreatureEffects effects;
    char pad74[0x120 - 0x70 - sizeof(CreatureEffects)];
    float pos[4];
    char pad130[0x150 - 0x130];
    int roomId;
    char pad154[0x1ac - 0x154];
    char visible;
    char pad1ad[0x2b8 - 0x1ad];
    ObjectTimer *objectTimer;
    char pad2bc[9];
    char active;
    char pad2c6[0x2e0 - 0x2c6];
    ScriptVariableTable scriptVariables;
    char pad2e1[0x4f8 - 0x2e1];
    SmartData::Attribute<bool> isInParty;
    char pad508[0x7c4 - 0x508];
    SmartData::Attribute<CCCreatureStats *> stats;
    char pad7d4[0xb48 - 0x7d4];
    MeleeRing **ringsFirst;
    MeleeRing **ringsLast;
    char padb50[0xbd4 - 0xb50];
    int combatantType;
    char padbd8[0xc60 - 0xbd8];
    CCCombatData *combatData;
    char padc64[0xc84 - 0xc64];
    float ambientAccumulatorMs;
    char padc88[0xc94 - 0xc88];
    bool isStatue, inPartyFlag;
    char padc96[2];
    float heartbeatPeriod, heartbeatTimer;
    char padCA0[0xCEC - 0xCA0];
    int approachTimer;
    bool approachTimerActive;
    static float s_partyRangeSquared;
    CCParty *GetParty();
    void UpdateIdleTwitch();
    void UpdateCorpseDecay(int);
    void UpdatePerception();
    void UpdateThreatTable();
    void TickApproachTimer();
    void CheckRoamDistance();
    void RefreshMeleeRing(unsigned);
    void Update();
};
void CCCreature::TickApproachTimer()
{
    if (approachTimerActive)
        approachTimer -= objectTimer->unk8;
}
// FUNCTION: 0x006BE4B0
void CCCreature::Update()
{
    static const float s_partyCheckPeriod = 3000.0f;
    if (!active)
        return;

    GameModeController *controller = g_clientExoApp->gameModeController;
    GameMode *mode = controller->currentModeObject;
    if (!mode)
        return;
    if (mode->modeNumber == 4 && controller->modes[4]->IsParticipant(attr4.Get()))
        return;

    unsigned __int64 start = Clock::Microseconds();
    CCParty *party = GetParty();
    bool controlled = false;
    bool inPartyFlagLocal = false;
    if (party)
    {
        inPartyFlagLocal = party->IsInParty(attr4.Get()) == 1;
        int id;
        if (!g_clientExoApp)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        controlled = id == attr4.Get();
    }

    objectTimer->Update();
    int delta = objectTimer->unk8;
    float ms = (float)delta;
    float dt = ms * 0.001f;
    bool ambient = false;
    ScriptVariableTable *table = &scriptVariables;
    if (!inPartyFlagLocal && table)
    {
        int flags = scriptVariables.ForScript_GetLocalInt(Key(0, 1));
        ambient = (flags & 1) > 0;
        if (ambient)
        {
            ambientAccumulatorMs += ms;
            if (ambientAccumulatorMs > s_partyCheckPeriod)
            {
                ambientAccumulatorMs = 0.0;
                if (!(flags & 0x40))
                {
                    unsigned id = -1;
                    if (party && party->FindMemberWithinRange2D(pos, s_partyRangeSquared, &id))
                    {
                        int owner = attr4.Get();
                        CScriptEvent *event = new CScriptEvent;
                        event->type = 0x402;
                        event->creator = owner;
                        event->DataArrays()->SetObject(0, id);
                        event->target = owner;
                        RunEventScript(&event);
                    }
                }
            }
            UpdateIdleTwitch();
        }
    }

    SmartData::Attribute<unsigned> &objectId = attr4;
    if (roomId == -1)
        UpdateRoom();
    effects.UpdateEffects();
    CGameEffect *effect = effects.GetEffectList()->GetDword_0x0();
    if (effect && !effect->invalid)
    {
        if (!HasCommandOfType(0x20))
            QueueExecuteEffect(effect);
        if (effects.HasTopDeathEffect(false) && GetHealth() > 0 && GetPlayingAnimation() != 1 &&
            IsAnimationLooping(GetPlayingAnimation()))
            SetCurrentHealth(0, 1);
    }
    if (!visible)
        UpdateCorpseDecay(delta);

    if (!combatantType)
    {
        if (mode->CanUpdatePerception())
            UpdatePerception();
        if (!isStatue)
        {
            inPartyFlag = isInParty.GetByte_0xC() || (party && party->IsNonPartyFollower(attr4.Get()));
            UpdateThreatTable();
            TickApproachTimer();
            CheckRoamDistance();
            combatData->ClearTargetIfGone();
            CCCombatData *data = combatData;
            stats.Get()->UpdateRegeneration(delta, data->combatState == 1);
            unsigned count;
            if (!ringsFirst)
                count = 0;
            else
                count = ringsLast - ringsFirst;
            for (unsigned i = 0; i < count; ++i)
                RefreshMeleeRing(i);
            if (controlled && party)
                party->Update(dt);
            if (!ambient)
                UpdateIdleTwitch();
        }
    }

    if (heartbeatPeriod > 0.0f)
    {
        heartbeatTimer += dt;
        if (heartbeatPeriod < heartbeatTimer)
        {
            CScriptEvent *event = new CScriptEvent();
            event->creator = objectId.Get();
            event->type = 0x51;
            event->DataArrays()->SetFloat(0, heartbeatTimer);
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, objectId.Get(), objectId.Get(), 10, (int)event);
            heartbeatTimer = 0.0;
        }
    }
    StepCommands((int)start, (int)(start >> 32));
}
