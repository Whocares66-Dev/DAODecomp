#include "FormPackage.h"
#include "FormSlot.h"
#include "CCObject.h"
#include "RimRefCount.h"
#include "SpellRimSlots.h"

namespace FormPackage
{
extern FormSlot s_slots[9];
}

// FUNCTION: 0x007064B0
void __cdecl FormPackage::WaitLoadedForAbility(int ability)
{
    unsigned i = 0;
    char *p = &s_slots[0].loaded;
    while (*(int *)(p - 0x3c) != ability || *p == 0)
    {
        ++i;
        p += 0x40;
        if (i >= 9)
        {
            return;
        }
    }
    SpellRimSlots::WaitUntilLoaded(&s_slots[i]);
}

// FUNCTION: 0x00706E70
void FormPackage::AcquireForAbility(int ability)
{
    unsigned i = 0;
    char *p = &s_slots[0].loaded;
    while (*(int *)(p - 0x3c) != ability || *p == 0)
    {
        i = i + 1;
        p = p + 0x40;
        if (i >= 9)
        {
            return;
        }
    }
    RimRefCount::Acquire(&s_slots[i]);
}

// FUNCTION: 0x00706EB0
void __cdecl FormPackage::ReleaseForAbility(int ability)
{
    unsigned i = 0;
    char *p = &s_slots[0].loaded;
    while (*(int *)(p - 0x3c) != ability || *p == 0)
    {
        ++i;
        p += 0x40;
        if (i >= 9)
        {
            return;
        }
    }
    RimRefCount::Release(&s_slots[i]);
}

// FUNCTION: 0x00706F30
void __cdecl FormPackage::ReleaseForCreatureTemplate(void *creature)
{
    ECBase::ECString local(static_cast<CCObject *>(creature)->wsA);
    if (local.size() != 0)
    {
        unsigned i = 0;
        ECBase::ECString *p = reinterpret_cast<ECBase::ECString *>(&s_slots[0].pad_0000[0x1c]);
        do
        {
            if (*((char *)p + 0x1c) != 0 && p->EqualsNoCase(&local))
            {
                RimRefCount::Release(&s_slots[i]);
                break;
            }
            ++i;
            p = (ECBase::ECString *)((char *)p + 0x40);
        } while (i < 9);
    }
}
