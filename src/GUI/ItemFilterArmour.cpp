#include "../../include/ItemFilterArmour.h"
#include "CItem.h"  // verified class header (tools/adopt.py)



// From src/GUI/0x0080E030_ItemFilterArmour_Accept.cpp
// FUNCTION: 0x0080E030
bool ItemFilterArmour::Accept(void* item)
{
    CItem* p = (CItem*)((char*)item + 0x440);
    return (p->GetEquippableSlots() & 0xc80f0) != 0 || p->GetEquippableSlots() == 2;
}

ItemFilterArmour* MakeItemFilterArmour() { return new ItemFilterArmour; }
