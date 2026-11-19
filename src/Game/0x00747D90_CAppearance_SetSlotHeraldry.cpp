// Candidate for 0x00747D90 CAppearance::SetSlotHeraldry.

class CAppearance {
public:
    char pad0[0x13f];                      // 0x00..0x13E
    unsigned char slotHeraldry[7];         // +0x13F
    void SetSlotHeraldry(unsigned char slot, unsigned char value);
};

// FUNCTION: 0x00747D90
void CAppearance::SetSlotHeraldry(unsigned char slot, unsigned char value)
{
    if (slot < 7) {
        slotHeraldry[slot] = value;
    }
}
