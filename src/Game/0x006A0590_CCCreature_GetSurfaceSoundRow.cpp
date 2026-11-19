// Candidate for 0x006A0590 CCCreature::GetSurfaceSoundRow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCCreature {
public:
    int pad0[0xB6C / 4];      // 0x000 - 0xB6B
    unsigned char surfaceSoundRow; // 0xB6C
    unsigned int GetSurfaceSoundRow();
};

// FUNCTION: 0x006A0590
unsigned int CCCreature::GetSurfaceSoundRow()
{
    return surfaceSoundRow & 0xf;
}
