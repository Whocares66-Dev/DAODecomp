#include <vector>
#include "ECBase/ECDynArray.h"

template <> void std::vector<int>::_Tidy() throw();
template <> void std::vector<unsigned int>::_Tidy() throw();

#include "CAppearance.h"
#include "CCArea.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCItem.h"
#include "CCModule.h"
#include "CCParty.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "CreatureProperties.h"
#include "CreatureProperty.h"
#include "ECBase/ECString.h"
#include "ECFileAccess/Aliases.h"
#include "Equipment.h"
#include "Inventory.h"
#include "ItemIteratorHandle.h"
#include "ItemLocationKey.h"
#include "Money.h"
#include "PortraitProperties.h"
#include "SaveGame.h"
#include "TiXml.h"
#include "TiXmlDeclaration.h"
#include "TiXmlDocument.h"

extern CRules *g_rules;

// Out of line in the exe (the folded getter 0x0053CC40); its body is visible to
// the unit, so the stored-ID loop keeps the range in registers across the call.
template <> inline __declspec(noinline) unsigned int SmartData::Attribute<unsigned int>::Get() throw()
{
    return this->value;
}

inline TiXmlString::~TiXmlString()
{
    if (rep_ != nullrep_)
    {
        ::operator delete(rep_);
    }
}

inline TiXmlDocument::~TiXmlDocument()
{
}

static __forceinline CCCreature *GetHeroCreature(CClientExoApp *app)
{
    return app->GetCreatureById(app->GetParty()->GetHero());
}

static __forceinline C2DASource *FindTableByNameRef(GdaStore *store, const ECBase::ECString &name)
{
    return store->FindTableByName(const_cast<ECBase::ECString *>(&name));
}

static __forceinline float GetPropTotal(CreatureProperties *props, unsigned int id)
{
    if (id < 1000 && id < props->size() && *props->GetOrDefault(id))
    {
        return (*props->GetProperty(id))->GetTotal();
    }
    return 0.0f;
}

static __forceinline float GetPropCurrent(CreatureProperties *props, unsigned int id)
{
    if (id < 1000 && id < props->size() && *props->GetOrDefault(id))
    {
        return (*props->GetProperty(id))->GetCurrent();
    }
    return 0.0f;
}

static __forceinline bool MatchesStoredId(unsigned int index, const unsigned int &id, unsigned int count,
                                          ECBase::ECDynArray<unsigned int> &ids)
{
    const unsigned int &stored = index < count ? ids.ElementAt(index) : ECBase::ECDynArray<unsigned int>::s_default;
    return id == stored;
}

namespace GUI
{
void WriteHeroStatsXml();
}

static __forceinline void WriteAbilityList(TiXmlElement *root, CCCreatureStats *stats, int abilityType,
                                           const char *listName, const char *entryName)
{
    TiXmlElement *list = new TiXmlElement(listName);
    root->LinkEndChild(list);
    AbilityList *abilities = static_cast<AbilityList *>(stats->GetAbilityVector(abilityType));
    for (unsigned int i = 0; i < abilities->size(); ++i)
    {
        int id = 0;
        ECBase::ECString label;
        g_rules->GetInt(1, *abilities->GetOrDefault(i), 0x66fbc936, &id);
        g_rules->GetString(1, *abilities->GetOrDefault(i), 0xb49ca166, &label);
        TiXmlElement *elem = new TiXmlElement(entryName);
        elem->SetAttribute("Index", i);
        elem->SetAttribute("ID", id);
        list->LinkEndChild(elem);
    }
}

static __forceinline void WriteHeroicStats(TiXmlElement *root, CreatureProperties *props, unsigned int tableId,
                                           const char *listName)
{
    TiXmlElement *heroicList = new TiXmlElement(listName);
    root->LinkEndChild(heroicList);
    C2DASource *heroicTable = g_rules->gdaStore->FindTable(tableId);
    if (heroicTable != 0)
    {
        ECBase::ECString name;
        int nameCol = heroicTable->FindColumn(0x1f872a59);
        int idCol = heroicTable->FindColumn(0x66fbc936);
        for (int r = 1; r < heroicTable->vf14(); ++r)
        {
            int id;
            heroicTable->GetStringByIndices(r, nameCol, &name);
            heroicTable->GetIntByIndices(r, idCol, &id);
            TiXmlElement *elem = new TiXmlElement(name.ToUtf8().c_str());
            elem->SetAttribute("ID", id);
            elem->SetAttribute("Current", (int)props->GetCurrent(id));
            elem->SetAttribute("Base", (int)props->GetBase(id));
            elem->SetAttribute("Total", (int)props->GetTotal(id));
            heroicList->LinkEndChild(elem);
        }
    }
}

static __forceinline void WriteHeroStats(ECBase::ECString &filePath)
{
    ECBase::ECString folderName;
    if (g_clientExoApp->GetParty() == 0)
    {
        return;
    }
    CCCreature *hero = GetHeroCreature(g_clientExoApp);
    SaveGame *save = g_clientExoApp->saveGame;
    if (hero == 0)
    {
        return;
    }
    if (save != 0)
    {
        folderName = save->characterFolderName;
        filePath = ECFileAccess::Aliases::Get()->Find(static_cast<const ECBase::ECString &>(L"PLAYERS")).c_str() +
                   save->characterFolderName + "\\" + folderName + L".xml";
    }
    if (filePath.size() == 0)
    {
        return;
    }

    TiXmlDocument doc("HeroStats.xml");
    TiXmlDeclaration *decl = new TiXmlDeclaration("1.0", "UTF-8", "");
    TiXmlElement *root = new TiXmlElement("PlayerCharacter");
    doc.LinkEndChild(decl);
    doc.LinkEndChild(root);

    CAppearance *appearance = hero->appearance;
    CCCreatureStats *stats = hero->stats.Get();
    if (appearance == 0 || stats == 0)
    {
        return;
    }

    CCModule *mod = g_clientExoApp->GetModule();
    ECBase::ECString areaName;
    if (mod != 0)
    {
        CCArea *area = mod->CurrentArea();
        if (area != 0 && &area->areaName != 0)
        {
            areaName = *area->areaName.GetText();
        }
    }

    CreatureProperties *props = &stats->properties;
    int xpNeeded = 0;
    int xp = (int)GetPropTotal(props, 0x13);
    C2DASource *expTable = FindTableByNameRef(g_rules->gdaStore, L"exptable");
    if (expTable != 0)
    {
        int rows = expTable->vf14();
        for (int r = 0; r < rows; ++r)
        {
            expTable->GetIntByRowIndex(r, 0xa0f02e99, &xpNeeded);
            if (xpNeeded > xp)
            {
                break;
            }
        }
    }

    ECBase::ECString *heroName = hero->nameAttribute.GetValueAddress()->GetText();
    root->SetAttribute("Name", heroName->ToUtf8().c_str());
    root->SetAttribute("Folder", folderName.ToUtf8().c_str());
    root->SetAttribute("Portrait", (folderName + "_portrait.png").ToUtf8().c_str());
    root->SetAttribute("Avatar", (folderName + ".jpg").ToUtf8().c_str());
    int race = stats->GetRacialType();
    root->SetAttribute("Race", race);
    root->SetAttribute("Class", stats->GetClass());
    root->SetAttribute("Gender", (int)appearance->gender);
    root->SetAttribute("Area", areaName.ToUtf8().c_str());
    root->SetAttribute("Origin", stats->GetBackground());
    root->SetAttribute("SoundSet", hero->soundSetName.ToUtf8().c_str());
    SmartData::Attribute<Money *, SmartData::PointerMemberLookup> *moneyAttr = &hero->inventory.Get()->money;
    Money *money = moneyAttr->Get();
    root->SetAttribute("Money", money->total.Get());
    root->SetAttribute("CurrentHealth", (int)GetPropCurrent(props, 7));
    root->SetAttribute("MaxHealth", (int)GetPropTotal(props, 7));
    root->SetAttribute("CurrentStamina", (int)GetPropCurrent(props, 8));
    root->SetAttribute("MaxStamina", (int)GetPropTotal(props, 8));
    root->SetAttribute("Level", hero->GetLevel());
    root->SetAttribute("XP", xp);
    root->SetAttribute("XPNeeded", xpNeeded);
    root->SetAttribute("Platform", "PC");
    if (hero->portraitProperties.Get() != 0)
    {
        root->SetAttribute("Tint", (int)hero->portraitProperties.Get()->portraitTint.Get());
    }

    WriteAbilityList(root, stats, 2, "SpellList", "Spell");
    WriteAbilityList(root, stats, 1, "TalentList", "Talent");
    WriteAbilityList(root, stats, 3, "SkillList", "Skill");

    TiXmlElement *statList = new TiXmlElement("StatList");
    root->LinkEndChild(statList);
    unsigned int statIds[6] = {1, 2, 3, 4, 5, 6};
    for (unsigned int i = 0; i < 6; ++i)
    {
        ECBase::ECString statName;
        g_rules->gdaStore->FindTable(0x62)->GetStringByRowId(statIds[i], 0x1f872a59, &statName);
        TiXmlElement *elem = new TiXmlElement(statName.ToUtf8().c_str());
        elem->SetAttribute("Base", (int)props->GetBase(statIds[i]));
        elem->SetAttribute("Modifier", (int)props->GetModifier(statIds[i]));
        statList->LinkEndChild(elem);
    }

    WriteHeroicStats(root, props, 0x10d, "HeroicStatList");
    WriteHeroicStats(root, props, 0x10e, "HeroicPartyStatList");

    unsigned int activeSet = hero->equipment.Get()->GetActiveWeaponSet();
    ECBase::ECDynArray<unsigned int> storedIds(0);
    Equipment *eq = hero->equipment.Get();
    if (eq != 0)
    {
        eq->GetStoredItemIds(storedIds);
    }
    TiXmlElement *eqElem = new TiXmlElement("EquippedItems");
    eqElem->SetAttribute("ActiveSet", activeSet);
    root->LinkEndChild(eqElem);

    {
        ItemIteratorHandle it(hero->equipment.Get());
        while (it.IsValid() && it.handle != 0)
        {
            if (it.handle->Current() != 0)
            {
                unsigned int slot = it.GetLocation().slot;
                CCItem *item = it.handle != 0 ? it.handle->Current() : 0;
                ECBase::ECString itemName(*item->nameAttribute.GetValueAddress()->GetText());
                int stackSize = item->stackSize.Get();
                TiXmlElement *slotElem = new TiXmlElement("Slot");
                slotElem->SetAttribute("Index", slot);
                if (slot == 0 || slot == 1 || slot == 2)
                {
                    bool found = false;
                    for (unsigned int j = 0; j < storedIds.InlineSize(); ++j)
                    {
                        if (MatchesStoredId(j, item->CGameObject_data.Get(), storedIds.InlineSize(), storedIds))
                        {
                            found = true;
                            break;
                        }
                    }
                    if (found)
                    {
                        slotElem->SetAttribute("Set", activeSet == 0 ? 1 : 0);
                    }
                    else
                    {
                        slotElem->SetAttribute("Set", activeSet);
                    }
                }
                slotElem->SetAttribute("ResRef", item->tagText.ToUtf8().c_str());
                if (stackSize > 1)
                {
                    slotElem->SetAttribute("StackSize", stackSize);
                }
                eqElem->LinkEndChild(slotElem);

                ECBase::ECDynArray<int> propIds(0);
                item->CollectProperties(&propIds, 1);
                if (propIds.size() != 0)
                {
                    TiXmlElement *propList = new TiXmlElement("ItemPropertyList");
                    slotElem->LinkEndChild(propList);
                    TiXmlElement *powerList = new TiXmlElement("ItemPropertyPowerList");
                    slotElem->LinkEndChild(powerList);
                    for (unsigned int j = 0; j < propIds.size(); ++j)
                    {
                        TiXmlElement *propElem = new TiXmlElement("ItemProperty");
                        propElem->SetAttribute("Index", j);
                        propElem->SetAttribute("ID", *propIds.GetOrDefault(j));
                        TiXmlElement *powerElem = new TiXmlElement("ItemPropertyPower");
                        powerElem->SetAttribute("Index", j);
                        int power = 0;
                        item->SumPropertyPower(*propIds.GetOrDefault(j), &power, 1);
                        powerElem->SetAttribute("ID", power);
                        propList->LinkEndChild(propElem);
                        powerList->LinkEndChild(powerElem);
                    }
                }
            }
            if (it.handle != 0)
                it.handle->Next();
        }
    }

    doc.SaveFile(filePath.ToNarrow().c_str());
}

// FUNCTION: 0x007B8ED0
void GUI::WriteHeroStatsXml()
{
    ECBase::ECString filePath;
    WriteHeroStats(filePath);
}
