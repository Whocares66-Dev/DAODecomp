#include "ListItemLocation.h"
#include "ItemMove.h"
#include "CCItem.h"

extern unsigned int g_inventoryFlags;

class FlagGuard {
public:
    unsigned int saved;
    FlagGuard() : saved(g_inventoryFlags) { g_inventoryFlags = g_inventoryFlags | 0x46; }
    ~FlagGuard() { g_inventoryFlags = saved; }
};

// FUNCTION: 0x007CA770
void ListItemLocation::ReAddItem(void* item)
{
    FlagGuard guard;
    Remove((CCItem*)item, -1);
    AddItemFindingPlace((CCItem*)item);
}
