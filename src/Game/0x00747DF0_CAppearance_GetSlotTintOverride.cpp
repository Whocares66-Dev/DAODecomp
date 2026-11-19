// Candidate for 0x00747DF0 CAppearance::GetSlotTintOverride.

class CAppearance {
public:
    char pad0[0x164];                      // 0x00..0x163
    unsigned int slotTintOverride[7];      // +0x164
    int GetSlotTintOverride(unsigned char slot);
};

// FUNCTION: 0x00747DF0
int CAppearance::GetSlotTintOverride(unsigned char slot)
{
    if (slot < 7) {
        return slotTintOverride[slot];
    }
    return 0;
}
