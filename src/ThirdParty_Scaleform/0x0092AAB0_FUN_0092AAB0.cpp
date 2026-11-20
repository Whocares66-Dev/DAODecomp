// Candidate for 0x0092AAB0 FUN_0092AAB0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

extern char DAT_00adff52;

class GFxEditTextCharacter {
public:
    char* vfunction2(int arg);
};

// FUNCTION: 0x0092AAB0
char* GFxEditTextCharacter::vfunction2(int arg)
{
    return &DAT_00adff52;
}
