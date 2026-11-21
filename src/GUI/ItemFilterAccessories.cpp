#include "../../include/ItemFilterAccessories.h"

class CItem {
public:
    unsigned int GetEquippableSlots();
};

// From src/GUI/0x0080E070_ItemFilterAccessories_Accept.cpp
// FUNCTION: 0x0080E070
bool ItemFilterAccessories::Accept(void* item)
{
    unsigned int slots = ((CItem*)((char*)item + 0x440))->GetEquippableSlots();
    return (slots & 0x1e00) != 0;
}

ItemFilterAccessories* CreateItemFilterAccessories() { return new ItemFilterAccessories; }
