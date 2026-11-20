struct Object00964E00 {
    int pad0[0x1c8 / 4];
    unsigned char unk1C8;
    void SetFlag(char enabled);
};

// Sets or clears bit 0x20 in the object's byte at +0x1c8.
// FUNCTION: 0x00964E00
void Object00964E00::SetFlag(char enabled) {
    unsigned value = unk1C8;
    if (enabled) {
        value |= 0x20;
        unk1C8 = (unsigned char)value;
        return;
    }
    value &= 0xdf;
    unk1C8 = (unsigned char)value;
}
