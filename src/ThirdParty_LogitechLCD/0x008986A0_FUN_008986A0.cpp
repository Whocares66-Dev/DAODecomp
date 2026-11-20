// Candidate for 0x008986A0 FUN_008986A0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CLCDOutput {
public:
    char pad0[0x70];
    unsigned int f70;
    char pad1[0x90 - 0x74];
    unsigned int f90;
    void vfunction33(int);
};

// FUNCTION: 0x008986A0
void CLCDOutput::vfunction33(int)
{
    f90 = 0;
    f70 = 0;
}
