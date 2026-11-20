class CEzLcd {
public:
    char pad0[0x308];
    int unk308;
    int unk30C;
    int unk310;
    int unk314;
    void vfunction1(unsigned int param);
};

// FUNCTION: 0x00897610
void CEzLcd::vfunction1(unsigned int param)
{
    switch (param) {
    case 1: unk308 = 1; return;
    case 2: unk30C = 1; return;
    case 4: unk310 = 1; return;
    case 8: unk314 = 1; return;
    }
}
