// Candidate for 0x00747D70 CAppearance::GetSlotHeraldry.

class CAppearance {
public:
    char pad0[0x13F];                      // 0x00..0x13E
    unsigned char slotHeraldry[7];         // +0x13F
    unsigned char GetSlotHeraldry(unsigned char slot);
};

// FUNCTION: 0x00747D70
unsigned char CAppearance::GetSlotHeraldry(unsigned char slot)
{
    if (slot < 7) {
        return slotHeraldry[slot];
    }
    return 0xff;
}
