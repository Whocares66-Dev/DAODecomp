// Candidate for 0x006A90D0 CCCreature::HasLootableItems.

#include "ItemRepository.h"
#include "Inventory.h"
#include "Equipment.h"
#include "Money.h"
#include "CCCreature.h"
#include "CCItem.h"

// FUNCTION: 0x006A90D0
bool CCCreature::HasLootableItems()
{
    int n = inventory.Get()->money.Get()->total.Get();
    if (n > 0)
        return true;
    // 0x0069FA00 is named ItemRepository::CountItemsIf upstream but is called with ecx = the Equipment and the Inventory
    // (both ItemLocations): no class between ItemLocation and ItemRepository holds it in the headers yet.
    if (reinterpret_cast<ItemRepository*>(equipment.Get())->CountItemsIf((bool (*)(void*))&CCItem::IsDroppableByte) > 0)
        return true;
    int c = reinterpret_cast<ItemRepository*>(inventory.Get())->CountItemsIf((bool (*)(void*))&CCItem::IsDroppableByte);
    if (c > 0)
        return true;
    return false;
}
