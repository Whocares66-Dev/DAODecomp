// Candidate for 0x00747D30 CAppearance::GetSlotVariation.

class CAppearance {
public:
    char pad0[0x138];                      // 0x00..0x137
    unsigned char slotVariation[7];        // +0x138
    unsigned char GetSlotVariation(unsigned char slot);
};

// FUNCTION: 0x00747D30
unsigned char CAppearance::GetSlotVariation(unsigned char slot)
{
    if (slot < 7) {
        return slotVariation[slot];
    }
    return 0xff;
}
