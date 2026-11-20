struct FUN_009A02A0_Class {
    int pad0[10];
    unsigned char unk28;
    unsigned char unk29;
    unsigned short unk2A;
    void FUN_009A02A0(unsigned char value);
};

// FUNCTION: 0x009A02A0
// Sets or clears the bit at +0x28 and always sets bit 0x80 at +0x2A.
void FUN_009A02A0_Class::FUN_009A02A0(unsigned char value) {
    if (value != 0) {
        unk28 |= 8;
    } else {
        unk28 &= 0xf7;
    }
    unk2A |= 0x80;
}
