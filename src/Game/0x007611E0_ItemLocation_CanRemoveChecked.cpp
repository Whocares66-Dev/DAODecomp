extern unsigned int g_inventoryFlags;

#include "ItemLocation.h"

// FUNCTION: 0x007611E0
bool ItemLocation::CanRemoveChecked(CCItem* item)
{
    if (g_inventoryFlags & 0x100) {
        return true;
    }
    return item && CanRemove(item);
}
