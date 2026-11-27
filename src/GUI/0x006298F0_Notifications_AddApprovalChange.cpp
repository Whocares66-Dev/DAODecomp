#include "Notifications.h"
#include "Alert.h"
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
template<> void vector<Alert*>::push_back(Alert* const&);
}

struct ArrayBounds {
    Alert** first;
    Alert** last;
    __forceinline ArrayBounds(const ArrayBounds& other) : first(other.first) {
        if (first) last = other.last;
    }
};

static __forceinline unsigned int BoundsSize(ECBase::ECDynArray<Alert*>* v)
{
    ArrayBounds b = *reinterpret_cast<const ArrayBounds*>(&v->RawFirstRef());
    return b.first ? (unsigned int)(b.last - b.first) : 0u;
}

static __forceinline Alert*& FirstAt(ECBase::ECDynArray<Alert*>* v, unsigned int i)
{
    if (i < BoundsSize(v)) {
        Alert** base = v->RawFirst();
        return base[i];
    }
    return ECBase::ECDynArray<Alert*>::s_default;
}

static __forceinline Alert*& SecondAt(ECBase::ECDynArray<Alert*>* v, unsigned int i)
{
    Alert** first = v->RawFirst();
    unsigned int count = first != 0 ? (unsigned int)(v->RawLast() - first) : 0u;
    if (i < count) {
        _ReadWriteBarrier();
        return *(first + i);
    }
    return ECBase::ECDynArray<Alert*>::s_default;
}

// FUNCTION: 0x006298F0
void Notifications::AddApprovalChange(int follower, int amount)
{
    if (amount == 0) {
        return;
    }
    unsigned int index = 0;
    ECBase::ECDynArray<Alert*>* list = alerts.GetValueAddress();
    for (;; ++index) {
        if (index >= BoundsSize(list)) {
            goto create;
        }
        if (FirstAt(list, index)->type.Get() == 8 &&
            SecondAt(list, index)->objectId.Get() == (unsigned int)follower) {
            break;
        }
    }
    if (index == (unsigned int)-1) {
    create:
        Alert* __restrict alert = pool.NewAlert();
        Alert* entry = alert;
        alert->type.Set(8);
        alert->integerArg.Set(amount);
        alert->objectId.Set(follower);
        alerts.GetValueAddress()->push_back(entry);
        alerts.NotifyObservers();
    } else {
        ECBase::ECDynArray<Alert*>* v = alerts.GetValueAddress();
        Alert* alert = (*static_cast<const ECBase::ECDynArray<Alert*>*>(v))[index];
        if (alert == 0) {
            return;
        }
        int total;
        if (alert->isNew.Get() == true) {
            total = alert->integerArg.Get() + amount;
        } else {
            total = amount;
            alert->isNew.Set(true);
        }
        if (total == 0) {
            v->RemoveAt(index);
        } else {
            alert->integerArg.Set(total);
        }
        alerts.NotifyObservers();
    }
}
