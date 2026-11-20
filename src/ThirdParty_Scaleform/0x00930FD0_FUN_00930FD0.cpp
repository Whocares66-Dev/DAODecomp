struct Obj930FD0 {
    char pad0[8];
    short type;
    unsigned char ch;
    // Maps the type code (short at +8) to a small category id; falls back to the byte at +10 if >= 0x20.
    int Category() const;
};

// FUNCTION: 0x00930FD0
int Obj930FD0::Category() const
{
    int r = 0;
    switch (type) {
    case 0x25: return 1;
    case 0x27: return 2;
    case 0x24: return 3;
    case 0x23: return 4;
    case 0x2d: return 5;
    case 0x2e: return 6;
    case 8: return 8;
    case 0xd: return 0xd;
    case 0x26: return 0xe;
    case 0x28: return 0xf;
    case 0x21: return 0x10;
    case 0x22: return 0x11;
    case 9: return 0x12;
    case 0x1b: return 0x13;
    }
    if (ch >= 0x20)
        r = ch;
    return r;
}
