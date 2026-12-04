// Script backend entry points on their owning classes.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

#include "CAppearance.h"
#include "CCCombatData.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include "CClientExoApp.h"
#include "CGameEffect.h"
#include "CScriptEvent.h"
#include "CItem.h"
#include "CCItem.h"
#include "CommandParameterBlock.h"
#include "CRules.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "EclipseGame.h"
#include "Equipment.h"
#include "GUI/GUILoading.h"
#include "MessageRegistry.h"
#include "OnlineFeatures.h"
#include "QuickslotEntry.h"
#include "ScriptVariableTable.h"
#include "SetFullScreenGUIMessage.h"
#include "SlotItemLocation.h"
#include "WorldMap.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "SmartData/Attribute.h"
#include "CCParty.h"

// Out of line in the exe (the folded getter 0x0053CC40); its body is visible to
// the unit, so the ability id stays in edi across the calls.
template <>
inline __declspec(noinline) CCCreatureStats *SmartData::Attribute<CCCreatureStats *,
                                                                  SmartData::PointerMemberLookup>::Get() const throw()
{
    return this->value;
}
#include "CVirtualMachine.h"
#include "ClientScriptCommand.h"
#pragma intrinsic(_ReadWriteBarrier)

extern const int DAT_00B5940C;
extern ECBase::ECString g_emptyString;
extern CRules *g_rules;

template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int);
template __declspec(noinline) void std::vector<CScriptEvent::ResourceName>::resize(size_type);

// FUNCTION: 0x0047EB30
bool OnlineFeatures::ForScript_IncrementAchievementCountByID(unsigned int index, int inc)
{
    ECBase::ECDynArray<Achievement> *arr = &vec6EF0;
    if (arr->RawFirst() != 0)
    {
        unsigned int count = arr->RawLast() - arr->RawFirst();
        if (index < count)
        {
            unsigned char locked = static_cast<Achievement *>(arr->At(index))->isUnlocked;
            static_cast<Achievement *>(arr->At(index))->currentCount += inc;
            if (static_cast<int>(static_cast<Achievement *>(arr->At(index))->currentCount) >=
                static_cast<Achievement *>(arr->At(index))->requiredCount)
            {
                static_cast<Achievement *>(arr->At(index))->currentCount =
                    static_cast<Achievement *>(arr->At(index))->requiredCount;
                if (!locked)
                {
                    UnlockAchievementByIndex(index);
                    return true;
                }
            }
            return false;
        }
    }
    return false;
}

// FUNCTION: 0x004C38E0
ECBase::ECString &ECBase::ECString::ToUpperAscii(ECString &out) const
{
    out.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        if (static_cast<unsigned short>(c - L'a') <= L'z' - L'a')
            c -= L'a' - L'A';
        out[i] = c;
    }
    return out;
}

// FUNCTION: 0x004C3A50
ECBase::ECString &ECBase::ECString::ToLowerAscii(ECString &out) const
{
    out.resize(size());
    for (size_type i = 0; i < size(); ++i)
    {
        wchar_t c = (*this)[i];
        if (static_cast<unsigned short>(c - L'A') <= L'Z' - L'A')
            c += L'a' - L'A';
        out[i] = c;
    }
    return out;
}

// FUNCTION: 0x00652730
void GUI::GUILoading::ForScript_SetLoadHint(LocString *hint)
{
    hint->CopyTo(GUILoading_data.GetValueAddress());
    GUILoading_data.NotifyObservers();
}

// FUNCTION: 0x0069CF90
void CScriptEvent::ForScript_SetEventResource(unsigned int index, ECBase::ECString *value)
{
    if (resourceNames == 0)
        resourceNames = new ECBase::ECDynArray<ResourceName>(0);
    ECBase::ECDynArray<ResourceName> *names = resourceNames;
    if (names != 0)
    {
        if (index >= names->InlineSize())
            names->resize(index + 1);
        ResourceName *name = resourceNames->GetOrDefault(index);
        *name = *value;
    }
}

// FUNCTION: 0x0069D340
int CCPlayer::ForScript_GetPlayTime()
{
    EclipseGame *game = EclipseGame::Get();
    EC::ITimer *timer = game->timerB4;
    int now = static_cast<int>(timer->GetTotalSeconds());
    int delta = now - playTime;
    playTime = now;
    unk88 += delta;
    return unk88;
}

// FUNCTION: 0x0069F440
void CCCreature::ForScript_InitHeartbeat(float interval)
{
    heartbeatPeriod = interval;
    heartbeatTimer = 0.0f;
}

// FUNCTION: 0x006A25A0
bool CCCreature::ForScript_IsHumanoid()
{
    bool humanoid = false;
    if (appearance != 0)
    {
        unsigned short row = appearance->appearanceType;
        humanoid = CAppearance::IsCombatHumanoid(static_cast<unsigned int>(row));
    }
    return humanoid;
}

// FUNCTION: 0x006B3330
ECBase::ECDynArray<unsigned int> CCCreature::ForScript_GetPerceivedCreatureList(int mode)
{
    ECBase::ECDynArray<unsigned int> result;
    DefaultSet<int>::Iterator it;
    unsigned int id = perceivedIds.Begin(it);
    while (it.second)
    {
        if (mode == 1)
        {
            if (IsHostileTo(id) == 1)
                result.push_back(id);
        }
        else if (mode == 0)
        {
            result.push_back(id);
        }
        id = perceivedIds.Next(it);
    }
    return result;
}

// FUNCTION: 0x007000A0
void WorldMap::ForScript_OpenFadeMap()
{
    SetFullScreenGUIMessage msg(L"FadeMap");
    void *mode = g_clientExoApp->gameModeController;
    Messages::Send(&msg, static_cast<Messages::MessageReceiver *>(mode));
}

bool IsLogSuppressed();

// FUNCTION: 0x0071BE90
int CCCreatureStats::ForScript_GetBackgroundDefaultsIndex()
{
    int racial = GetRacialType() * 10;
    int cls = GetClass();
    int total = (cls + racial) * 100;
    return GetBackground() + total;
}

// FUNCTION: 0x0071C620
int CCCreatureStats::ForScript_GetQuickslot(int key)
{
    CreatureAbilities *abilities = creatureAbilities;
    if (abilities != 0)
    {
        int index = abilities->activeQuickbar;
        Map<int, QuickslotEntry *> *slots = &abilities->quickbars[index];
        QuickslotEntry *entry = slots->FindValue(key);
        if (entry != 0)
            return entry->abilityId;
    }
    return 0;
}

// FUNCTION: 0x0071CE60
float CCCreatureStats::ForScript_GetRemainingCooldown(unsigned int a, unsigned int b)
{
    CooldownEntry *found = Cooldowns()->Find(a, reinterpret_cast<ECBase::ECString *>(b));
    if (found != 0)
        return found->timeLeft.Get();
    return 0.0f;
}

// FUNCTION: 0x0071DA90
void CCCreatureStats::ForScript_Engine_SetModalAbilityGUI(unsigned int id, int status, bool quiet)
{
    if (creature == 0)
    {
        return;
    }
    int x1;
    int x2;
    char allow;
    int value = (int)0x80000000;
    ECBase::ECString text;
    g_rules->GetString(1, id, 0x70f463fa, &text);
    x1 = 1;
    Equipment *equipment = creature->equipment.Get();
    CCItem *item = equipment->slots.ItemIn(0);
    if (item != 0)
    {
        g_rules->GetInt(6, item->GetBaseItem(), 0x74dc804, &x1);
    }
    x2 = 1;
    equipment = creature->equipment.Get();
    item = equipment->slots.ItemIn(1);
    if (item != 0)
    {
        g_rules->GetInt(6, item->GetBaseItem(), 0x74dc804, &x2);
    }
    if (x1 == 1 || ((allow = 0), x2 == 1))
    {
        allow = 1;
    }
    if (status == 0)
    {
        if (activeModalAbilities.VectorContains(*(int *)&id) == 1)
        {
            activeModalAbilities.RemoveValue(*(int *)&id);
            value = 0;
            if (text.size() != 0 && allow == 1)
            {
                CommandParameterBlock cpb;
                cpb.animationId = 0x89;
                cpb.playFlag = 1;
                cpb.animationType = 2;
                cpb.name = text;
                creature->QueuePlayAnimation(&cpb, 1, 1, 0);
            }
        }
    }
    else
    {
        if (!activeModalAbilities.VectorContains(*(int *)&id))
        {
            activeModalAbilities.push_back(*(int *)&id);
            value = 1;
            if (text.size() != 0 && allow == 1)
            {
                CommandParameterBlock cpb;
                cpb.animationId = 0x88;
                cpb.playFlag = 1;
                cpb.animationType = (quiet == 0);
                cpb.name = text;
                creature->QueuePlayAnimation(&cpb, 1, 1, -1);
            }
        }
    }
    SetAbilityGuiAttribute(id, value);
}

// FUNCTION: 0x0071F160
void CCCreatureStats::ForScript_CharGen_ClearAbilityList(unsigned int param)
{
    unsigned int end = 0;
    unsigned int start = 0;
    if (param == 0)
    {
        start = 1;
        end = 5;
    }
    else if (param < 4)
    {
        start = param;
        end = param + 1;
    }
    for (unsigned int i = start; i < end; ++i)
    {
        if (i != 4)
        {
            ECBase::ECDynArray<unsigned int> *abilities =
                static_cast<ECBase::ECDynArray<unsigned int> *>(GetAbilityVector(i));
            while (abilities->size() > 0)
                RemoveAbility((*abilities)[0], i, 0, 1);
        }
    }
}

// FUNCTION: 0x007C3770
void *CCCombatData::ForScript_GetAttackImpactDamageEffect(void *id)
{
    CGameEffect *effect = FindImpactEffect(reinterpret_cast<unsigned int>(id));
    id = effect;
    if (effect != 0)
        impactEffects.RemoveValue(*reinterpret_cast<CGameEffect **>(&id));
    return effect;
}

// From src/Scripting/0x006D9070_ClientScriptCommand_ADDABILITY.cpp
