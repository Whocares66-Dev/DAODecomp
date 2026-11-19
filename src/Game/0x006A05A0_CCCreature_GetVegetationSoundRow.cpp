// Candidate for 0x006A05A0 CCCreature::GetVegetationSoundRow. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CCCreature {
public:
    int pad0[0xB6C / 4];           // 0x000 - 0xB6B
    unsigned char surfaceSoundRow; // 0xB6C
    unsigned int GetVegetationSoundRow();
};

// FUNCTION: 0x006A05A0
unsigned int CCCreature::GetVegetationSoundRow()
{
    return surfaceSoundRow >> 4;
}
