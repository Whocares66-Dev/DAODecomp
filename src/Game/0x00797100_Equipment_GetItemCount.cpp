#include "Equipment.h"

// FUNCTION: 0x00797100
int Equipment::GetItemCount()
{
    return slots.ItemLocation::GetItemCount();
}
