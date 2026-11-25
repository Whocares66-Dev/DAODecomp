extern unsigned int g_inventoryFlags;

#include "ItemLocation.h"

// FUNCTION: 0x007611A0
bool ItemLocation::CanAddChecked(CCItem* item, const ItemLocationKey& location)
{
    if (g_inventoryFlags & 0x100) {
        return true;
    }
    return item && CanAdd(item, location);
}
