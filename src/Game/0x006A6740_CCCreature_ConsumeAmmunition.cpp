// Candidate for 0x006A6740 CCCreature::ConsumeAmmunition. Check: python tools/daocheck.py <this file>
#include "Equipment.h"
#include "CCCreature.h"
#include "CCItem.h"
#include "CRules.h"  // verified class header (tools/adopt.py)
#include "ItemMove.h"

extern CRules* g_rules;

// FUNCTION: 0x006A6740
void CCCreature::ConsumeAmmunition()
{
    Equipment* eq = equipment.Get();
    CCItem* loc = eq->slots.ItemIn(2);
    if (loc != 0)
    {
        if (!loc->defaultAmmo.Get())
        {
            int rule = 0;
            unsigned short row = loc->baseItemRow;
            g_rules->GetInt(6, row, 0x15032bb, &rule);
            if (rule != 0)
            {
                ItemMove move = ItemLocation::RemoveItemFromItsLocation(loc, 1);
                if (move.success == 1 && move.item != 0)
                {
                    delete move.item;
                }
                eq = equipment.Get();
                if (eq->slots.ItemIn(2) == 0)
                {
                    eq = equipment.Get();
                    CCItem* w = eq->slots.ItemIn(0);
                    if (w != 0)
                    {
                        int ammo = 0;
                        unsigned short row2 = w->baseItemRow;
                        g_rules->GetInt(6, row2, 0xe6203b7e, &ammo);
                        if (ammo != 0)
                        {
                            int ws = equipment.Get()->GetActiveWeaponSet();
                            MakeAmmunition(ammo, w, ws);
                        }
                    }
                }
            }
        }
    }
}