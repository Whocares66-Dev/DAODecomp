struct ThisObject {
    unsigned char pad0[0x64];
    unsigned char flags;
    void FUN_00999880(unsigned, unsigned char);
    void FUN_0099A040(unsigned value);
};

// Reads a flag byte at +0x64 and forwards it with the argument.
// FUNCTION: 0x0099A040
void ThisObject::FUN_0099A040(unsigned value) {
    unsigned char shifted = flags;
    shifted >>= 1;
    unsigned result = shifted & 0xffffff01;
    FUN_00999880(value, result);
}



