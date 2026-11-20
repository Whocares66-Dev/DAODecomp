struct Unnamed {
    unsigned int unk0;
    unsigned short unk4;
    unsigned short unk6;
    void FUN_00990840(float value);
};
// Stores a fixed-point value and its fractional flag.
// FUNCTION: 0x00990840
void Unnamed::FUN_00990840(float value) {
    if (value < 256.0f) {
        unsigned int scaled = (unsigned int)(value * 16.0);
        if (scaled & 15) {
            unk6 |= 16;
            unk4 = (unk4 & 0xf000) | ((unsigned short)scaled & 0xfff);
            return;
        }
    }
    unk6 &= ~16;
    unk4 = (unk4 & 0xf000) | ((unsigned short)(int)value & 0xfff);
}
