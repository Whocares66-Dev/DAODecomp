// Script backend entry points on their owning classes.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"

template <> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int);
template <> ECBase::ECDynArray<ECBase::ECString>::ECDynArray(unsigned int);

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
#include "Stub.h"
#include "SlotItemLocation.h"
#include "WorldMap.h"
#include <intrin.h>
#include <xmmintrin.h>
#pragma intrinsic(_ReadWriteBarrier)

extern int DAT_00B5940C;
extern ECBase::ECString g_emptyString;
extern CRules *g_rules;

template <> ECBase::ECString *ECBase::ECDynArray<ECBase::ECString>::GetOrDefault(unsigned int);
template <> std::vector<unsigned int>::size_type std::vector<unsigned int>::size() const;
template <> void std::vector<unsigned int>::push_back(const unsigned int &);
template <> void std::vector<int>::push_back(const int &); // 0x0049D170, a second folded copy of the 4-byte push_back
template <> void std::vector<ECBase::ECString>::resize(size_type);
template <> QuickslotEntry *&Map<int, QuickslotEntry *>::FindValue(const int &);
template <> ECBase::PoolString &ECBase::PoolString::append(ECBase::PoolString::size_type, wchar_t);
template <> ECBase::PoolString &ECBase::PoolString::erase(ECBase::PoolString::size_type, ECBase::PoolString::size_type);

// FUNCTION: 0x0047EB30
bool OnlineFeatures::ForScript_IncrementAchievementCountByID(unsigned int index, int inc)
{
    ECBase::ECDynArray<Achievement> *arr = &vec6EF0;
    if (arr->RawFirst() != 0)
    {
        unsigned int count = arr->RawLast() - arr->RawFirst();
        if (index < count)
        {
            unsigned char locked = static_cast<Achievement *>(arr->At(index))->unk10C;
            static_cast<Achievement *>(arr->At(index))->unk114 += inc;
            if (static_cast<int>(static_cast<Achievement *>(arr->At(index))->unk114) >=
                static_cast<Achievement *>(arr->At(index))->unk110)
            {
                static_cast<Achievement *>(arr->At(index))->unk114 = static_cast<Achievement *>(arr->At(index))->unk110;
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
        resourceNames = new ECBase::ECDynArray<ECBase::ECString>(0);
    ECBase::ECDynArray<ECBase::ECString> *names = resourceNames;
    if (names != 0)
    {
        if (index >= names->InlineSize())
            names->resize(index + 1);
        ECBase::ECString *name = resourceNames->GetOrDefault(index);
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

// FUNCTION: 0x00702EC0
float ScriptVariableTable::ForScript_GetLocalFloat(const ScriptVariableKey *key)
{
    volatile float result = 0.0f;
    ScriptVariable *var = FindVariable(const_cast<ScriptVariableKey *>(key), 2);
    if (var != 0)
    {
        result = *reinterpret_cast<float *>(&var->value);
        return result;
    }
    Stub::ReturnFalse();
    return result;
}

// FUNCTION: 0x00702EF0
ECBase::ECString ScriptVariableTable::ForScript_GetLocalString(const ScriptVariableKey *key)
{
    ECBase::ECString tmp;
    ScriptVariable *var = FindVariable(const_cast<ScriptVariableKey *>(key), 3);
    if (var != 0)
        return *static_cast<ECBase::ECString *>(var->value);
    Stub::ReturnFalse();
    return g_emptyString;
}

// FUNCTION: 0x00702FB0
int ScriptVariableTable::ForScript_GetLocalObject(const ScriptVariableKey *key)
{
    int result = DAT_00B5940C;
    ScriptVariable *var = FindVariable(const_cast<ScriptVariableKey *>(key), 4);
    if (var != 0)
        return reinterpret_cast<int>(var->value);
    Stub::ReturnFalse();
    return result;
}

// FUNCTION: 0x007030A0
unsigned int ScriptVariableTable::ForScript_GetLocalPlayer(const ScriptVariableKey *key)
{
    unsigned int result = 0;
    ScriptVariable *var = FindVariable(const_cast<ScriptVariableKey *>(key), 6);
    if (var != 0)
        result = reinterpret_cast<unsigned int>(var->value);
    return result;
}

// FUNCTION: 0x007030C0
CScriptEvent *ScriptVariableTable::ForScript_GetLocalEvent(const ScriptVariableKey *key)
{
    ScriptVariable *var = FindVariable(const_cast<ScriptVariableKey *>(key), 8);
    return var ? new CScriptEvent(*static_cast<CScriptEvent *>(var->value)) : new CScriptEvent();
}

// FUNCTION: 0x00703210
CGameEffect *ScriptVariableTable::ForScript_GetLocalEffect(const ScriptVariableKey *key)
{
    ScriptVariable *var = FindVariable(const_cast<ScriptVariableKey *>(key), 10);
    if (var)
        return new CGameEffect(*static_cast<CGameEffect *>(var->value));
    return new CGameEffect(0);
}

// FUNCTION: 0x007032C0
void *ScriptVariableTable::ForScript_GetLocalItemProperty(const ScriptVariableKey *key)
{
    ScriptVariable *var = FindVariable(const_cast<ScriptVariableKey *>(key), 11);
    if (var != 0)
        return new CGameEffect(*static_cast<CGameEffect *>(var->value));
    return new CGameEffect(0);
}

// FUNCTION: 0x00703DB0
void ScriptVariableTable::ForScript_SetLocalInt(const ScriptVariableKey *key, int value, int create, bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 1, create);
    if (var != 0)
    {
        var->value = reinterpret_cast<void *>(value);
        if (flag)
            var->flag = 1;
    }
    else
    {
        Stub::ReturnFalse();
    }
}

// FUNCTION: 0x00703DF0
void ScriptVariableTable::ForScript_SetLocalFloat(const ScriptVariableKey *key, float value, int create, bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 2, create);
    if (var != 0)
    {
        memcpy(&var->value, &value, sizeof(value));
        if (flag)
            var->flag = 1;
    }
    else
    {
        Stub::ReturnFalse();
    }
}

// FUNCTION: 0x00703E30
void ScriptVariableTable::ForScript_SetLocalString(const ScriptVariableKey *key, ECBase::ECString *value, int create,
                                                   bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 3, create);
    if (var != 0)
    {
        *static_cast<ECBase::ECString *>(var->value) = *value;
        if (flag)
            var->flag = 1;
    }
    else
    {
        Stub::ReturnFalse();
    }
}

// FUNCTION: 0x00703E70
void ScriptVariableTable::ForScript_SetLocalObject(const ScriptVariableKey *key, int value, int create, bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 4, create);
    if (var != 0)
    {
        var->value = reinterpret_cast<void *>(value);
        if (flag)
            var->flag = 1;
    }
    else
    {
        Stub::ReturnFalse();
    }
}

// FUNCTION: 0x00703EB0
void ScriptVariableTable::ForScript_SetLocalLocation(const ScriptVariableKey *key, CScriptLocation *value, int create,
                                                     bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 5, create);
    if (var != 0)
    {
        CScriptLocation *cur = static_cast<CScriptLocation *>(var->value);
        if (cur == 0)
        {
            CScriptLocation *result = static_cast<CScriptLocation *>(::operator new(sizeof(CScriptLocation)));
            if (result != 0)
            {
                result->position.x = value->position.x;
                result->position.y = value->position.y;
                result->position.z = value->position.z;
                result->orientation.x = value->orientation.x;
                result->orientation.y = value->orientation.y;
                result->orientation.z = value->orientation.z;
                result->area = value->area;
            }
            else
            {
                result = 0;
                _ReadWriteBarrier();
            }
            var->value = result;
        }
        else
        {
            *reinterpret_cast<__m128 *>(&cur->position) = *reinterpret_cast<const __m128 *>(&value->position);
            *reinterpret_cast<__m128 *>(&cur->orientation) = *reinterpret_cast<const __m128 *>(&value->orientation);
            cur->area = value->area;
        }
        if (flag)
            var->flag = 1;
    }
}

// FUNCTION: 0x00703F50
void ScriptVariableTable::ForScript_SetLocalPlayer(const ScriptVariableKey *key, unsigned int value, int create,
                                                   bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 6, create);
    if (var != 0)
    {
        var->value = reinterpret_cast<void *>(value);
        if (flag)
            var->flag = 1;
    }
}

// FUNCTION: 0x00703F80
void ScriptVariableTable::ForScript_SetLocalEvent(const ScriptVariableKey *key, CScriptEvent *value, int create,
                                                  bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 8, create);
    if (var != 0)
    {
        CScriptEvent *current = static_cast<CScriptEvent *>(var->value);
        if (current == 0)
            var->value = new CScriptEvent(*value);
        else
            *current = *value;
        if (flag)
            var->flag = 1;
    }
}

// FUNCTION: 0x00704020
void ScriptVariableTable::ForScript_SetLocalCommand(const ScriptVariableKey *key, Command *value, int create, bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 9, create);
    if (var != 0)
    {
        Command *current = static_cast<Command *>(var->value);
        if (current == 0)
            var->value = new Command(*value);
        else
            current->CopyFrom(value);
        if (flag)
            var->flag = 1;
    }
}

// FUNCTION: 0x007040C0
void ScriptVariableTable::ForScript_SetLocalEffect(const ScriptVariableKey *key, CGameEffect *value, int create,
                                                   bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 10, create);
    if (var != 0)
    {
        CGameEffect *current = static_cast<CGameEffect *>(var->value);
        if (current == 0)
            var->value = new CGameEffect(*value);
        else
            current->operator=(value);
        if (flag)
            var->flag = 1;
    }
}

// FUNCTION: 0x00704160
void ScriptVariableTable::ForScript_SetLocalItemProperty(const ScriptVariableKey *key, void *value, int create,
                                                         bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 11, create);
    if (var != 0)
    {
        CGameEffect *current = static_cast<CGameEffect *>(var->value);
        if (current == 0)
            var->value = new CGameEffect(*static_cast<CGameEffect *>(value));
        else
            current->operator=(value);
        if (flag)
            var->flag = 1;
    }
}

// FUNCTION: 0x00704200
void ScriptVariableTable::ForScript_SetLocalResource(const ScriptVariableKey *key, ECBase::ECString *value, int create,
                                                     bool flag)
{
    ScriptVariable *var = FindOrCreateVariable(const_cast<ScriptVariableKey *>(key), 12, create);
    if (var != 0)
    {
        *static_cast<ECBase::ECString *>(var->value) = *value;
        if (flag)
            var->flag = 1;
    }
}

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
            return entry->unk0;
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
                cpb.unk0 = 0x89;
                cpb.unk4 = 1;
                cpb.unk8 = 2;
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
                cpb.unk0 = 0x88;
                cpb.unk4 = 1;
                cpb.unk8 = (quiet == 0);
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
#include "SmartData/Attribute.h"
#include <windows.h>
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCParty.h"
#include "CCCreatureStats.h"

class CCCreatureStats;

#include "CRules.h"

class CVirtualMachineStack
{
  public:
    int pad0[3];
    int *types;
    int *values;
    int GetDword_0x0();
    void Truncate(int index);
};

class CVirtualMachine
{
  public:
    int pad0[0x1738 / 4];
    CVirtualMachineStack stack;
    int StackPopInteger(int *out);
    int StackPopObject(unsigned int *out);
    int StackPushInteger(int value);
};

int CVirtualMachine::StackPopInteger(int *out)
{
    int n = stack.GetDword_0x0();
    if (n <= 0)
    {
        return 0;
    }
    --n;
    if (stack.types[n] != 3)
    {
        return 0;
    }
    *out = stack.values[n];
    stack.Truncate(n);
    return 1;
}

extern CVirtualMachine *g_VirtualMachine;
extern CClientExoApp *g_clientExoApp;
extern CRules *g_rules;

class ClientScriptCommand
{
  public:
    int ADDABILITY(int commandId, int argumentCount);
};

// FUNCTION: 0x006D9070
int ClientScriptCommand::ADDABILITY(int commandId, int argumentCount)
{
    unsigned int obj = 0xffffffff;
    if (g_VirtualMachine->StackPopObject(&obj) == 0)
        return -0x27f;
    int count = 0;
    if (g_VirtualMachine->StackPopInteger(&count) == 0)
        return -0x27f;
    int arg = 0;
    if (argumentCount > 2 && g_VirtualMachine->StackPopInteger(&arg) == 0)
        return -0x27f;
    CCCreature *creature = g_clientExoApp->GetCreatureById(obj);
    int out = 0;
    bool ok = g_rules->GetInt(1, (volatile int &)count, 0xe1a8f4ea, &out);
    int ability = count;
    if ((int)ability > 0 && creature && ok)
    {
        switch (commandId)
        {
        case 0x7c:
            if (out != 4)
            {
                creature->stats.Get()->AddAbility(ability, out, -1);
                if (arg && g_clientExoApp->GetParty()->IsInPartyPool(obj))
                {
                    CCParty *party = g_clientExoApp->GetParty();
                    party->notifications.AddUberAbilityAlert(obj, out, (volatile int &)count);
                }
            }
            break;
        case 0x7d: {
            CCCreatureStats *stats = creature->stats.Get();
            int result = stats->HasAbility(ability, out);
            if (!g_VirtualMachine->StackPushInteger(result))
                return -0x27e;
            break;
        }
        }
    }
    else if (commandId == 0x7d)
    {
        if (!g_VirtualMachine->StackPushInteger(0))
            return -0x27e;
    }
    return 0;
}
