#include "../../include/ItemFilterOther.h"

class CItem {
public:
    unsigned int GetEquippableSlots();
};

// From src/GUI/0x0080E0C0_ItemFilterOther_Accept.cpp
// FUNCTION: 0x0080E0C0
bool ItemFilterOther::Accept(void* item)
{
    unsigned int slots = ((CItem*)((char*)item + 0x440))->GetEquippableSlots();
    return (slots & 0xd9ef7) == 0 && !IsCraftingItem(item);
}
ItemFilterOther* CreateItemFilterOther() { return new ItemFilterOther; }

