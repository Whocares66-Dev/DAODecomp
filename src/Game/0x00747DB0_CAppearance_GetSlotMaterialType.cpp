// Candidate for 0x00747DB0 CAppearance::GetSlotMaterialType.

class CAppearance {
public:
    char pad0[0x148];                      // 0x00..0x147
    unsigned int slotMaterialType[7];      // +0x148
    int GetSlotMaterialType(unsigned char slot);
};

// FUNCTION: 0x00747DB0
int CAppearance::GetSlotMaterialType(unsigned char slot)
{
    if (slot < 7) {
        return slotMaterialType[slot];
    }
    return 0xff;
}
