#include "../../include/ItemFilterCrafting.h"

ItemFilterCrafting::ItemFilterCrafting() {}

// FUNCTION: 0x0080E110
int ItemFilterCrafting::Accept(int a0)
{
    return ((ItemFilter*)this)->IsCraftingItem(a0);
}
