#include "ItemLocation.h"
#include "Equipment.h"


// FUNCTION: 0x00798150
CCItem* Equipment::GetItemByIndex(unsigned int index)
{
    return (CCItem*)(slots.GetItemByIndex(index));
}
