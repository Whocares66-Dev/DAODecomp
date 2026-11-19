struct ItemLocationOut {
    int pad0[2];
    int unk8;
    int pad1[3];
};

class ItemLocation {
public:
    ItemLocationOut* FindItemLocationOrInvalid(ItemLocationOut* out, unsigned int itemId);
    int pad0[2];
};

class SlotItemLocation : public ItemLocation {
public:
    int GetSlotOfItem(unsigned int itemId);
};

// FUNCTION: 0x007F4EE0
int SlotItemLocation::GetSlotOfItem(unsigned int itemId)
{
    ItemLocationOut loc;
    return FindItemLocationOrInvalid(&loc, itemId)->unk8;
}
