// Candidate for 0x00747D50 CAppearance::SetSlotVariation.

class CAppearance {
public:
    char pad0[0x138];                      // 0x00..0x137
    unsigned char slotVariation[7];        // +0x138
    void SetSlotVariation(unsigned char slot, unsigned char variation);
};

// FUNCTION: 0x00747D50
void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation)
{
    if (slot < 7) {
        slotVariation[slot] = variation;
    }
}
