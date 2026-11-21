struct KeyPair { int slot, set; };
static __forceinline KeyPair SlotPair(int slot)
{
    KeyPair pair = {slot, -1};
    return pair;
}
struct ItemKey { int index, group; KeyPair position; int unk10, unk14; };

class CCItem;

class ItemLocation {
public:
    CCItem* GetItemAt(const ItemKey& key);
};

class SlotItemLocation : public ItemLocation {
public:
    CCItem* ItemIn(int slot);
};

// FUNCTION: 0x007F4EA0
CCItem* SlotItemLocation::ItemIn(int slot)
{
    KeyPair position = SlotPair(slot);
    ItemKey key;
    key.index = 0;
    key.group = 0;
    key.position = position;
    key.unk10 = -1;
    key.unk14 = -1;
    return GetItemAt(key);
}
