#include "../../include/ItemFilterWeapons.h"

class CItem {
public:
    unsigned int GetEquippableSlots();
};

// From src/GUI/0x0080E010_ItemFilterWeapons_Accept.cpp
// FUNCTION: 0x0080E010
bool ItemFilterWeapons::Accept(void* item)
{
    unsigned int slots = ((CItem*)((char*)item + 0x440))->GetEquippableSlots();
    return (slots & 0x10005) != 0;
}
ItemFilterWeapons* MakeItemFilterWeapons() { return new ItemFilterWeapons; }

