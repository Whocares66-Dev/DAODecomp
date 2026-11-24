#define LOCSTRING_DTOR
#include <ItemMove.h>
#include <CCItem.h>


// FUNCTION: 0x00762990
ItemMove ItemLocation::MoveItemTo(CCItem* item, ItemLocation* location, const ItemLocationKey* requestedKey)
{
    ItemMove move;
    move.item = item;
    if (item && location) {
        if (item->location == location &&
            location->SameKey(location->FindItemLocationOrInvalid(item), *requestedKey)) {
            move.item = item;
            move.success = 1;
            return move;
        }
        bool canRemove = !item->location || item->location->CanRemoveChecked(item);
        const ItemLocationKey* key = static_cast<const ItemLocationKey* volatile&>(requestedKey);
        bool canAdd = location->CanAddChecked(item, *key);
        if (canRemove && canAdd) {
            ItemMove removed = RemoveItemFromItsLocation(item, -1);
            if (removed.success)
                move = TryAddItem(removed.item, location, *key);
        }
    }
    return move;
}
