// The original translation unit of the object 0x00627D50..0x00629F90 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "Alert.h"
#include "Notifications.h"
#include "Ability.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "Game/ScriptConstants.h"
#include "GuiAbilityRecords.h"
#include "Journal.h"
#include "LocString.h"
#include "SmartData/IndexedPointerArrayTraits.h"

extern CRules *g_rules;

template __declspec(noinline) void std::vector<Alert *>::resize(size_type); // 0x0063D330
extern template bool std::vector<unsigned int>::empty() const;

// FUNCTION: 0x00627D50
void Alert::SetQuest(const ECBase::ECString &questResRef, const ECBase::ECString &questName, bool questCompleted)
{
    this->questResRef.Set(questResRef);
    this->questName.Set(questName);
    this->questCompleted.Set(questCompleted);
}

// FUNCTION: 0x00627DA0 ECBase::ECDynArray<Alert* >::At

// FUNCTION: 0x00627DD0
Alert::Alert()
    : type(0u), objectId(0xffffffffu), portrait(ECBase::ECString()), questResRef(ECBase::ECString()),
      questName(ECBase::ECString()), questCompleted(false), customText(ECBase::ECString()),
      customIcon(ECBase::ECString()), isNew(true), integerArg(0), wasUber(false)
{
    AddNamedMember(L"Type", &type);
    AddNamedMember(L"ObjectID", &objectId);
    AddNamedMember(L"Portrait", &portrait);
    AddNamedMember(L"QuestResRef", &questResRef);
    AddNamedMember(L"QuestName", &questName);
    AddNamedMember(L"QuestCompleted", &questCompleted);
    AddNamedMember(L"CustomText", &customText);
    AddNamedMember(L"CustomIcon", &customIcon);
    AddNamedMember(L"New", &isNew);
    AddNamedMember(L"IntegerArg", &integerArg);
    AddNamedMember(L"WasUber", &wasUber);
}

// FUNCTION: 0x00628400 Alert::~Alert

// FUNCTION: 0x00628500
int Notifications::FindByType(int type)
{
    const unsigned int alertType = type;
    for (unsigned int i = 0; i < alerts.GetValueAddress()->size(); ++i)
    {
        if ((*alerts.GetValueAddress())[i]->type.Get() == alertType)
            return i;
    }
    return -1;
}

// FUNCTION: 0x006285F0 ECBase::ECDynArray<unsigned int>::Back

// FUNCTION: 0x00628650 ChunkPool<Alert>::Release

// FUNCTION: 0x00628770 ChunkPool<Alert>::ReleaseAll

// FUNCTION: 0x006287C0 SmartData::Attribute<ECBase::ECDynArray<Alert *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::~Attribute

// FUNCTION: 0x00628840 SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert *> >::GetMemberName

// FUNCTION: 0x006288C0 SmartData::Attribute<ECBase::ECDynArray<Alert *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::GetMemberName

// FUNCTION: 0x006288E0 SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<Alert *> >::GetValue

// FUNCTION: 0x00628920 SmartData::Attribute<ECBase::ECDynArray<Alert *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator

// FUNCTION: 0x00628970
void Notifications::RemoveByType(int type)
{
    int index = FindByType(type);
    if (index != -1)
    {
        pool.Release(alerts.GetValueAddress()->GetOrDefault(index));
        alerts.GetValueAddressForChange()->RemoveAt(index);
        alerts.NotifyObservers();
    }
}

// FUNCTION: 0x006289E0 ChunkPool<Alert>::~ChunkPool

// FUNCTION: 0x00628A90 SmartData::Attribute<ECBase::ECDynArray<Alert *>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::Attribute

// FUNCTION: 0x00628B10 ChunkPool<Alert>::Grow

// FUNCTION: 0x00628BC0 ChunkPool<Alert>::Acquire

// FUNCTION: 0x00628CB0
Notifications::~Notifications()
{
    for (unsigned int i = 0; i < alerts.GetValueAddress()->size(); ++i)
    {
        pool.Release(alerts.GetValueAddress()->GetOrDefault(i));
    }
    alerts.GetValueAddressForChange()->Clear(false);
    uberAlerts.GetValueAddress()->DestroyAll(0);
}

// FUNCTION: 0x00628E10
void Notifications::ForScript_ShowSpecUnlockedNotification(unsigned int rowId)
{
    Alert *a = new Alert();
    a->type.Set(11);
    C2DASource *table = g_rules->gdaStore->FindTable(3);
    ECBase::ECString title;
    ECBase::ECString text;
    if (table != 0)
    {
        int value = 0;
        if (table->GetIntByRowId(rowId, 0x3273f70d, &value))
        {
            LocString loc(value);
            title = *loc.GetText();
        }
        table->GetStringByRowId(rowId, 0xbcddb871, &text);
    }
    a->customText.Set(title);
    a->customIcon.Set(text);
    ECBase::ECDynArray<Alert *> *entries = uberAlerts.GetValueAddress();
    entries->push_back(a);
    uberAlerts.NotifyObservers();
}

// FUNCTION: 0x00628FE0
void Notifications::AddUberQuestAlert(ECBase::ECString *questResRef, ECBase::ECString *questName, int priority)
{
    Alert *alert = new Alert();
    alert->type.Set(1);
    alert->questResRef.Set(*questResRef);
    alert->questName.Set(*questName);
    alert->questCompleted.Set(false);
    alert->integerArg.Set(priority);
    uberAlerts.GetValueAddress()->push_back(alert);
    uberAlerts.NotifyObservers();
}

// FUNCTION: 0x006290E0
void Notifications::AddUberCodexAlert(ECBase::ECString *resref, ECBase::ECString *name)
{
    Alert *alert = new Alert();
    alert->type.Set(2);
    alert->questResRef.Set(*resref);
    alert->questName.Set(*name);
    alert->questCompleted.Set(false);
    uberAlerts.GetValueAddress()->push_back(alert);
    uberAlerts.NotifyObservers();
}

// FUNCTION: 0x006291C0
void Notifications::AddUberAbilityAlert(int objectId, unsigned int abilityType, unsigned int abilityId)
{
    Ability *record = GuiAbilityRecords::Find(abilityId);
    if (!record || record->guiType.Get() == 12)
        return;
    Alert *alert = new Alert();
    alert->type.Set(7);
    alert->objectId.Set(objectId);
    alert->integerArg.Set(abilityId);
    CCCreature *creature = g_clientExoApp->GetCreatureById(objectId);
    if (creature != 0)
    {
        ECBase::ECString *portrait = creature->portrait.GetValueAddress();
        alert->portrait.Set(*portrait);
    }
    unsigned int stringId = record->nameStrRef.Get();
    LocString name(stringId);
    ECBase::ECString *icon = record->icon.GetValueAddress();
    ECBase::ECString *text = name.GetText();
    alert->customText.Set(*text);
    alert->customIcon.Set(*icon);
    ECBase::ECDynArray<Alert *> *entries = uberAlerts.GetValueAddress();
    entries->push_back(alert);
    uberAlerts.NotifyObservers();
}

// FUNCTION: 0x00629360
void Notifications::ForScript_ShowAreaUnlockedNotification(ECBase::ECString *title, ECBase::ECString *icon)
{
    Alert *alert = new Alert();
    alert->type.Set(10);
    alert->customText.Set(*title);
    alert->customIcon.Set(*icon);
    uberAlerts.GetValueAddress()->push_back(alert);
    uberAlerts.NotifyObservers();
}

// FUNCTION: 0x00629430 ChunkPool<Alert>::ChunkPool

// FUNCTION: 0x006294C0 ChunkPool<Alert>::AcquireAndInit

// FUNCTION: 0x00629520
Notifications::Notifications()
    : levelUpIds(0), alerts(ECBase::ECDynArray<Alert *>(0)), uberAlerts(ECBase::ECDynArray<Alert *>(0)), pool(0xd)
{
}

// FUNCTION: 0x00629620
void Notifications::AddItemsReceived()
{
    if (g_clientExoApp->GetGameMode() == ScriptConst::GM_LOADING)
        return;
    if (FindByType(3) != -1)
        return;
    {
        Alert *a = pool.AcquireAndInit();
        a->type.Set(3);
        alerts.GetValueAddress()->push_back(a);
    }
    alerts.NotifyObservers();
}

// FUNCTION: 0x00629690
void Notifications::AddMoney(int amount)
{
    if (g_clientExoApp->GetGameMode() == ScriptConst::GM_LOADING)
        return;
    Alert *a;
    int idx = FindByType(5);
    if (idx == -1)
    {
        a = pool.AcquireAndInit();
        a->type.Set(5);
        alerts.GetValueAddress()->push_back(a);
        alerts.NotifyObservers();
    }
    else
    {
        a = *alerts.GetValueAddress()->GetOrDefault(idx);
    }
    if (a != 0)
    {
        a->isNew.Set(true);
        a->integerArg.Set(amount);
        alerts.NotifyObservers();
    }
}

// FUNCTION: 0x00629770
void Notifications::SetLevelUp(unsigned int id, bool on)
{
    if (on)
    {
        if (levelUpIds.IndexOf(id) == -1)
        {
            levelUpIds.push_back(id);
        }
        if (FindByType(4) == -1)
        {
            Alert *a = pool.AcquireAndInit();
            a->type.Set(4);
            unsigned int v = levelUpIds.Back();
            a->objectId.Set(v);
            alerts.GetValueAddress()->push_back(a);
            alerts.NotifyObservers();
        }
    }
    else
    {
        levelUpIds.RemoveValue(id);
        if (!levelUpIds.empty())
        {
            int index = FindByType(4);
            if (index != -1)
            {
                unsigned int v = levelUpIds.Back();
                Alert *a = *alerts.GetValueAddress()->At(index);
                a->objectId.Set(v);
            }
        }
        else
        {
            RemoveByType(4);
        }
    }
}

// FUNCTION: 0x00629870
void Notifications::AddTacticsSlotAlert(int follower, int numTactics)
{
    if (FindByType(6) == -1)
    {
        Alert *alert = pool.AcquireAndInit();
        alert->type.Set(6);
        alert->integerArg.Set(numTactics);
        alert->objectId.Set(follower);
        alerts.GetValueAddress()->push_back(alert);
        alerts.NotifyObservers();
    }
}

// FUNCTION: 0x006298F0
void Notifications::AddApprovalChange(int follower, int amount)
{
    if (amount == 0)
    {
        return;
    }
    const unsigned int followerId = follower;
    int index = -1;
    for (unsigned int i = 0; i < alerts.GetValueAddress()->size(); ++i)
    {
        if ((*alerts.GetValueAddress())[i]->type.Get() == 8 &&
            (*alerts.GetValueAddress())[i]->objectId.Get() == followerId)
        {
            index = i;
            break;
        }
    }
    if (index == -1)
    {
        Alert *alert = pool.AcquireAndInit();
        alert->type.Set(8);
        alert->integerArg.Set(amount);
        alert->objectId.Set(followerId);
        alerts.GetValueAddressForChange()->push_back(alert);
        alerts.NotifyObservers();
    }
    else
    {
        ECBase::ECDynArray<Alert *> *entries = alerts.GetValueAddressForChange();
        Alert *alert = (*entries)[index];
        if (alert == 0)
        {
            return;
        }
        int total;
        if (alert->isNew.Get() == true)
        {
            total = alert->integerArg.Get() + amount;
        }
        else
        {
            total = amount;
            alert->isNew.Set(true);
        }
        if (total == 0)
        {
            entries->RemoveAt(index);
        }
        else
        {
            alert->integerArg.Set(total);
        }
        alerts.NotifyObservers();
    }
}

// FUNCTION: 0x00629AB0
void Notifications::AddOfferAlert()
{
    if (g_clientExoApp->GetGameMode() == ScriptConst::GM_LOADING)
        return;
    if (FindByType(9) != -1)
        return;
    {
        Alert *a = pool.AcquireAndInit();
        a->type.Set(9);
        alerts.GetValueAddress()->push_back(a);
    }
    alerts.NotifyObservers();
}

// FUNCTION: 0x00629B20
void Notifications::AddConnectionLostAlert()
{
    if (g_clientExoApp->GetGameMode() == ScriptConst::GM_LOADING)
        return;
    if (FindByType(12) != -1)
        return;
    {
        Alert *a = pool.AcquireAndInit();
        a->type.Set(12);
        alerts.GetValueAddress()->push_back(a);
    }
    alerts.NotifyObservers();
}

// FUNCTION: 0x00629B90
Alert *Notifications::GetOrCreateByType(int type)
{
    int idx = FindByType(type);
    Alert *result;
    if (idx < 0)
    {
        result = pool.AcquireAndInit();
        if (result != 0)
        {
            result->type.Set(type);
            alerts.GetValueAddress()->push_back(result);
        }
    }
    else
    {
        result = *alerts.GetValueAddress()->GetOrDefault(idx);
    }
    return result;
}

// FUNCTION: 0x00629C20
void Notifications::AddScreenshotAlert(ECBase::ECString *text, ECBase::ECString *icon, bool wasUber)
{
    if (g_clientExoApp->GetGameMode() != ScriptConst::GM_LOADING)
    {
        Alert *s = GetOrCreateByType(0);
        if (s != 0)
        {
            s->customText.Set(*text);
            s->customIcon.Set(*icon);
            s->wasUber.Set(wasUber);
            alerts.NotifyObservers();
        }
    }
}

// FUNCTION: 0x00629CA0
void Notifications::AddJournalAlert(ECBase::ECString *plot, ECBase::ECString *text, bool flag, bool wasUber)
{
    if (g_clientExoApp->GetGameMode() != ScriptConst::GM_LOADING)
    {
        Alert *a = GetOrCreateByType(1);
        if (a != 0)
        {
            a->SetQuest(*plot, *text, flag);
            a->wasUber.Set(wasUber);
            alerts.NotifyObservers();
        }
    }
}

// FUNCTION: 0x00629D00
void Notifications::AddCodexAlert(ECBase::ECString *entry, bool wasUber)
{
    if (g_clientExoApp->GetGameMode() != ScriptConst::GM_LOADING)
    {
        Alert *a = GetOrCreateByType(2);
        if (a != 0)
        {
            a->SetQuest(*entry, "", false);
            a->wasUber.Set(wasUber);
            alerts.NotifyObservers();
        }
    }
}

// FUNCTION: 0x00629DC0
void Notifications::AddAbilityAlert(unsigned int objectID, unsigned int abilityId, bool wasUber)
{
    Ability *record = GuiAbilityRecords::Find(abilityId);
    if (!record || record->guiType.Get() == 12)
        return;
    Alert *alert = GetOrCreateByType(7);
    if (!alert)
        return;
    alert->integerArg.Set(record->abilityType.Get());
    alert->objectId.Set(objectID);
    alert->wasUber.Set(wasUber);
    alerts.NotifyObservers();
}

// FUNCTION: 0x00629E50
void Notifications::HideUberAlert()
{
    if (uberAlerts.GetValueAddress()->InlineSize() != 0)
    {
        ECBase::ECDynArray<Alert *> *entries = uberAlerts.GetValueAddressForChange();
        Alert *a = (*entries)[0];
        if (a != 0)
        {
            switch (a->type.Get())
            {
            case 1: {
                bool flag = false;
                Journal *j = g_clientExoApp->GetJournal();
                if (j != 0)
                {
                    flag = j->IsInCompletedPlots(*a->questResRef.GetValueAddress());
                }
                AddJournalAlert(a->questResRef.GetValueAddress(), a->questName.GetValueAddress(), flag, true);
                break;
            }
            case 2:
                AddCodexAlert(a->questResRef.GetValueAddress(), true);
                break;
            case 7:
                AddAbilityAlert(a->objectId.Get(), a->integerArg.Get(), true);
                break;
            }
            delete a;
        }
        entries->RemoveAt(0);
        uberAlerts.NotifyObservers();
    }
}
