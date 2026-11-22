#define STDWSTRING_GS_BUFFER
#define LOCSTRING_DTOR
// Retain the header's limited location facade as the base of the full interface.
#define ItemLocation ItemLocationBase
#include <ItemMove.h>
#undef ItemLocation

struct LocationKeyResult : ItemLocationKey {
    ~LocationKeyResult() {}
};

// Additional operations not yet exposed by the location facade in ItemMove.h.
class ItemLocation : public ItemLocationBase {
public:
    virtual ~ItemLocation();
    virtual ItemMove Add(CCItem* item, const ItemLocationKey& key);
    virtual ItemMove Remove(CCItem* item, int count);
    virtual void* RemoveByTag(void* outRecord, void* tag, int count);
    virtual void SaveItemList(void* structBuilder, unsigned int listId);
    virtual void SaveEmptyItemList(void* save_struct, unsigned int field_id);
    virtual void LoadItemList(void* structReader, unsigned int listId);
    virtual void vf1C() = 0;
    virtual bool SameKey(const ItemLocationKey& current, const ItemLocationKey& requested) const = 0;
    unsigned int ownerId;

    LocationKeyResult FindItemLocationOrInvalid(CCItem* item);
    bool CanAddChecked(CCItem* item, const ItemLocationKey& key);
    bool CanRemoveChecked(CCItem* item);
    static ItemMove RemoveItemFromItsLocation(CCItem* item, int count);
    static ItemMove TryAddItem(CCItem* item, ItemLocation* destination, const ItemLocationKey& key);
    static ItemMove MoveItemTo(CCItem* item, ItemLocation* location, const ItemLocationKey* requestedKey);
};

static __forceinline ItemLocation*& ItemHolder(CCItem* item)
{
    return *reinterpret_cast<ItemLocation**>(reinterpret_cast<char*>(item) + 0x4e8);
}

// FUNCTION: 0x00762990
ItemMove ItemLocation::MoveItemTo(CCItem* item, ItemLocation* location, const ItemLocationKey* requestedKey)
{
    ItemMove move;
    move.item = item;
    if (item && location) {
        if (ItemHolder(item) == location &&
            location->SameKey(location->FindItemLocationOrInvalid(item), *requestedKey)) {
            move.item = item;
            move.success = 1;
            return move;
        }
        bool canRemove = !ItemHolder(item) || ItemHolder(item)->CanRemoveChecked(item);
        const ItemLocationKey* key = static_cast<const ItemLocationKey* volatile&>(requestedKey);
        bool canAdd = location->CanAddChecked(item, *key);
        if (canRemove && canAdd) {
            ItemMove removed = RemoveItemFromItsLocation(item, -1);
            if (removed.success)
                move.operator=(&TryAddItem(removed.item, location, *key));
        }
    }
    return move;
}
