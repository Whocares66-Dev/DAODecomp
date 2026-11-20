// Candidate for 0x009CEBD0 FUN_009CEBD0. Check: python tools/daocheck.py <this file>
// Default constructor of GFxLineStyle: sets width-like float at +0x14 to 1.0, clears the rest.

class GFxLineStyle {
public:
    GFxLineStyle();
    virtual ~GFxLineStyle() {}
    unsigned short unk4;
    unsigned char pad6[6];
    int unkC;
    unsigned short unk10;
    unsigned char pad12[2];
    float unk14;
};

// FUNCTION: 0x009CEBD0
GFxLineStyle::GFxLineStyle()
{
    unk14 = 1.0f;
    unk4 = 0;
    unkC = 0;
    unk10 = 0;
}
