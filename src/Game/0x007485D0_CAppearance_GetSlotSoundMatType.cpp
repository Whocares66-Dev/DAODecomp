class VariationTable {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual bool Lookup(unsigned int variation, unsigned int hash, int* out);  // slot 0x28
};

class CAppearance {
public:
    char pad0[0x10];
    unsigned int bodyTintMask;                // +0x10
    char pad1[0x28 - 0x14];
    unsigned int tattooTint;                  // +0x28
    char pad2[0x138 - 0x2C];
    unsigned char slotVariation[7];           // +0x138
    VariationTable* EquipmentVariationTable(unsigned int slot);
    __declspec(noinline) unsigned char GetSlotVariation(unsigned char slot);
    int GetSlotSoundMatType(unsigned int slot);
};

__declspec(noinline) unsigned char CAppearance::GetSlotVariation(unsigned char slot)
{
    if (slot < 7) {
        return slotVariation[slot];
    }
    return 0xff;
}

// FUNCTION: 0x007485D0
int CAppearance::GetSlotSoundMatType(unsigned int slot)
{
    int result = -1;
    VariationTable* table = EquipmentVariationTable(slot);
    if (table != 0) {
        unsigned char variation = GetSlotVariation((unsigned char)slot);
        if (table->Lookup(variation, 0x35db27aa, &result) && result > 0) {
            return result;
        }
    }
    return -1;
}
