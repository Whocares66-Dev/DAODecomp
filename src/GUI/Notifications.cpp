#include "Notifications.h"
#include "Alert.h"
#include "Ability.h"
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CRules.h"
#include "GuiAbilityRecords.h"
#include "Journal.h"
#include "LocString.h"
#include <intrin.h>

extern CRules *g_rules;

template <> void std::vector<Alert *>::_Tidy();

static __forceinline unsigned int AlertCount(ECBase::ECDynArray<Alert *> &array)
{
    Alert **first = array.RawFirst();
    if (!first)
        return 0;

    Alert **last;
    const unsigned char *from = reinterpret_cast<const unsigned char *>(&array.RawLastRef());
    unsigned char *to = reinterpret_cast<unsigned char *>(&last);
    for (unsigned int n = 0; n < sizeof(last); ++n)
        to[n] = from[n];

    return static_cast<unsigned int>(last - first);
}

#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

template <> bool std::vector<void *>::empty() const;
template <> void std::vector<Alert *>::push_back(Alert *const &);

struct ArrayBounds
{
    Alert **first;
    Alert **last;
    __forceinline ArrayBounds(const ArrayBounds &other) : first(other.first)
    {
        if (first)
            last = other.last;
    }
};

static __forceinline unsigned int BoundsSize(ECBase::ECDynArray<Alert *> *v)
{
    ArrayBounds b = *reinterpret_cast<const ArrayBounds *>(&v->RawFirstRef());
    return b.first ? (unsigned int)(b.last - b.first) : 0u;
}

static __forceinline Alert *&FirstAt(ECBase::ECDynArray<Alert *> *v, unsigned int i)
{
    if (i < BoundsSize(v))
    {
        Alert **base = v->RawFirst();
        return base[i];
    }
    return ECBase::ECDynArray<Alert *>::s_default;
}

static __forceinline Alert *&SecondAt(ECBase::ECDynArray<Alert *> *v, unsigned int i)
{
    Alert **first = v->RawFirst();
    unsigned int count = first != 0 ? (unsigned int)(v->RawLast() - first) : 0u;
    if (i < count)
    {
        _ReadWriteBarrier();
        return *(first + i);
    }
    return ECBase::ECDynArray<Alert *>::s_default;
}

static __forceinline Alert *&FindAt(ECBase::ECDynArray<Alert *> *v, unsigned int i)
{
    if (i < BoundsSize(v))
    {
        Alert **base = v->RawFirst();
        _ReadBarrier();
        return base[i];
    }
    return ECBase::ECDynArray<Alert *>::s_default;
}

// FUNCTION: 0x00628500
int Notifications::FindByType(int type)
{
    unsigned int i = 0;
    ECBase::ECDynArray<Alert *> *v = alerts.GetValueAddress();
    while (i < BoundsSize(v))
    {
        if (FindAt(v, i)->type.Get() == (unsigned int)type)
            return i;
        ++i;
    }
    return -1;
}

// FUNCTION: 0x00628970
void Notifications::RemoveByType(int type)
{
    unsigned int index = FindByType(type);
    if (index != 0xffffffff)
    {
        pool.Release(reinterpret_cast<void **>(alerts.GetValueAddress()->GetOrDefault(index)));
        reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(alerts.GetValueAddress())->RemoveAt(index);
        alerts.NotifyObservers();
    }
}

// From src/GUI/0x00628CB0_Notifications_Notifications.cpp
// FUNCTION: 0x00628CB0
Notifications::~Notifications()
{
    unsigned int i = 0;
    ECBase::ECDynArray<Alert *> *arr = alerts.GetValueAddress();
    for (; i < AlertCount(*arr); ++i)
    {
        pool.Release(reinterpret_cast<void **>(arr->GetOrDefault(i)));
    }
    alerts.GetValueAddress()->Clear(false);
    uberAlerts.GetValueAddress()->DestroyAll(0);
}

static __forceinline void SetupSpecUnlocked(Notifications *self, Alert *__restrict a, Alert *entry, unsigned int rowId)
{
    a->type.Set(0xb);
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
    ECBase::ECDynArray<Alert *> *v = self->uberAlerts.GetValueAddress();
    v->push_back(entry);
    self->uberAlerts.NotifyObservers();
}

// FUNCTION: 0x00628E10
void Notifications::ForScript_ShowSpecUnlockedNotification(unsigned int rowId)
{
    Alert *a = new Alert();
    SetupSpecUnlocked(this, a, a, rowId);
}

static __forceinline void SetupUberQuest(Notifications *self, Alert *__restrict alert, Alert *a, void *questResRef,
                                         void *questName, int priority)
{
    alert->type.Set(1);
    alert->questResRef.Set(*reinterpret_cast<const ECBase::ECString *>(questResRef));
    alert->questName.Set(*reinterpret_cast<const ECBase::ECString *>(questName));
    alert->questCompleted.Set(false);
    alert->integerArg.Set(priority);
    self->uberAlerts.GetValueAddress()->push_back(a);
    self->uberAlerts.NotifyObservers();
}

// FUNCTION: 0x00628FE0
void Notifications::AddUberQuestAlert(void *questResRef, void *questName, int priority)
{
    Alert *__restrict alert = new Alert();
    SetupUberQuest(this, alert, alert, questResRef, questName, priority);
}

static __forceinline void SetupUberCodex(Notifications *self, Alert *__restrict alert, Alert *a, void *resref,
                                         void *name)
{
    alert->type.Set(2);
    alert->questResRef.Set(*reinterpret_cast<const ECBase::ECString *>(resref));
    alert->questName.Set(*reinterpret_cast<const ECBase::ECString *>(name));
    alert->questCompleted.Set(false);
    self->uberAlerts.GetValueAddress()->push_back(a);
    self->uberAlerts.NotifyObservers();
}

// FUNCTION: 0x006290E0
void Notifications::AddUberCodexAlert(void *resref, void *name)
{
    Alert *__restrict alert = new Alert();
    SetupUberCodex(this, alert, alert, resref, name);
}

static __forceinline void SetupUberAbility(Notifications *self, Alert *__restrict pAVar5, Alert *a, Ability *rec,
                                           int abilityId, unsigned int a3)
{
    pAVar5->type.Set(7);
    pAVar5->objectId.Set(abilityId);
    pAVar5->integerArg.Set(a3);
    CCCreature *creature = g_clientExoApp->GetCreatureById(abilityId);
    if (creature != 0)
    {
        ECBase::ECString *p = creature->portrait.GetValueAddress();
        pAVar5->portrait.Set(*p);
    }
    unsigned int stringId = rec->m1C8.Get();
    LocString ls(stringId);
    ECBase::ECString *pvVar3 = rec->m0D0.GetValueAddress();
    ECBase::ECString *pvVar4 = ls.GetText();
    pAVar5->customText.Set(*pvVar4);
    pAVar5->customIcon.Set(*pvVar3);
    ECBase::ECDynArray<Alert *> *v = self->uberAlerts.GetValueAddress();
    v->push_back(a);
    self->uberAlerts.NotifyObservers();
}

// FUNCTION: 0x006291C0
void Notifications::AddUberAbilityAlert(int abilityId, unsigned int a2, unsigned int a3)
{
    Alert *pAVar5 = 0;
    Ability *rec = GuiAbilityRecords::Find(a3);
    if (rec != 0)
    {
        if (rec->type.Get() != 0xc)
        {
            Alert *a = new Alert();
            pAVar5 = a;
            SetupUberAbility(this, pAVar5, a, rec, abilityId, a3);
        }
    }
}

static __forceinline void SetupAreaUnlocked(Notifications *self, Alert *__restrict alert, Alert *entry,
                                            const ECBase::ECString &title, const ECBase::ECString &icon)
{
    alert->type.Set(10);
    alert->customText.Set(title);
    alert->customIcon.Set(icon);
    self->uberAlerts.GetValueAddress()->push_back(entry);
    self->uberAlerts.NotifyObservers();
}

// FUNCTION: 0x00629360
void Notifications::ForScript_ShowAreaUnlockedNotification(int title, int icon)
{
    Alert *__restrict alert = new Alert();
    SetupAreaUnlocked(this, alert, alert, *reinterpret_cast<const ECBase::ECString *>(title),
                      *reinterpret_cast<const ECBase::ECString *>(icon));
}

// From src/GUI/0x00629520_Notifications_Notifications.cpp
// FUNCTION: 0x00629520
Notifications::Notifications()
    : vec58(0), alerts(ECBase::ECDynArray<Alert *>(0)), uberAlerts(ECBase::ECDynArray<Alert *>(0)), pool(0xd)
{
}

// FUNCTION: 0x00629620
void Notifications::AddItemsReceived()
{
    if (g_clientExoApp->GetGameMode() == 9)
        return;
    if (FindByType(3) != -1)
        return;
    {
        Alert *a = pool.NewAlert();
        a->type.Set(3);
        alerts.GetValueAddress()->push_back(a);
    }
    alerts.NotifyObservers();
}

// FUNCTION: 0x00629690
void Notifications::AddMoney(int amount)
{
    if (g_clientExoApp->GetGameMode() == 9)
        return;
    Alert *a;
    unsigned idx = FindByType(5);
    if (idx == -1)
    {
        Alert *__restrict alert = pool.NewAlert();
        Alert *tmp = alert;
        alert->type.Set(5);
        alerts.GetValueAddress()->push_back(tmp);
        alerts.NotifyObservers();
        a = alert;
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
void Notifications::SetLevelUp(unsigned int id, Alert *p)
{
    if ((char)p != 0)
    {
        ECBase::ECDynArray<unsigned int> *pids = reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&vec58);
        if (pids->IndexOf(id) == -1)
        {
            pids->push_back(id);
        }
        if (FindByType(4) == -1)
        {
            Alert *__restrict a = pool.NewAlert();
            p = a;
            a->type.Set(4);
            unsigned int v = pids->Back();
            a->objectId.Set(v);
            alerts.GetValueAddress()->push_back(p);
            alerts.NotifyObservers();
        }
    }
    else
    {
        vec58.RemoveValue(reinterpret_cast<void *const &>(id));
        if (!vec58.empty())
        {
            int index = FindByType(4);
            if (index != -1)
            {
                unsigned int v = reinterpret_cast<ECBase::ECDynArray<unsigned int> *>(&vec58)->Back();
                Alert *a = *reinterpret_cast<Alert **>(alerts.GetValueAddress()->At(index));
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
        Alert *__restrict alert = pool.NewAlert();
        Alert *a = alert;
        alert->type.Set(6);
        alert->integerArg.Set(numTactics);
        alert->objectId.Set(follower);
        alerts.GetValueAddress()->push_back(a);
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
    unsigned int index = 0;
    ECBase::ECDynArray<Alert *> *list = alerts.GetValueAddress();
    for (;; ++index)
    {
        if (index >= BoundsSize(list))
        {
            goto create;
        }
        if (FirstAt(list, index)->type.Get() == 8 && SecondAt(list, index)->objectId.Get() == (unsigned int)follower)
        {
            break;
        }
    }
    if (index == (unsigned int)-1)
    {
    create:
        Alert *__restrict alert = pool.NewAlert();
        Alert *entry = alert;
        alert->type.Set(8);
        alert->integerArg.Set(amount);
        alert->objectId.Set(follower);
        alerts.GetValueAddress()->push_back(entry);
        alerts.NotifyObservers();
    }
    else
    {
        ECBase::ECDynArray<Alert *> *v = alerts.GetValueAddress();
        Alert *alert = (*static_cast<const ECBase::ECDynArray<Alert *> *>(v))[index];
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
            v->RemoveAt(index);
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
    if (g_clientExoApp->GetGameMode() == 9)
        return;
    if (FindByType(9) != -1)
        return;
    {
        Alert *a = pool.NewAlert();
        a->type.Set(9);
        alerts.GetValueAddress()->push_back(a);
    }
    alerts.NotifyObservers();
}

// FUNCTION: 0x00629B20
void Notifications::AddConnectionLostAlert()
{
    if (g_clientExoApp->GetGameMode() == 9)
        return;
    if (FindByType(12) != -1)
        return;
    {
        Alert *a = pool.NewAlert();
        a->type.Set(12);
        alerts.GetValueAddress()->push_back(a);
    }
    alerts.NotifyObservers();
}

// FUNCTION: 0x00629B90
void *Notifications::GetOrCreateByType(int type)
{
    int idx = FindByType(type);
    void *result;
    if (idx < 0)
    {
        void *r = pool.NewAlert();
        Alert *a = reinterpret_cast<Alert *>(r);
        result = r;
        if (r != 0)
        {
            a->type.Set(type);
            alerts.GetValueAddress()->push_back(a);
        }
    }
    else
    {
        result = *alerts.GetValueAddress()->GetOrDefault(idx);
    }
    return result;
}

// FUNCTION: 0x00629C20
void Notifications::AddScreenshotAlert(unsigned int a, unsigned int b, unsigned int c)
{
    if (g_clientExoApp->GetGameMode() != 9)
    {
        Alert *s = reinterpret_cast<Alert *>(GetOrCreateByType(0));
        if (s != 0)
        {
            s->customText.Set(*reinterpret_cast<const ECBase::ECString *>(a));
            s->customIcon.Set(*reinterpret_cast<const ECBase::ECString *>(b));
            reinterpret_cast<SmartData::Attribute<unsigned int> &>(s->wasUber).Set(c);
            alerts.NotifyObservers();
        }
    }
}

// FUNCTION: 0x00629CA0
void Notifications::AddJournalAlert(unsigned int plot, unsigned int text, bool flag, unsigned int count)
{
    if (g_clientExoApp->GetGameMode() != 9)
    {
        Alert *a = reinterpret_cast<Alert *>(GetOrCreateByType(1));
        if (a != 0)
        {
            a->SetQuest(*reinterpret_cast<const ECBase::ECString *>(plot),
                        *reinterpret_cast<const ECBase::ECString *>(text), flag);
            reinterpret_cast<SmartData::Attribute<unsigned int> &>(a->wasUber).Set(count);
            alerts.NotifyObservers();
        }
    }
}

// FUNCTION: 0x00629D00
void Notifications::AddCodexAlert(unsigned int entry, unsigned int flag)
{
    if (g_clientExoApp->GetGameMode() != 9)
    {
        Alert *a = reinterpret_cast<Alert *>(GetOrCreateByType(2));
        if (a != 0)
        {
            a->SetQuest(*reinterpret_cast<const ECBase::ECString *>(entry), "", false);
            reinterpret_cast<SmartData::Attribute<unsigned int> &>(a->wasUber).Set(flag);
            alerts.NotifyObservers();
        }
    }
}

// FUNCTION: 0x00629DC0
void Notifications::AddAbilityAlert(unsigned int objectID, unsigned int abilityId, bool wasUber)
{
    Ability *record = GuiAbilityRecords::Find(abilityId);
    if (!record || record->type.Get() == 12)
        return;
    Alert *__restrict alert = reinterpret_cast<Alert *>(GetOrCreateByType(7));
    if (!alert)
        return;
    alert->integerArg.Set(record->m068.Get());
    alert->objectId.Set(objectID);
    alert->wasUber.Set(wasUber);
    alerts.NotifyObservers();
}

// FUNCTION: 0x00629E50
void Notifications::HideUberAlert()
{
    ECBase::ECDynArray<Alert *> *p = uberAlerts.GetValueAddress();
    if (p->InlineSize() != 0)
    {
        ECBase::ECDynArray<Alert *> *d = uberAlerts.GetValueAddress();
        Alert **pp;
        if (d->RawFirst() == 0 || d->InlineSize() == 0)
        {
            pp = &ECBase::ECDynArray<Alert *>::s_default;
        }
        else
        {
            if (!(d->InlineSize() > 0))
            {
                _invalid_parameter_noinfo();
            }
            pp = d->RawFirst();
        }
        Alert *a = *pp;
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
                AddJournalAlert(reinterpret_cast<unsigned int>(a->questResRef.GetValueAddress()),
                                reinterpret_cast<unsigned int>(a->questName.GetValueAddress()), flag, 1);
                break;
            }
            case 2:
                AddCodexAlert(reinterpret_cast<unsigned int>(a->questResRef.GetValueAddress()), 1);
                break;
            case 7:
                AddAbilityAlert(a->objectId.Get(), static_cast<unsigned int>(a->integerArg.Get()), true);
                break;
            }
            delete a;
        }
        d->RemoveAt(0);
        uberAlerts.NotifyObservers();
        return;
    }
}
