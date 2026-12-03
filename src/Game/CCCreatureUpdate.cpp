// CCCreature::Update (0x006BE4B0), the per-frame creature tick, with its one
// callee TickApproachTimer (0x006A2D10): Update relies on that body being in
// the same unit (VC8 knows the call leaves ecx intact; as an inline COMDAT it
// does not and reloads ecx before CheckRoamDistance).
#include "CCCreature.h"
#include "CCObject.h"
#include "CCParty.h"
#include "CCCombatData.h"
#include "CCCreatureStats.h"
#include "CClientExoApp.h"
#include "AIMaster.h"
#include "GameMode.h"
#include "GameModeController.h"
#include "GameModeDialog.h"
#include "CScriptEvent.h"
#include "CGameEffect.h"
#include "EffectList.h"
#include "ObjectTimer.h"
#include "ScriptVariableKey.h"
#include "ScriptVariableTable.h"
#include "SEffectsHolder.h"
#include "Clock.h"

extern CClientExoApp *g_clientExoApp;

// FUNCTION: 0x006A2D10
void CCCreature::TickApproachTimer()
{
    if (approachTimerActive)
        approachTimer -= objectTimer->deltaMilliseconds;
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
    if (mode->modeNumber == 4 &&
        static_cast<GameModeDialog *>(controller->modes[4])->IsParticipant(CGameObject_data.Get()))
        return;

    unsigned __int64 start = Clock::Microseconds();
    CCParty *party = GetParty();
    bool controlled = false;
    bool inParty = false;
    if (party)
    {
        inParty = party->IsInParty(CGameObject_data.Get()) == 1;
        int id;
        if (!g_clientExoApp)
            id = -1;
        else
            id = g_clientExoApp->GetControlledCreatureId();
        controlled = id == CGameObject_data.Get();
    }

    objectTimer->Update();
    int delta = objectTimer->deltaMilliseconds;
    float ms = (float)delta;
    float dt = ms * 0.001f;
    bool ambient = false;
    ScriptVariableTable *table = &scriptVariables;
    if (!inParty && table)
    {
        int flags;
        {
            ScriptVariableKey key;
            key.mode = 1;
            flags = scriptVariables.ForScript_GetLocalInt(&key);
        }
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
                    if (party && party->FindMemberWithinRange2D(&position.x, s_partyRangeSquared, &id))
                    {
                        int owner = CGameObject_data.Get();
                        CScriptEvent *event = new CScriptEvent;
                        event->type = 0x402;
                        event->creator = owner;
                        event->SetObject(0, id);
                        event->target = owner;
                        RunEventScript(event);
                    }
                }
            }
            UpdateIdleTwitch();
        }
    }

    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                         SmartData::ObserverNotification> &objectId = CGameObject_data;
    if (roomId == -1)
        UpdateRoom();
    UpdateEffects();
    CGameEffect *effect = GetEffectList()->GetDword_0x0();
    if (effect && !effect->invalid)
    {
        if (!HasCommandOfType(0x20))
            QueueExecuteEffect(effect);
        if (HasTopDeathEffect(false) && GetHealth() > 0 && GetPlayingAnimation() != 1 &&
            IsAnimationLooping(GetPlayingAnimation()))
            SetCurrentHealth(0, 1);
    }
    if (!visible)
        UpdateCorpseDecay(delta);

    if (!combatantType)
    {
        if (mode->RunsPerception())
            UpdatePerception();
        if (!isStatue)
        {
            inPartyByte = isInParty.Get() || (party && party->IsNonPartyFollower(CGameObject_data.Get()));
            UpdateThreatTable();
            TickApproachTimer();
            CheckRoamDistance();
            combatData->ClearTargetIfGone();
            CCCombatData *data = combatData;
            stats.Get()->UpdateRegeneration(delta, data->combatState == 1);
            unsigned count = meleeRings.rings.RawFirstRef() == 0
                                 ? 0
                                 : meleeRings.rings.RawLastRef() - meleeRings.rings.RawFirstRef();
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
            event->SetFloat(0, heartbeatTimer);
            g_clientExoApp->aiMaster->AddEventDeltaTime(0, 0, objectId.Get(), objectId.Get(), 10, (int)event);
            heartbeatTimer = 0.0;
        }
    }
    StepCommands((int)start, (int)(start >> 32));
}
