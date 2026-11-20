// Stand-in for the object: a pointer to 0x30-byte items at +0x20 and their count at +0x24.
struct ItemHolder {
    int pad[8];
    void* items;      // +0x20
    unsigned count;   // +0x24
    void Set(unsigned index, int value);
};

// The Grow-style helper called with ecx = &this->items and one stack argument.
struct ItemsGrow {
    void FUN_00911600(unsigned n);
};

// Per-item setter called with ecx = the item and one stack argument.
struct ItemSlot {
    void FUN_0095FF70(int value);
};

// FUNCTION: 0x009619B0
void ItemHolder::Set(unsigned index, int value) {
    if (count <= index) {
        ((ItemsGrow*)&items)->FUN_00911600(index + 1);
    }
    if (count > index) {
        ((ItemSlot*)((char*)items + index * 0x30))->FUN_0095FF70(value);
    }
}
