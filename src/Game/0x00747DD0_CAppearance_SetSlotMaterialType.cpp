// Candidate for 0x00747DD0 CAppearance::SetSlotMaterialType. Check: python tools/daocheck.py <this file>

class CAppearance {
public:
    int pad0[0x148 / 4];                   // 0x00..0x147
    unsigned int slotMaterialType[7];      // +0x148
    void SetSlotMaterialType(unsigned char slot, int value);
};

// FUNCTION: 0x00747DD0
void CAppearance::SetSlotMaterialType(unsigned char slot, int value)
{
    if (slot < 7) {
        slotMaterialType[slot] = value;
    }
}
