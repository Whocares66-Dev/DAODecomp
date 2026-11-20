class CEzLcd {
public:
    int pad0[0x308 / 4];
    int unk308;
    int unk30C;
    int unk310;
    int unk314;
    void vfunction2(unsigned value);
};

// FUNCTION: 0x00897680
void CEzLcd::vfunction2(unsigned value) {
    switch (value) {
    case 1: unk308 = 0; break;
    case 2: unk30C = 0; break;
    case 4: unk310 = 0; break;
    case 8: unk314 = 0; break;
    }
}
