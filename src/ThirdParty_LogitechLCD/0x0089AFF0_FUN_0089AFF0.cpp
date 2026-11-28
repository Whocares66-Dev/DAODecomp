// Candidate for 0x0089AFF0 FUN_0089AFF0. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

class CLCDText
{
  public:
    int pad0[14];
    int unk38;
    int pad3c[4];
    unsigned int unk4c;
    int vfunction34();
};

// FUNCTION: 0x0089AFF0
int CLCDText::vfunction34()
{
    if (unk4c >= 8)
        return unk38;
    return (int)&unk38;
}
