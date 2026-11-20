// Candidate for 0x0095DD90 FUN_0095DD90. Check: python tools/daocheck.py <this file>

class GFxFontDataCompactedSwf {
public:
    char pad0[0x7c];
    int unk7C;
    bool vfunction16();
};

// FUNCTION: 0x0095DD90
bool GFxFontDataCompactedSwf::vfunction16()
{
    return unk7C != 0;
}
