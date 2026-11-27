#include "CCCreature.h"
#include "CCCombatData.h"
#include "CCItem.h"
#include "CRules.h"
#include "Equipment.h"
#include "SlotItemLocation.h"

extern CRules* g_rules;

// FUNCTION: 0x006B8E70
void CCCreature::AddWeaponAnimationTrees(int kind)
{
    Equipment* equip = equipment.Get();
    CCItem* item = equip->slots.ItemIn(0);
    if (item != 0) {
        ECBase::ECString tree;
        unsigned short row = item->baseItemRow;
        g_rules->GetString(6, row, 0x8bf8fc78, &tree);
        if (tree.size() != 0)
            ApplyAnimationTree(kind, &tree, false);
        ECBase::ECString overlay;
        unsigned short row2 = item->baseItemRow;
        g_rules->GetString(6, row2, 0x543cc507, &overlay);
        if (overlay.size() != 0)
            ApplyAnimationTree(kind, &overlay, false);
    }
    CCCombatData* data = combatData;
    ApplyAnimationTree(kind, &data->GetWeaponSetRecord().nameA, false);
    data = combatData;
    ApplyAnimationTree(kind, &data->GetWeaponSetRecord().nameB, false);
}
