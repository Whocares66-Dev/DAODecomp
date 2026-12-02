// The original translation unit of the object 0x00628500..0x00628650 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

static __forceinline void SetupAreaUnlocked(Notifications *self, Alert *__restrict alert, Alert *entry,
                                            const ECBase::ECString &title, const ECBase::ECString &icon)
{
    alert->type.Set(10);
    alert->customText.Set(title);
    alert->customIcon.Set(icon);
    self->uberAlerts.GetValueAddress()->push_back(entry);
    self->uberAlerts.NotifyObservers();
}
