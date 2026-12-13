// The original translation unit of the object 0x00714770..0x007169D0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "GuiCommands.h"
#include "GuiFSCommand.h"
#include "GuiExternal.h"

#include "Ability.h"
#include "AbilityInstance.h"
#include "C2DASource.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCItem.h"
#include "CCObject.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "EclipseGame.h"
#include "GuiAbilityRecords.h"
#include "GUI/ExternalReturnValue.h"
#include "LocString.h"
#include "OnlineFeatures.h"
#include "PartyTactics.h"
#include "SmartData/TokenManager.h"
#include "WideStringStream.h"
#include <stdlib.h>

extern CRules *g_rules;

static inline unsigned int GetObjectId(const GFxValue &argument)
{
    return static_cast<unsigned int>(argument.GetNumber());
}

// FUNCTION: 0x00713F00
void GuiExternal::IgnoreItemRequirements(GuiMovie *movie, const GFxValue *args, unsigned int flag)
{
    if (flag == 1)
    {
        const unsigned int id = GetObjectId(*args);
        CClientExoApp *app = g_clientExoApp;
        CCItem *item = app->GetItemById(id);
        if (item)
        {
            GFxValue value;
            value.SetBoolean(item->IgnoresRequirements());
            GUI::SetExternalReturnValue(movie, value);
        }
    }
}

// FUNCTION: 0x00713FE0
void GuiExternal::CanLevelUpFromCharacterSheet(GuiMovie *movie, const GFxValue *args, unsigned int mode)
{
    if (mode == 1)
    {
        CClientExoApp *app = g_clientExoApp;
        // This command converts through a signed integer before looking up the creature.
        const unsigned int id = static_cast<int>(args->GetNumber());
        CCCreature *creature = app->GetCreatureById(id);
        if (creature != 0)
        {
            GFxValue value;
            value.SetBoolean(creature->CanLevelUp());
            GUI::SetExternalReturnValue(movie, value);
        }
    }
}

// FUNCTION: 0x007140C0
void GuiExternal::GetGender(GuiMovie *movie, const GFxValue *args, unsigned int count)
{
    if (count >= 1)
    {
        CClientExoApp *app = g_clientExoApp;
        const unsigned int id = GetObjectId(*args);
        CCCreature *creature = app->GetCreatureById(id);
        int gender = 0;
        if (creature)
        {
            gender = creature->GetGender();
        }
        GUI::SetExternalReturnValue(movie, GFxValue(gender));
    }
}

// FUNCTION: 0x007141A0
LocString CCItem::GetDescription()
{
    return *description.GetValueAddress();
}

// FUNCTION: 0x007141F0
void GuiExternal::GetItemAttributes(GuiMovie *movie, const GFxValue *args, unsigned int)
{
    CCItem *item = g_clientExoApp->GetItemById(GetObjectId(*args));
    if (item)
    {
        GFxValue values[17];
        values[0].SetNumber(item->CGameObject_data.Get());
        values[1].SetStringW(item->tagText.c_str());
        values[2].SetStringW(item->nameAttribute.GetValueAddress()->GetText()->c_str());
        values[3].SetStringW(item->GetDescription().GetText()->c_str());
        values[4].SetStringW(item->iconName.c_str());
        values[5].SetNumber(item->GetBaseItem());
        values[6].SetNumber(item->GetEquippableSlots());
        values[7].SetNumber(item->stackSize.Get());
        values[8].SetNumber(item->abilityId.Get());
        values[9].SetNumber(item->cost.Get());
        values[10].SetNumber(item->storeFlag.Get());
        values[11].SetBoolean(item->damaged.Get() != 0);
        values[12].SetNumber(item->GetRuneSlotCount());
        values[13].SetNumber(item->GetRuneSlotMask());
        values[14].SetBoolean(item->newlyAcquired.Get());
        values[15].SetBoolean(item->irremovable.Get());
        values[16].SetBoolean(item->indestructible.Get());
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Value, "_root.ReturnedItemAttributes", 0, values,
                                                _countof(values), GFxMovie::SV_Sticky);
    }
}

// FUNCTION: 0x00714570
void GuiExternal::GetAbilityAttributes(GuiMovie *movie, const GFxValue *args, unsigned int)
{
    AbilityInstance *instance = static_cast<AbilityInstance *>(
        SmartData::TokenManager::Get()->ResolvePath(SmartData::TokenPath(args->GetString(), '.'), 0));
    if (instance != 0)
    {
        Ability *ability = instance->abilityTemplate.Get();
        GFxValue values[6];
        values[0].SetNumber(ability->abilityId.Get());
        values[1].SetNumber(ability->useType.Get());
        values[2].SetStringW(ability->icon.GetValueAddress()->c_str());
        values[3].SetNumber(ability->guiType.Get());
        values[4].SetNumber(ability->prereqAbilityId.Get());
        values[5].SetNumber(static_cast<int>(instance->error.Get()));
        movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Value, "_root.ReturnedAbilityAttributes", 0, values,
                                                _countof(values), GFxMovie::SV_Sticky);
    }
}

// FUNCTION: 0x00714770
void GuiFSCommand::ListTacticItems(GuiMovie *movie, const char *text)
{
    ECBase::ECDynArray<int> items(0);
    int target = atoi(text);
    PartyTactics::ListItems(target, &items);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, items.GetData(),
                                            items.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714860
void GuiFSCommand::ListTacticTargets(GuiMovie *movie, const char *text)
{
    ECBase::ECDynArray<unsigned int> ids(0);
    ECBase::ECDynArray<unsigned int> objects(0);
    unsigned creature = atoi(text);
    PartyTactics::ListTargets(creature, &ids, &objects);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, ids.GetData(), ids.size(),
                                            GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "_root.fsc_retval2", 0, objects.GetData(), objects.size(),
                                            GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714A00
void GuiFSCommand::ListTacticBaseConditions(GuiMovie *movie, const char *text)
{
    ECBase::ECDynArray<unsigned int> conditions(0);
    int target = atoi(text);
    PartyTactics::ListBaseConditions(target, &conditions);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, conditions.GetData(),
                                            conditions.size(), GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714AF0
void GuiFSCommand::ListTacticConditions(GuiMovie *movie, const char *text)
{
    ECBase::ECDynArray<unsigned int> ids(0);
    ECBase::ECDynArray<unsigned int> objects(0);
    ECBase::ECString str(text);
    unsigned pos = str.find(L' ', 0);
    int conditionBase = str.CheckedSubstring(0, pos).WideToLongSigned();
    int target = str.CheckedSubstring(pos + 1, 0xffffffff).WideToLongSigned();
    PartyTactics::ListConditions(conditionBase, target, &ids, &objects);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, ids.GetData(), ids.size(),
                                            GFxMovie::SV_Sticky);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, "_root.fsc_retval2", 0, objects.GetData(), objects.size(),
                                            GFxMovie::SV_Sticky);
}

// FUNCTION: 0x00714D30
void GuiFSCommand::ListTacticModalAbilities(GuiMovie *movie, const char *text)
{
    ECBase::ECDynArray<unsigned int> abilities(0);
    unsigned int creatureId = atoi(text);
    PartyTactics::ListModalAbilities(creatureId, &abilities);
    movie->GetMovieView()->SetVariableArray(GFxMovie::SA_Int, GuiMovie::s_fscRetvalPath, 0, abilities.GetData(),
                                            abilities.size(), GFxMovie::SV_Sticky);
}

static inline void ReadTacticSelection(WideStringStream &input, unsigned int &creature, int &target, int &conditionBase)
{
    creature = 0xffffffff;
    input.stream >> creature;
    target = 0;
    input.stream >> target;
    conditionBase = 0;
    input.stream >> conditionBase;
}

// FUNCTION: 0x00714E20
void GuiFSCommand::ListTacticActions(GuiMovie *movie, const char *text)
{
    WideStringStream stream;
    stream << text;
    unsigned creature;
    int target, conditionBase;
    ReadTacticSelection(stream, creature, target, conditionBase);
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
    unsigned creature;
    int target, conditionBase;
    ReadTacticSelection(stream, creature, target, conditionBase);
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
    unsigned int creatureId = 0xffffffff;
    ss.stream >> creatureId;
    unsigned int itemId = 0xffffffff;
    ss.stream >> itemId;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    CCItem *item = g_clientExoApp->GetItemById(itemId);
    if (creature != 0 && item != 0)
    {
        int canUse = creature->ForScript_CanUseItem(item);
        movie->SetFSCommandReturnValue(GFxValue(canUse));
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
        movie->SetFSCommandReturnValue(GFxValue(item->GetStat(stat)));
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
                    ECBase::ECString desc = prefix + ECBase::ECString(static_cast<long>(value), 0);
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
                    result.append(ECBase::ECString(static_cast<long>(meets), 0) + L";" + desc + L";");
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
                    result.append(ECBase::ECString(static_cast<long>(meets), 0) + L";" + desc + L";");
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
    unsigned int creatureId = 0xffffffff;
    ss.stream >> creatureId;
    unsigned int abilityId = 0;
    ss.stream >> abilityId;
    CCCreature *creature = g_clientExoApp->GetCreatureById(creatureId);
    if (creature != 0)
    {
        CCCreatureStats *stats = creature->stats.Get();
        if (stats != 0)
        {
            Double hasAbility = stats->HasAbility(abilityId, 0);
            movie->SetFSCommandReturnValue(GFxValue(hasAbility));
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
    Double prerequisite = root;
    GFxValue result(prerequisite);
    movie->SetFSCommandReturnValue(result);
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
        result = *obj->nameAttribute.GetValueAddress()->GetText();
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
        Double isActive = stats->activeModalAbilities.VectorContains(abilityId);
        movie->SetFSCommandReturnValue(GFxValue(isActive));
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
    ret.SetBoolean(EclipseGame::Get()->GetOnlineFeatures()->HasAchievementByName(s));
    movie->SetFSCommandReturnValue(ret);
}

// From src/GUI/0x00716540_GuiCommands_RegisterDragonAgeCommands.cpp
// FUNCTION: 0x00716540
void GuiCommands::RegisterDragonAgeCommands(GuiCommands *commandTable)
{
    commandTable->RegisterFSCommand(L"ListTacticTargets", GuiFSCommand::ListTacticTargets);
    commandTable->RegisterFSCommand(L"ListTacticBaseConditions", GuiFSCommand::ListTacticBaseConditions);
    commandTable->RegisterFSCommand(L"ListTacticConditions", GuiFSCommand::ListTacticConditions);
    commandTable->RegisterFSCommand(L"ListTacticActions", GuiFSCommand::ListTacticActions);
    commandTable->RegisterFSCommand(L"ListTacticAbilities", GuiFSCommand::ListTacticAbilities);
    commandTable->RegisterFSCommand(L"ListTacticModalAbilities", GuiFSCommand::ListTacticModalAbilities);
    commandTable->RegisterFSCommand(L"ListTacticItems", GuiFSCommand::ListTacticItems);
    commandTable->RegisterFSCommand(L"CreatureCanUseItem", GuiFSCommand::CreatureCanUseItem);
    commandTable->RegisterFSCommand(L"GetItemStat", GuiFSCommand::GetItemStat);
    commandTable->RegisterFSCommand(L"GetItemRequirements", GuiFSCommand::GetItemRequirements);
    commandTable->RegisterFSCommand(L"HasAbility", GuiFSCommand::HasAbility);
    commandTable->RegisterFSCommand(L"FirstPrereqOf", GuiFSCommand::FirstPrereqOf);
    commandTable->RegisterFSCommand(L"GetObjectNameByID", GuiFSCommand::GetObjectNameByID);
    commandTable->RegisterFSCommand(L"IsModalAbilityActive", GuiFSCommand::IsModalAbilityActive);
    commandTable->RegisterFSCommand(L"HasAchievement", GuiFSCommand::HasAchievement);
    commandTable->RegisterFSCommand(L"HasAbilityPreRequisites", GuiFSCommand::HasAbilityPreRequisites);
    commandTable->RegisterExternalInterface(L"IgnoreItemRequirements", GuiExternal::IgnoreItemRequirements);
    commandTable->RegisterExternalInterface(L"CanLevelUpFromCharacterSheet", GuiExternal::CanLevelUpFromCharacterSheet);
    commandTable->RegisterExternalInterface(L"GetItemAttributes", GuiExternal::GetItemAttributes);
    commandTable->RegisterExternalInterface(L"GetAbilityAttributes", GuiExternal::GetAbilityAttributes);
    commandTable->RegisterExternalInterface(L"GetGender", GuiExternal::GetGender);
}
