#include "../../include/ItemFilterCrafting.h"

ItemFilterCrafting::ItemFilterCrafting() {}

// FUNCTION: 0x0080E110
bool ItemFilterCrafting::Accept(void* item)
{
    return IsCraftingItem(item);
}
