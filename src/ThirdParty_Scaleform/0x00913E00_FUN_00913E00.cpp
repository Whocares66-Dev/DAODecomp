// Candidate for 0x00913E00 FUN_00913E00.

class GFxImageResource {
public:
    char pad0[0x18];
    unsigned int field18;
    unsigned int vfunction3();
};

// FUNCTION: 0x00913E00
unsigned int GFxImageResource::vfunction3()
{
    return field18 | 0x100;
}
