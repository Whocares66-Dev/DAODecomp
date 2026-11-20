// Candidate for 0x0091FCE0 FUN_0091FCE0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class GFxASCharacter {
public:
    int pad0[35];
    unsigned short flags8C;
    unsigned FUN_0091FCE0();
};

// FUNCTION: 0x0091FCE0
unsigned GFxASCharacter::FUN_0091FCE0()
{
    return (flags8C >> 12) & 1;
}
