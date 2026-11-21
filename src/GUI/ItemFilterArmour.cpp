#include "../../include/ItemFilterArmour.h"

class CItem {
public:
    unsigned int GetEquippableSlots();
};

// From src/GUI/0x0080E030_ItemFilterArmour_Accept.cpp
// FUNCTION: 0x0080E030
int ItemFilterArmour::Accept(void* item)
{
    CItem* p = (CItem*)((char*)item + 0x440);
    if ((p->GetEquippableSlots() & 0xc80f0) == 0) {
        if (p->GetEquippableSlots() != 2)
            return 0;
    }
    return 1;
}

ItemFilterArmour* MakeItemFilterArmour() { return new ItemFilterArmour; }
