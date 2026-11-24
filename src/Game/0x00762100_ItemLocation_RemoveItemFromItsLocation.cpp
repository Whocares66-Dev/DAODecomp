#define LOCSTRING_DTOR
#include "ItemMove.h"
#include "CCItem.h"

// FUNCTION: 0x00762100
ItemMove ItemLocation::RemoveItemFromItsLocation(CCItem* item, int count)
{
    ItemMove result;
    result.item = item;
    if (item != 0) {
        ItemLocation* loc = item->location;
        if (loc != 0) {
            if (loc->CanRemoveChecked(item)) {
                result = loc->Remove(item, count);
            }
        } else {
            result.success = 1;
            result.item = item;
        }
    }
    return result;
}
