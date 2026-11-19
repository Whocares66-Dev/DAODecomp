class CAppearance {
public:
    char pad0[0x12A];
    unsigned short slotBaseItem[7];
    unsigned char slotVariation[7];
    __declspec(noinline) void SetSlotBaseItem(unsigned char slot, unsigned short baseItem);
    __declspec(noinline) void SetSlotVariation(unsigned char slot, unsigned char variation);
    void ClearSlots();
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

// FUNCTION: 0x00748240
void CAppearance::ClearSlots()
{
    for (unsigned char slot = 0; slot < 7; ++slot) {
        SetSlotBaseItem(slot, 0xffff);
        SetSlotVariation(slot, 0xff);
    }
}
