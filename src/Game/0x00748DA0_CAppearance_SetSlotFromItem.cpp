namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class Stub {
public:
    char pad0[0x20];
    int dword20;
    __declspec(noinline) void SetDword_0x20(int value);
    static void __stdcall SetDword_0x10(int value);
};

__declspec(noinline) void Stub::SetDword_0x20(int value)
{
    dword20 = value;
}

struct ItemData {
    char pad0[0x464];
    unsigned short baseItem;      // +0x464
    unsigned char variation;      // +0x466
    unsigned char pad1;
    int tintOverride;             // +0x468
    unsigned char heraldry;       // +0x46C
    char pad2[0x4b4 - 0x46d];
    int f4b4;                     // +0x4B4
    int f4b8;                     // +0x4B8
    char pad3[0x4fc - 0x4bc];
    SmartData::Attribute attr;    // +0x4FC
};

class CAppearance {
public:
    char pad0[0x12A];
    unsigned short slotBaseItem[7];        // +0x12A
    unsigned char slotVariation[7];        // +0x138
    unsigned char slotHeraldry[7];         // +0x13F
    char pad3[0x148 - 0x13F - 7];
    unsigned int slotMaterialType[7];      // +0x148

    __declspec(noinline) void SetSlotBaseItem(unsigned char slot, unsigned short baseItem);
    __declspec(noinline) void SetSlotVariation(unsigned char slot, unsigned char variation);
    __declspec(noinline) void SetSlotHeraldry(unsigned char slot, unsigned char value);
    __declspec(noinline) void SetSlotMaterialType(unsigned char slot, int value);
    void SetSlotTintOverride(unsigned char slot, int value);
    static unsigned char SlotOfInventorySlot(unsigned int inventorySlot);
    void SetSlotFromItem(unsigned int inv_slot, const void* item);
};

void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem)
{
    if (slot < 7) {
        slotBaseItem[slot] = baseItem;
    }
}

void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation)
{
    if (slot < 7) {
        slotVariation[slot] = variation;
    }
}

void CAppearance::SetSlotHeraldry(unsigned char slot, unsigned char value)
{
    if (slot < 7) {
        slotHeraldry[slot] = value;
    }
}

void CAppearance::SetSlotMaterialType(unsigned char slot, int value)
{
    if (slot < 7) {
        slotMaterialType[slot] = value;
    }
}

// FUNCTION: 0x00748DA0
void CAppearance::SetSlotFromItem(unsigned int inv_slot, const void* item_)
{
    ItemData* item = (ItemData*)item_;
    unsigned char variation = item->variation;
    unsigned char value = item->heraldry;
    int value_01 = item->attr.Get();
    int value_00 = item->tintOverride;
    unsigned char slot = SlotOfInventorySlot(inv_slot);
    if (slot != 0xff) {
        SetSlotBaseItem(slot, item->baseItem);
        SetSlotVariation(slot, variation);
        SetSlotHeraldry(slot, value);
        SetSlotMaterialType(slot, value_01);
        SetSlotTintOverride(slot, value_00);
    }
    int v = item->f4b4;
    if (v != 0) {
        ((Stub*)this)->SetDword_0x20(item->f4b8);
        Stub::SetDword_0x10(v);
    }
}
