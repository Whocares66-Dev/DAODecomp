// Candidate for 0x00747D10 CAppearance::SetSlotBaseItem.

class CAppearance {
public:
    char pad0[0x12A];                      // 0x00..0x129
    unsigned short slotBaseItem[7];        // +0x12A
    void SetSlotBaseItem(unsigned char slot, unsigned short baseItem);
};

// FUNCTION: 0x00747D10
void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem)
{
    if (slot < 7) {
        slotBaseItem[slot] = baseItem;
    }
}
