struct ItemLocationOut {
    int pad0[2];
    int unk8;
    int pad1[3];
};

namespace std {
template <class K, class V> struct map {
    V& operator[](const K& key);
    int pad0[3];
    int unkC;
    int unk10;
};
}

class ItemLocation {
public:
    virtual ~ItemLocation();
    ItemLocationOut* FindItemLocationOrInvalid(ItemLocationOut* out, unsigned int itemId);
    unsigned int ownerId;
};

class SlotItemLocation : public ItemLocation {
public:
    virtual int RemoveItem(unsigned int itemId);
    std::map<unsigned int, void*> slots;
    unsigned int noSlot;
};

// FUNCTION: 0x007F5250
int SlotItemLocation::RemoveItem(unsigned int itemId)
{
    ItemLocationOut loc;
    unsigned int slot = FindItemLocationOrInvalid(&loc, itemId)->unk8;
    if (slot != noSlot) {
        return (int)&(slots[slot] = 0);
    }
    return slot;
}
