#include "ItemMove.h"
#include "CCItem.h"

extern unsigned int g_inventoryFlags;

struct InventoryFlagGuard {
    unsigned int saved;
    InventoryFlagGuard(unsigned int bits) {
        saved = g_inventoryFlags;
        g_inventoryFlags = g_inventoryFlags | bits;
    }
    ~InventoryFlagGuard() {
        g_inventoryFlags = saved;
    }
};

// FUNCTION: 0x00761940
ItemMove ItemLocation::AddItemFindingPlace(CCItem* item)
{
    if (item != 0) {
        InventoryFlagGuard guard(8);
        return Add(item, FindLocationForOrInvalid(item));
    }
    return ItemMove();
}
