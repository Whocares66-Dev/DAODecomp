// The original translation unit of the object 0x00714770..0x007169D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GuiFSCommand.h"
#include "GuiCommands.h"
#include "GuiExternal.h"
#include <string.h>
#include "ECBase/ECString.h"
#include "GUI/ScaleformManager.h"
#include <new>
#include "PlayMovieMessage.h"
#include "EclipseGame.h"
#include "GUI/GUIManager.h"
#include <windows.h>
#include "InputModes.h"
#include "InputModeGroup.h"
#include "GuiMovie.h"
#include "GUTF8Util.h"
#include "gfx/GFxPlayer.h"
#include <vector>
#include "Input/InputNameTable.h"
#include "PartyTactics.h"
#include "ECBase/ECDynArray.h"
#include <stdlib.h>
#include "WideStringStream.h"
#include "CRules.h"
#include "C2DASource.h"
#include "CClientExoApp.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "Ability.h"
#include "AbilityInstance.h"
#include "CCCreatureStats.h"
#include "GuiAbilityRecords.h"
#include "SmartData/TokenManager.h"
#include "SmartData/NullAttribute.h"
#include "SmartData/MemberIterator.h"
#include "StopMovieMessage.h"
#include "DateTimeLocalization.h"
#include "LocString.h"
#include "Input.h"
#include "OnlineFeatures.h"
#include "CCObject.h"
#include "IGUISystem.h"
#include <string>
#include "PushGUIScreenMessage.h"
#include "AddInsManager.h"
#include "MessageRegistry.h"
#include "Messages/PostedMessage.h"
#include <deque>
#include "ECBase/ECDynArrayOps.h"
// <windows.h> names these as macros; the class methods keep their own names
#undef SendMessage
#undef PostMessage

extern CRules *g_rules;

template <> void ECBase::ECDynArray<ECBase::ECString>::RemoveRange(unsigned int index, unsigned int count);

namespace Messages
{
// 0x00524BE0: the message a callback's text names, with its receiver
PostedMessage __cdecl FromCallbackText(const ECBase::ECString &text);

} // namespace Messages

// 0x0051C580, a free function (no header declares it yet): the cell at (row,
// column) as text
void Gui_Get2DACellAsString(C2DASource *table, ECBase::ECString *out, int row, int column);

// Inline Crc32Wide over s's characters as-is (does not lowercase; identical to HashLower below).
__forceinline unsigned int Hash(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), s.size());
}

// Identical to Hash above: computes Crc32Wide over s's characters as-is without lowercasing.
__forceinline unsigned int HashLower(const ECBase::ECString &s)
{
    return Crc32Wide(s.c_str(), s.size());
}

extern GUI::ScaleformManager *g_scaleformManager;

namespace Messages
{
void Post(void *message, void *receiver);

}

class GuiCursorHost
{
  public:
    int pad0[0xe4 / 4];
    ECBase::ECString cursor;
};

template __declspec(noinline) void std::basic_string<wchar_t, std::char_traits<wchar_t>,
                                                     ECMemory::StringAllocator<wchar_t> >::resize(size_type count);

// out of line in the exe (0x0051D2C0; ListMemberNames)
template __declspec(noinline) bool std::vector<ECBase::ECString>::empty() const;

void ReplaceDesignerTags(ECBase::ECString *text);

extern ECBase::ECDynArray<ECBase::ECString> g_guiContextStack;

// GUIManager::PlaySound (declared void*) takes the event name by reference
__forceinline void PlayEvent(const ECBase::ECString &eventName)
{
    GUI::GUIManager::Get()->PlaySound((void *)&eventName);
}

typedef std::vector<ECBase::ECString> GuiStringVector;

static __forceinline void EraseGuiStrings(GuiStringVector &strings, GuiStringVector::iterator first,
                                          GuiStringVector::iterator last)
{
    strings.erase(first, last);
}

// out of line in the exe (0x0053CC40), its body visible in this unit
template <> inline __declspec(noinline) int SmartData::Attribute<int>::Get() const throw()
{
    return this->value;
}

static __forceinline void SetReturnValue(GuiMovie *movie, const GFxValue &value)
{
    movie->GetMovieView()->SetExternalInterfaceRetVal(value);
}

static __forceinline unsigned int GetObjectId(const GFxValue &arg)
{
    return (unsigned int)arg.GetNumber();
}

static __forceinline AbilityInstance *ResolveAbilityInstance(const SmartData::TokenPath &path)
{
    return static_cast<AbilityInstance *>(SmartData::TokenManager::Get()->ResolvePath(path, 0));
}

// FUNCTION: 0x00713F00
void GuiExternal::IgnoreItemRequirements(GuiMovie *movie, const GFxValue *args, int flag)
{
    if (flag == 1)
    {
        double number = args->GetNumber();
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = (unsigned int)number;
        CCItem *item = app->GetItemById(id);
        if (item)
        {
            GFxValue value;
            value.SetBoolean(item->IgnoresRequirements());
            movie->GetMovieView()->SetExternalInterfaceRetVal(value);
        }
    }
}

// FUNCTION: 0x00713FE0
void GuiExternal::CanLevelUpFromCharacterSheet(GuiMovie *movie, const GFxValue *args, int mode)
{
    if (mode == 1)
    {
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = (unsigned int)(int)args->GetNumber();
        CCCreature *creature = app->GetCreatureById(id);
        if (creature != 0)
        {
            GFxValue value;
            value.SetBoolean(creature->CanLevelUp());
            movie->GetMovieView()->SetExternalInterfaceRetVal(value);
        }
    }
}

// FUNCTION: 0x007140C0
void GuiExternal::GetGender(GuiMovie *movie, const GFxValue *args, unsigned int count)
{
    if (count >= 1)
    {
        CClientExoApp *app = g_clientExoApp;
        unsigned int id = GetObjectId(*args);
        CCCreature *creature = app->GetCreatureById(id);
        int gender = 0;
        if (creature)
        {
            gender = creature->GetGender();
        }
        SetReturnValue(movie, GFxValue((double)gender));
    }
}

// FUNCTION: 0x007141A0
LocString CCItem::GetDescription()
{
    return *description.GetValueAddress();
}

// FUNCTION: 0x007141F0
void GuiExternal::GetItemAttributes(GuiMovie *movie, const GFxValue *args)
{
    CCItem *item = g_clientExoApp->GetItemById((unsigned int)args->GetNumber());
    if (item)
    {
        GFxValue values[17];
        values[0].SetNumber((double)item->CGameObject_data.Get());
        values[1].SetStringW(item->tagText.c_str());
        values[2].SetStringW(item->nameAttribute.GetValueAddress()->GetText()->c_str());
        values[3].SetStringW(item->GetDescription().GetText()->c_str());
        values[4].SetStringW(item->iconName.c_str());
        values[5].SetNumber((double)item->GetBaseItem());
        values[6].SetNumber((double)item->GetEquippableSlots());
        values[7].SetNumber((double)item->stackSize.Get());
        values[8].SetNumber((double)item->abilityId.Get());
        values[9].SetNumber((double)item->cost.Get());
        values[10].SetNumber((double)item->storeFlag.Get());
        values[11].SetBoolean(item->damaged.Get() != 0);
        values[12].SetNumber((double)item->GetRuneSlotCount());
        values[13].SetNumber((double)item->GetRuneSlotMask());
        values[14].SetBoolean(item->newlyAcquired.Get());
        values[15].SetBoolean(item->irremovable.Get());
        values[16].SetBoolean(item->indestructible.Get());
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Value, "_root.ReturnedItemAttributes", 0, values, 17,
                                                GFxMovie::SV_Sticky);
    }
}

// FUNCTION: 0x00714570
void GuiExternal::GetAbilityAttributes(GuiMovie *movie, const GFxValue *args)
{
    AbilityInstance *instance = ResolveAbilityInstance(SmartData::TokenPath(args->GetString(), '.'));
    if (instance != 0)
    {
        Ability *ability = instance->abilityTemplate.Get();
        GFxValue values[6];
        values[0].SetNumber(static_cast<double>(ability->abilityId.Get()));
        values[1].SetNumber(static_cast<double>(ability->m078.Get()));
        values[2].SetStringW(ability->m0D0.GetValueAddress()->c_str());
        values[3].SetNumber(static_cast<double>(ability->type.Get()));
        values[4].SetNumber(static_cast<double>(ability->m168.Get()));
        values[5].SetNumber(static_cast<double>(static_cast<int>(instance->error.Get())));
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Value, "_root.ReturnedAbilityAttributes", 0, values, 6,
                                                GFxMovie::SV_Sticky);
    }
}

// FUNCTION: 0x00714770
void GuiFSCommand::ListTacticItems(GuiMovie *param_1, char *param_2)
{
    ECBase::ECDynArray<int> items(0);
    int target = atoi(param_2);
    PartyTactics::ListItems(target, &items);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(),
                                              items.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714860
void GuiFSCommand::ListTacticTargets(GuiMovie *param_1, char *param_2)
{
    ECBase::ECDynArray<unsigned int> ids(0);
    ECBase::ECDynArray<unsigned int> objects(0);
    unsigned creature = atoi(param_2);
    PartyTactics::ListTargets(creature, &ids, &objects);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, ids.GetData(), ids.size(),
                                              GFxMovie::SV_Sticky);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "_root.fsc_retval2", 0, objects.GetData(),
                                              objects.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714A00
void GuiFSCommand::ListTacticBaseConditions(GuiMovie *param_1, char *param_2)
{
    ECBase::ECDynArray<unsigned int> items(0);
    int n = atoi(param_2);
    PartyTactics::ListBaseConditions(n, &items);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(),
                                              items.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714AF0
void GuiFSCommand::ListTacticConditions(GuiMovie *movie, const char *text)
{
    ECBase::ECDynArray<unsigned int> ids(0);
    ECBase::ECDynArray<unsigned int> objects(0);
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    int first = str.CheckedSubstring(0, pos).WideToLongSigned();
    int second = str.CheckedSubstring(pos + 1, 0xffffffff).WideToLongSigned();
    PartyTactics::ListConditions(first, second, &ids, &objects);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, ids.GetData(), ids.size(),
                                            GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "_root.fsc_retval2", 0, objects.GetData(), objects.size(),
                                            GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714D30
void GuiFSCommand::ListTacticModalAbilities(GuiMovie *param_1, char *param_2)
{
    ECBase::ECDynArray<unsigned int> items(0);
    int n = atoi(param_2);
    PartyTactics::ListModalAbilities(n, &items);
    param_1->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(),
                                              items.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714E20
void GuiFSCommand::ListTacticActions(GuiMovie *movie, const char *text)
{
    WideStringStream stream;
    stream << text;
    unsigned creature = 0xffffffff;
    stream.stream >> creature;
    int target = 0;
    stream.stream >> target;
    int conditionBase = 0;
    stream.stream >> conditionBase;
    ECBase::ECDynArray<unsigned int> actions(0);
    PartyTactics::ListCommands(creature, target, conditionBase, &actions);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, actions.GetData(),
                                            actions.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714FD0
void GuiFSCommand::ListTacticAbilities(GuiMovie *movie, const char *text)
{
    WideStringStream stream;
    stream << text;
    unsigned creature = 0xffffffff;
    stream.stream >> creature;
    int target = 0;
    stream.stream >> target;
    int conditionBase = 0;
    stream.stream >> conditionBase;
    ECBase::ECDynArray<unsigned int> abilities(0);
    PartyTactics::ListAbilities(creature, target, conditionBase, &abilities);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, abilities.GetData(),
                                            abilities.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00715180
void GuiFSCommand::CreatureCanUseItem(GuiMovie *movie, const char *name)
{
    ECBase::ECString fallback(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int cid = 0xffffffff;
    ss.stream >> cid;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    CCItem *item = g_clientExoApp->GetItemById(cid);
    if (creature != 0 && item != 0)
    {
        int canUse = creature->ForScript_CanUseItem(item);
        movie->SetFSCommandReturnValue(GFxValue((Double)canUse));
    }
}

// FUNCTION: 0x007152F0
void GuiFSCommand::GetItemStat(GuiMovie *movie, const char *name)
{
    ECBase::ECString fallback(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int stat = 0;
    ss.stream >> stat;
    CCItem *item = g_clientExoApp->GetItemById(id);
    if (item != 0)
    {
        movie->SetFSCommandReturnValue(GFxValue((Double)item->GetStat(stat)));
    }
}

// FUNCTION: 0x00715440
void GuiFSCommand::GetItemRequirements(GuiMovie *movie, const char *name)
{
    ECBase::ECString arg(name);
    WideStringStream ss;
    ss << name;
    ECBase::ECString result;
    unsigned int itemId = 0xFFFFFFFF;
    ss.stream >> itemId;
    unsigned int creatureId = 0xFFFFFFFF;
    ss.stream >> creatureId;

    ECBase::ECString prefix = *LocString(0x5213a).GetText() + ": ";
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (item != 0)
    {
        if (!item->IgnoresRequirements())
        {
            for (int i = 0; i < item->GetRequirementCount(); ++i)
            {
                float value = 0.0f;
                int property = 0;
                bool meets = true;
                // Reconstruction workaround, not recovered source: never runs and emits no code. The
                // original keeps meets in memory with its `true` stored before GetRequirement; taking
                // its address in dead code (likely a compiled-out debug macro) does the same in VC8.
                if (false)
                    ss.stream >> meets;
                item->GetRequirement(i, &property, &value, creature);
                if (property != 0)
                {
                    if (creature != 0)
                        meets = creature->MeetsItemRequirement(item, i);
                    int strref = 0;
                    ECBase::ECString desc = prefix + ECBase::ECString((long)value, (const wchar_t *)0);
                    C2DASource *table = g_rules->gdaStore->FindTable(0x62);
                    if (table != 0)
                    {
                        table->GetIntByRowId(property, 0xafea8efb, &strref);
                        if (strref == 0)
                        {
                            ECBase::ECString text;
                            table->GetStringByRowId(property, 0x1f872a59, &text);
                            desc.append(L" ?(" + text + L")");
                        }
                        else
                        {
                            desc.append(L" " + *LocString(strref).GetText());
                        }
                    }
                    result.append(ECBase::ECString((long)meets, (const wchar_t *)0) + L";" + desc + L";");
                }
            }
        }
        C2DASource *table = g_rules->gdaStore->FindTable(0x6b);
        if (table != 0)
        {
            ECBase::ECDynArray<SmartData::Attribute<int> > &props = *item->properties.GetValueAddress();
            for (unsigned int i = 0; i < props.size(); ++i)
            {
                int propType = 0;
                table->GetIntByRowId(props[i].Get(), 0x4fe5e973, &propType);
                if (propType == 3)
                {
                    int strref = 0;
                    ECBase::ECString desc;
                    table->GetIntByRowId(props[i].Get(), 0xb133f6f9, &strref);
                    if (strref == 0)
                    {
                        ECBase::ECString text;
                        table->GetStringByRowId(props[i].Get(), 0xb49ca166, &text);
                        desc = L"?(" + text + L")";
                    }
                    else
                    {
                        desc = *LocString(strref).GetText();
                    }
                    bool meets = true;
                    if (creature != 0)
                    {
                        meets = creature->MeetsItemPropertyCondition(item, i);
                    }
                    result.append(ECBase::ECString((long)meets, (const wchar_t *)0) + L";" + desc + L";");
                }
            }
        }
        if (creature != 0 && item->GetEquippableSlots() != 0 && !creature->HasEquippableSlotMatch(item))
        {
            result.append(L"0;CANNOT_EQUIP_ON_CREATURE;");
        }
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x00715CA0
void GuiFSCommand::HasAbility(GuiMovie *movie, const char *name)
{
    ECBase::ECString text(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int ability = 0;
    ss.stream >> ability;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        if (stats != 0)
        {
            bool b = stats->HasAbility(ability, 0);
            int value = (int)b;
            movie->SetFSCommandReturnValue(GFxValue((Double)value));
        }
    }
}

// FUNCTION: 0x00715E10
void GuiFSCommand::HasAbilityPreRequisites(GuiMovie *movie, const char *name)
{
    ECBase::ECString label(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0xffffffff;
    ss.stream >> id;
    unsigned int abilityId = 0;
    ss.stream >> abilityId;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature)
    {
        CCCreatureStats *stats = creature->stats.Get();
        if (stats)
        {
            GFxValue ret;
            ret.SetBoolean(stats->IsAbilityAvailable(abilityId));
            movie->SetFSCommandReturnValue(ret);
        }
    }
}

// FUNCTION: 0x00715F70
void GuiFSCommand::FirstPrereqOf(GuiMovie *movie, const char *name)
{
    ECBase::ECString label(name);
    WideStringStream ss;
    ss << name;
    unsigned int id = 0;
    ss.stream >> id;
    unsigned int root = GuiAbilityRecords::FindPrereqRoot(id, 0x14);
    Double d = (Double)root;
    GFxValue v(d);
    movie->SetFSCommandReturnValue(v);
}

// FUNCTION: 0x007160B0
void GuiFSCommand::GetObjectNameByID(GuiMovie *movie, const char *name)
{
    ECBase::ECString tmp(name);
    WideStringStream ss;
    ss << name;
    unsigned id = 0xffffffff;
    ss.stream >> id;
    CCObject *obj = g_clientExoApp->GetObjectById(id);
    ECBase::ECString result(L"");
    if (obj != 0)
    {
        result = *((LocString *)obj->nameAttribute.GetValueAddress())->GetText();
    }
    movie->SetFSCommandReturnValue(GFxValue(result.c_str()));
}

// FUNCTION: 0x00716250
void GuiFSCommand::IsModalAbilityActive(GuiMovie *movie, const char *name)
{
    ECBase::ECString key(name);
    WideStringStream ss;
    ss << name;
    unsigned id = 0xffffffff;
    ss.stream >> id;
    unsigned abilityId = 0;
    ss.stream >> abilityId;
    CCCreature *creature = g_clientExoApp->GetCreatureById(id);
    if (creature)
    {
        CCCreatureStats *stats = creature->stats.Get();
        unsigned value = abilityId;
        value = stats->activeModalAbilities.VectorContains(value);
        movie->SetFSCommandReturnValue(GFxValue((Double)(int)value));
    }
    else
    {
        GFxValue v;
        v.SetBoolean(false);
        movie->SetFSCommandReturnValue(v);
    }
}

// FUNCTION: 0x007163D0
void GuiFSCommand::HasAchievement(GuiMovie *movie, const char *name)
{
    ECBase::ECString key(name);
    WideStringStream ss;
    ss << name;
    ECBase::ECString s;
    s.ReadFrom(ss.stream);
    GFxValue ret;
    unsigned char has = EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(s);
    bool flag;
    memcpy(&flag, &has, sizeof(flag));
    ret.SetBoolean(flag);
    movie->SetFSCommandReturnValue(ret);
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).

// the CRC of the narrowed name over the wide name's length: the narrow copy is
// made before the length is read
static __forceinline unsigned int HashName(const ECBase::PoolCharString &narrow, const ECBase::ECString &name)
{
    unsigned int length = name.length();
    return Crc32((const unsigned char *)narrow.c_str(), length);
}

static void __cdecl GetGameStateValue_NoOp(GuiMovie *, const char *)
{
}

// From src/GUI/0x00716540_GuiCommands_RegisterDragonAgeCommands.cpp
// FUNCTION: 0x00716540
void GuiCommands::RegisterDragonAgeCommands(GuiCommands *commandTable)
{
    commandTable->RegisterFSCommand(L"ListTacticTargets", (FSCommandFn)GuiFSCommand::ListTacticTargets);
    commandTable->RegisterFSCommand(L"ListTacticBaseConditions", (FSCommandFn)GuiFSCommand::ListTacticBaseConditions);
    commandTable->RegisterFSCommand(L"ListTacticConditions", (FSCommandFn)GuiFSCommand::ListTacticConditions);
    commandTable->RegisterFSCommand(L"ListTacticActions", (FSCommandFn)GuiFSCommand::ListTacticActions);
    commandTable->RegisterFSCommand(L"ListTacticAbilities", (FSCommandFn)GuiFSCommand::ListTacticAbilities);
    commandTable->RegisterFSCommand(L"ListTacticModalAbilities", (FSCommandFn)GuiFSCommand::ListTacticModalAbilities);
    commandTable->RegisterFSCommand(L"ListTacticItems", (FSCommandFn)GuiFSCommand::ListTacticItems);
    commandTable->RegisterFSCommand(L"CreatureCanUseItem", (FSCommandFn)GuiFSCommand::CreatureCanUseItem);
    commandTable->RegisterFSCommand(L"GetItemStat", (FSCommandFn)GuiFSCommand::GetItemStat);
    commandTable->RegisterFSCommand(L"GetItemRequirements", (FSCommandFn)GuiFSCommand::GetItemRequirements);
    commandTable->RegisterFSCommand(L"HasAbility", (FSCommandFn)GuiFSCommand::HasAbility);
    commandTable->RegisterFSCommand(L"FirstPrereqOf", (FSCommandFn)GuiFSCommand::FirstPrereqOf);
    commandTable->RegisterFSCommand(L"GetObjectNameByID", (FSCommandFn)GuiFSCommand::GetObjectNameByID);
    commandTable->RegisterFSCommand(L"IsModalAbilityActive", (FSCommandFn)GuiFSCommand::IsModalAbilityActive);
    commandTable->RegisterFSCommand(L"HasAchievement", (FSCommandFn)GuiFSCommand::HasAchievement);
    commandTable->RegisterFSCommand(L"HasAbilityPreRequisites", (FSCommandFn)GuiFSCommand::HasAbilityPreRequisites);
    commandTable->RegisterExternalInterface(L"IgnoreItemRequirements",
                                            (ExternalInterfaceFn)GuiExternal::IgnoreItemRequirements);
    commandTable->RegisterExternalInterface(L"CanLevelUpFromCharacterSheet",
                                            (ExternalInterfaceFn)GuiExternal::CanLevelUpFromCharacterSheet);
    commandTable->RegisterExternalInterface(L"GetItemAttributes", (ExternalInterfaceFn)GuiExternal::GetItemAttributes);
    commandTable->RegisterExternalInterface(L"GetAbilityAttributes",
                                            (ExternalInterfaceFn)GuiExternal::GetAbilityAttributes);
    commandTable->RegisterExternalInterface(L"GetGender", (ExternalInterfaceFn)GuiExternal::GetGender);
}
