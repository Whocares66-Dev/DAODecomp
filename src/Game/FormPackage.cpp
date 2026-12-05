#include "PCH/GamePCH.h"
#include "FormPackage.h"
#include "FormSlot.h"
#include "CCObject.h"
#include "RimRefCount.h"
#include "SpellRimSlots.h"

FormSlot FormPackage::s_slots[9] = {
    {0x186F0, L"GolemForm.rim", L"", false},
    {0x186F1, L"MouseForm.rim", L"", false},
    {0x186F3, L"BurningForm.rim", L"", false},
    {0x186F4, L"SpiritForm.rim", L"", false},
    {0x4270, L"SpiderForm.rim", L"", false},
    {0x4272, L"BearForm.rim", L"", false},
    {0x5B, L"SummonBear.rim", L"bear_black.utc", false},
    {0x5D, L"SummonSpider.rim", L"spider_poisonous.utc", false},
    {0x3EC, L"SummonWolf.rim", L"wolf.utc", false},
};

// FUNCTION: 0x007064B0
void __cdecl FormPackage::WaitLoadedForAbility(int ability)
{
    for (unsigned i = 0; i < 9; ++i)
    {
        if (s_slots[i].abilityId == ability && s_slots[i].loaded)
        {
            SpellRimSlots::WaitUntilLoaded(&s_slots[i].rimName);
            return;
        }
    }
}

// FUNCTION: 0x00706E70
void FormPackage::AcquireForAbility(int ability)
{
    for (unsigned i = 0; i < 9; ++i)
    {
        if (s_slots[i].abilityId == ability && s_slots[i].loaded)
        {
            RimRefCount::Acquire(&s_slots[i].rimName);
            return;
        }
    }
}

// FUNCTION: 0x00706EB0
void __cdecl FormPackage::ReleaseForAbility(int ability)
{
    for (unsigned i = 0; i < 9; ++i)
    {
        if (s_slots[i].abilityId == ability && s_slots[i].loaded)
        {
            RimRefCount::Release(&s_slots[i].rimName);
            return;
        }
    }
}

// FUNCTION: 0x00706F30
void __cdecl FormPackage::ReleaseForCreatureTemplate(void *creature)
{
    ECBase::ECString local(static_cast<CCObject *>(creature)->wsA);
    if (local.size() != 0)
    {
        unsigned i = 0;
        do
        {
            if (s_slots[i].loaded && s_slots[i].templateName.EqualsNoCase(local))
            {
                RimRefCount::Release(&s_slots[i].rimName);
                break;
            }
            ++i;
        } while (i < 9);
    }
}
