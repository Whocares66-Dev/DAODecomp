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

#pragma intrinsic(_ReadBarrier)
#pragma intrinsic(_ReadWriteBarrier)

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
