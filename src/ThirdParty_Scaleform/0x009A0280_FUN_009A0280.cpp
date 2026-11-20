struct FUN_009A0280_Class {
    int pad0[10];
    unsigned char unk28;
    unsigned char unk29;
    unsigned short unk2A;
    void FUN_009A0280(unsigned char value);
};

// FUNCTION: 0x009A0280
void FUN_009A0280_Class::FUN_009A0280(unsigned char value) {
    if (value != 0) {
        unk28 |= 4;
    } else {
        unk28 &= 0xfb;
    }
    unk2A |= 0x40;
}
