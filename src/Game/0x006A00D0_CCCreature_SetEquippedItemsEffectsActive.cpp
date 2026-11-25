// Candidate for 0x006A00D0 CCCreature::SetEquippedItemsEffectsActive. Check: python tools/daocheck.py <this file>

#include "CCCreature.h"
#include "Equipment.h"
#include "CCItem.h"

// FUNCTION: 0x006A00D0
void CCCreature::SetEquippedItemsEffectsActive(bool active)
{
    unsigned int count = equipment.Get()->ItemLocation::GetItemCount();
    unsigned int i = 0;
    if (active)
    {
        if (count > 0)
        {
            do
            {
                CCItem* item = equipment.Get()->GetItemByIndex(i);
                if (item != 0)
                {
                    static_cast<SEffectsHolder*>(item)->ApplyAllEffects(0);
                }
                i = i + 1;
            } while (i < count);
            return;
        }
    }
    else if (count > 0)
    {
        do
        {
            CCItem* item = equipment.Get()->GetItemByIndex(i);
            if (item != 0)
            {
                static_cast<SEffectsHolder*>(item)->RemoveAllEffects();
            }
            i = i + 1;
        } while (i < count);
    }
}
