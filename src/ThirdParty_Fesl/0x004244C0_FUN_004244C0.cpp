// Candidate for 0x004244C0 FUN_004244C0. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct FUN_004244C0_Class
{
    void Init();
};
void FUN_0041F960();

// Forwards initialization, then installs the class vftable.
// FUNCTION: 0x004244C0
void FUN_004244C0_Class::Init()
{
    FUN_0041F960();
    *(int*)this = 0x00AE5558;
}
