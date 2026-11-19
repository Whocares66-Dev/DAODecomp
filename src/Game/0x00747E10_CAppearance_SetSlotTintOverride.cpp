// Candidate for 0x00747E10 CAppearance::SetSlotTintOverride. Check: python tools/daocheck.py <this file>

class CAppearance {
public:
    char pad0[0x164];                      // 0x00..0x163
    unsigned int slotTintOverride[7];      // +0x164
    void SetSlotTintOverride(unsigned char slot, int value);
};

// FUNCTION: 0x00747E10
void CAppearance::SetSlotTintOverride(unsigned char slot, int value)
{
    if (slot < 7) {
        slotTintOverride[slot] = value;
    }
}
