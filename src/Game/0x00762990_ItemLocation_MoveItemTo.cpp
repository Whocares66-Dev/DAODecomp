namespace std {
template<class T> struct vector {
    void* storage[4];
    vector() {}
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() throw() { _Tidy(); }
};
}

#define STDWSTRING_GS_BUFFER
#define LOCSTRING_DTOR
#include <LocString.h>

struct KeyHead {
    int index;
    int group;
    KeyHead() { index = 0; group = 0; }
};
struct KeyTail {
    int slot;
    int set;
    int field10;
    int field14;
    KeyTail() { slot = 0xff; set = -1; field10 = -1; field14 = -1; }
};
struct ItemLocationKey {
    KeyHead head;
    KeyTail tail;
    ~ItemLocationKey() {}
};

class CCItem;

class ItemMove {
public:
    unsigned char success;
    ItemLocationKey key;
    CCItem* item;
    std::vector<CCItem*> displaced;
    unsigned char itemChanged;
    int count;
    LocString message;
    ItemMove();
    ItemMove(const ItemMove& other);
    ~ItemMove();
    ItemMove& operator=(const ItemMove& other);
};

class ItemLocation {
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

    ItemLocationKey FindItemLocationOrInvalid(CCItem* item);
    bool CanAddChecked(CCItem* item, const ItemLocationKey& key);
    bool CanRemoveChecked(CCItem* item);
    static ItemMove RemoveItemFromItsLocation(CCItem* item, int count);
    static ItemMove TryAddItem(CCItem* item, ItemLocation* destination, const ItemLocationKey& key);
    static ItemMove MoveItemTo(CCItem* item, ItemLocation* location, const ItemLocationKey* requestedKey);
};

class CCItem {
public:
    char pad0[0x4e8];
    ItemLocation* location;
};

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
