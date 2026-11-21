#include "../../include/ItemFilterPlot.h"

// From src/GUI/0x0080E100_ItemFilterPlot_Accept.cpp
// FUNCTION: 0x0080E100
bool ItemFilterPlot::Accept(void* item)
{
    return ((ItemFilterPlot*)item)->flag2c4;
}

ItemFilterPlot* CreateItemFilterPlot() { return new ItemFilterPlot; }
