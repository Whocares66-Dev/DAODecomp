#include "CCCreature.h"
#include "CCItem.h"
#include "Equipment.h"

// FUNCTION: 0x006A0F10
void CCCreature::SetEffectsActive(bool run)
{
    if (run)
    {
        ApplyAllEffects(0);
        unsigned int i = 0;
        do
        {
            Equipment* eq = equipment.Get();
            CCItem* item = eq->slots.ItemIn(i);
            if (item != 0)
            {
                item->ApplyAllEffects(0);
            }
            i = i + 1;
        } while (i < 0x14);
        return;
    }
    RemoveAllEffects();
    unsigned int i = 0;
    do
    {
        Equipment* eq = equipment.Get();
        CCItem* item = eq->slots.ItemIn(i);
        if (item != 0)
        {
            item->RemoveAllEffects();
        }
        i = i + 1;
    } while (i < 0x14);
}