// Candidate for 0x00747CF0 CAppearance::GetSlotBaseItem.

class CAppearance {
public:
    char pad0[0x12a];                      // 0x00..0x129
    unsigned short slotBaseItem[7];        // +0x12A
    unsigned short GetSlotBaseItem(unsigned char slot);
};

// FUNCTION: 0x00747CF0
unsigned short CAppearance::GetSlotBaseItem(unsigned char slot)
{
    if (slot < 7) {
        return slotBaseItem[slot];
    }
    return 0xffff;
}
