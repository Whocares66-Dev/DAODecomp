#include "CCCreature.h"
#include "CAppearance.h"
#include "AppearanceCache.h"
#include "CCCombatData.h"
#include "Equipment.h"
#include "CCItem.h"
#include "CRules.h"
#include "AnimBase.h"

extern AppearanceCache g_appearanceCache;
extern CRules* g_rules;

static __forceinline void SetDrawn(CCCombatData* data, unsigned char drawn, int which)
{
    data->SetWeaponsDrawn(drawn, which);
}

static __forceinline unsigned AppearanceType(CAppearance* appearance)
{
    return appearance->appearanceType;
}

static __forceinline AppearanceCache::AppearanceEntry* AppearanceRow(CAppearance* appearance)
{
    return static_cast<AppearanceCache::AppearanceEntry*>(g_appearanceCache.GetEntry(AppearanceType(appearance)));
}

// FUNCTION: 0x006A56B0
void CCCreature::UpdateWeaponTrees(unsigned char isEquip, int eventId)
{
    std::wstring* p1 = &AppearanceRow(appearance)->s28;
    std::wstring* p2 = &AppearanceRow(appearance)->s44;
    CCCombatData* data1 = combatData;
    ECBase::ECString name1(data1->GetWeaponSetRecord().nameA);
    if (name1.size() == 0)
    {
        Equipment* eq = equipment.Get();
        CCItem* it = eq->slots.ItemIn(0);
        if (it != 0)
        {
            ECBase::ECString tmp;
            g_rules->GetString(6, it->GetBaseItem(), 0x8bf8fc78, &tmp);
            if (tmp.size() != 0)
            {
                name1 = tmp;
            }
        }
    }
    ECBase::ECString name2(combatData->GetWeaponSetRecord().nameB);
    if (name2.size() == 0)
    {
        Equipment* eq = equipment.Get();
        CCItem* it = eq->slots.ItemIn(0);
        if (it != 0)
        {
            ECBase::ECString tmp;
            g_rules->GetString(6, it->GetBaseItem(), 0x543cc507, &tmp);
            if (tmp.size() != 0)
            {
                name2 = tmp;
            }
        }
    }
    int which = 0;
    if (eventId == 3 || eventId == 5)
    {
        which = 1;
    }
    else if (eventId == 4 || eventId == 6)
    {
        which = 2;
    }
    AnimBase* anim = GetAnimation();
    if (isEquip)
    {
        SetDrawn(combatData, 1, which);
        if (anim == 0) return;
        anim->MoveTreeBefore(&name1, p1);
        anim->MoveTreeBefore(&name2, p2);
    }
    else
    {
        CCCombatData* cd = combatData;
        SetDrawn(cd, 0, which);
        if (anim == 0) return;
        anim->MoveTreeBefore(p1, &name1);
        anim->MoveTreeBefore(p2, &name2);
    }
}


