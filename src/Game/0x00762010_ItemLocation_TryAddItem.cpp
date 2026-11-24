#define LOCSTRING_DTOR

#include "ItemMove.h"
#include "CCItem.h"

// FUNCTION: 0x00762010
ItemMove __cdecl ItemLocation::TryAddItem(CCItem* item, ItemLocation* dest, const ItemLocationKey& location)
{
    ItemMove result;
    result.item = item;
    if (item != 0 && dest != 0 && dest->CanAddChecked(item, location)) {
        result = dest->Add(item, location);
        if (!result.success)
            result.displaced.push_back(result.item);
    }
    return result;
}
