#include "ItemLocation.h"
#include "Inventory.h"
#include "SmartData/Attribute.h"

class Backpack : public ItemLocation {};
class PlotItems : public ItemLocation {};




// FUNCTION: 0x0073F680
unsigned char Inventory::ContainsItem(void* item)
{
    if (((char*)item)[0x2c4] != 0)
        return plotItems.Get()->ContainsItemOrFalse(item);
    if (*(short*)((char*)item + 0x464) == 0x11)
        return 0;
    return backpack.Get()->ContainsItemOrFalse(item);
}
