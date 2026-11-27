#include "ItemFilterPlot.h"

// From src/GUI/0x0080E100_ItemFilterPlot_Accept.cpp
// FUNCTION: 0x0080E100
bool ItemFilterPlot::Accept(void *item) {
  return *(bool *)((char *)item +
                   0x2c4); // the item's flag, not a member of this
}

ItemFilterPlot *CreateItemFilterPlot() { return new ItemFilterPlot; }
