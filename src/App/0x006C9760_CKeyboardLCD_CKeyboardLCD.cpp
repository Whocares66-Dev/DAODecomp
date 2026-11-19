// Candidate for 0x006C9760 CKeyboardLCD::CKeyboardLCD. Check: python tools/daocheck.py <this file>

class CKeyboardLCD {
public:
    virtual ~CKeyboardLCD();
    int unk4;
    char pad8[0xc];
    float unk14;
    char pad18[0xc];
    int unk24;
    int unk28;
    int unk2C;
    CKeyboardLCD();
};

// FUNCTION: 0x006C9760
CKeyboardLCD::CKeyboardLCD()
{
    unk14 = 0.0f;
    unk4 = 0;
    unk24 = 0;
    unk28 = 0;
    unk2C = 0;
}
